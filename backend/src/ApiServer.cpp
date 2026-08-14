#include "ApiServer.hpp"
#include "httplib.h"
#include "json.hpp"
#include <iostream>

using json = nlohmann::json;

namespace {

json produitVersJson(const Produit& p) {
    return json{
        {"id", p.getId()},
        {"nom", p.getNom()},
        {"categorie", p.getCategorie()},
        {"prix", p.getPrix()},
        {"quantite", p.getQuantite()},
        {"seuilAlerte", p.getSeuilAlerte()},
        {"stockFaible", p.stockFaible()}
    };
}

json clientVersJson(const Client& c) {
    return json{
        {"id", c.getId()},
        {"nom", c.getNom()},
        {"telephone", c.getTelephone()},
        {"email", c.getEmail()},
        {"pointsFidelite", c.getPointsFidelite()}
    };
}

json venteVersJson(const Vente& v) {
    json lignes = json::array();
    for (const auto& l : v.getLignes()) {
        lignes.push_back(json{
            {"produitId", l.produitId},
            {"nomProduit", l.nomProduit},
            {"prixUnitaire", l.prixUnitaire},
            {"quantite", l.quantite},
            {"sousTotal", l.sousTotal()}
        });
    }
    return json{
        {"id", v.getId()},
        {"date", v.getDate()},
        {"clientId", v.getClientId()},
        {"lignes", lignes},
        {"total", v.total()}
    };
}

void erreurJson(httplib::Response& res, int code, const std::string& message) {
    res.status = code;
    res.set_content(json{{"erreur", message}}.dump(), "application/json");
}

} // namespace

ApiServer::ApiServer()
    : stock_("data/produits.csv"),
      clients_("data/clients.csv"),
      ventes_("data/ventes.csv", "data/lignes_ventes.csv") {}

void ApiServer::demarrer(int port) {
    httplib::Server serveur;

    // Autoriser les appels cross-origin (utile si le frontend est servi séparément)
    serveur.set_pre_routing_handler([](const httplib::Request& req, httplib::Response& res) {
        res.set_header("Access-Control-Allow-Origin", "*");
        res.set_header("Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS");
        res.set_header("Access-Control-Allow-Headers", "Content-Type");
        if (req.method == "OPTIONS") {
            res.status = 204;
            return httplib::Server::HandlerResponse::Handled;
        }
        return httplib::Server::HandlerResponse::Unhandled;
    });

    // Sert le frontend statique (index.html, css/, js/) à la racine du site
    serveur.set_mount_point("/", "../frontend");

    // ======================= PRODUITS =======================

    serveur.Get("/api/produits", [this](const httplib::Request& req, httplib::Response& res) {
        json resultat = json::array();
        std::vector<Produit> produits;
        if (req.has_param("nom")) {
            produits = stock_.rechercherParNom(req.get_param_value("nom"));
        } else if (req.has_param("faible") && req.get_param_value("faible") == "true") {
            produits = stock_.produitsStockFaible();
        } else {
            produits = stock_.tous();
        }
        for (const auto& p : produits) resultat.push_back(produitVersJson(p));
        res.set_content(resultat.dump(), "application/json");
    });

    serveur.Post("/api/produits", [this](const httplib::Request& req, httplib::Response& res) {
        try {
            auto corps = json::parse(req.body);
            Produit p(stock_.prochainId(),
                       corps.at("nom").get<std::string>(),
                       corps.at("categorie").get<std::string>(),
                       corps.at("prix").get<double>(),
                       corps.at("quantite").get<int>(),
                       corps.value("seuilAlerte", 5));
            stock_.ajouterProduit(p);
            res.status = 201;
            res.set_content(produitVersJson(p).dump(), "application/json");
        } catch (const std::exception& e) {
            erreurJson(res, 400, std::string("Requête invalide : ") + e.what());
        }
    });

    serveur.Put(R"(/api/produits/(\d+))", [this](const httplib::Request& req, httplib::Response& res) {
        try {
            int id = std::stoi(req.matches[1]);
            auto corps = json::parse(req.body);
            Produit* existant = stock_.trouverParId(id);
            if (!existant) { erreurJson(res, 404, "Produit introuvable"); return; }

            bool ok = stock_.modifierProduit(
                id,
                corps.value("nom", existant->getNom()),
                corps.value("categorie", existant->getCategorie()),
                corps.value("prix", existant->getPrix()),
                corps.value("quantite", existant->getQuantite()),
                corps.value("seuilAlerte", existant->getSeuilAlerte()));

            if (ok) {
                res.set_content(produitVersJson(*stock_.trouverParId(id)).dump(), "application/json");
            } else {
                erreurJson(res, 404, "Produit introuvable");
            }
        } catch (const std::exception& e) {
            erreurJson(res, 400, std::string("Requête invalide : ") + e.what());
        }
    });

    serveur.Delete(R"(/api/produits/(\d+))", [this](const httplib::Request& req, httplib::Response& res) {
        int id = std::stoi(req.matches[1]);
        if (stock_.supprimerProduit(id)) {
            res.set_content(json{{"succes", true}}.dump(), "application/json");
        } else {
            erreurJson(res, 404, "Produit introuvable");
        }
    });

    // ======================= CLIENTS =======================

    serveur.Get("/api/clients", [this](const httplib::Request& req, httplib::Response& res) {
        json resultat = json::array();
        std::vector<Client> liste = req.has_param("nom")
            ? clients_.rechercherParNom(req.get_param_value("nom"))
            : clients_.tous();
        for (const auto& c : liste) resultat.push_back(clientVersJson(c));
        res.set_content(resultat.dump(), "application/json");
    });

    serveur.Post("/api/clients", [this](const httplib::Request& req, httplib::Response& res) {
        try {
            auto corps = json::parse(req.body);
            Client c(clients_.prochainId(),
                      corps.at("nom").get<std::string>(),
                      corps.value("telephone", ""),
                      corps.value("email", ""));
            clients_.ajouterClient(c);
            res.status = 201;
            res.set_content(clientVersJson(c).dump(), "application/json");
        } catch (const std::exception& e) {
            erreurJson(res, 400, std::string("Requête invalide : ") + e.what());
        }
    });

    serveur.Delete(R"(/api/clients/(\d+))", [this](const httplib::Request& req, httplib::Response& res) {
        int id = std::stoi(req.matches[1]);
        if (clients_.supprimerClient(id)) {
            res.set_content(json{{"succes", true}}.dump(), "application/json");
        } else {
            erreurJson(res, 404, "Client introuvable");
        }
    });

    // ======================= VENTES =======================

    serveur.Get("/api/ventes", [this](const httplib::Request&, httplib::Response& res) {
        json resultat = json::array();
        for (const auto& v : ventes_.toutes()) resultat.push_back(venteVersJson(v));
        res.set_content(resultat.dump(), "application/json");
    });

    serveur.Post("/api/ventes", [this](const httplib::Request& req, httplib::Response& res) {
        try {
            auto corps = json::parse(req.body);
            int clientId = corps.value("clientId", -1);

            std::vector<std::pair<int,int>> panier;
            for (const auto& item : corps.at("panier")) {
                panier.emplace_back(item.at("produitId").get<int>(), item.at("quantite").get<int>());
            }
            if (panier.empty()) { erreurJson(res, 400, "Le panier est vide"); return; }

            auto venteOpt = ventes_.effectuerVente(panier, clientId, stock_, clients_);
            if (!venteOpt) {
                erreurJson(res, 409, "Stock insuffisant pour un ou plusieurs articles");
                return;
            }
            res.status = 201;
            res.set_content(venteVersJson(*venteOpt).dump(), "application/json");
        } catch (const std::exception& e) {
            erreurJson(res, 400, std::string("Requête invalide : ") + e.what());
        }
    });

    // ======================= STATISTIQUES =======================

    serveur.Get("/api/stats", [this](const httplib::Request&, httplib::Response& res) {
        json topProduits = json::array();
        for (const auto& [nom, quantite] : ventes_.produitsLesPlusVendus(5)) {
            topProduits.push_back(json{{"nom", nom}, {"quantite", quantite}});
        }
        json stockFaible = json::array();
        for (const auto& p : stock_.produitsStockFaible()) stockFaible.push_back(produitVersJson(p));

        json resultat{
            {"chiffreAffaires", ventes_.chiffreAffairesTotal()},
            {"valeurStock", stock_.valeurTotaleStock()},
            {"nbVentes", ventes_.toutes().size()},
            {"nbClients", clients_.tous().size()},
            {"nbProduits", stock_.tous().size()},
            {"topProduits", topProduits},
            {"stockFaible", stockFaible}
        };
        res.set_content(resultat.dump(), "application/json");
    });

    std::cout << "Serveur démarré sur http://localhost:" << port << "\n";
    std::cout << "Ouvrez cette adresse dans votre navigateur.\n";
    serveur.listen("0.0.0.0", port);
}
