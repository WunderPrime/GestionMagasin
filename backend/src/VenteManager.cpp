#include "VenteManager.hpp"
#include "Utils.hpp"
#include <fstream>
#include <filesystem>
#include <algorithm>
#include <map>
#include <iostream>

VenteManager::VenteManager(std::string cheminVentes, std::string cheminLignes)
    : cheminVentes_(std::move(cheminVentes)), cheminLignes_(std::move(cheminLignes)) {
    charger();
}

void VenteManager::charger() {
    ventes_.clear();

    std::ifstream fVentes(cheminVentes_);
    std::string ligne;
    while (fVentes.is_open() && std::getline(fVentes, ligne)) {
        ligne = Utils::trim(ligne);
        if (ligne.empty()) continue;
        auto champs = Utils::split(ligne, ';');
        if (champs.size() < 3) continue;
        try {
            int id = std::stoi(champs[0]);
            std::string date = champs[1];
            int clientId = std::stoi(champs[2]);
            ventes_.emplace_back(id, date, clientId);
        } catch (const std::exception& e) {
            std::cerr << "[VenteManager] En-tête ignoré : " << e.what() << '\n';
        }
    }

    std::ifstream fLignes(cheminLignes_);
    while (fLignes.is_open() && std::getline(fLignes, ligne)) {
        ligne = Utils::trim(ligne);
        if (ligne.empty()) continue;
        auto champs = Utils::split(ligne, ';');
        if (champs.size() < 5) continue;
        try {
            int venteId = std::stoi(champs[0]);
            LigneVente l;
            l.produitId = std::stoi(champs[1]);
            l.nomProduit = champs[2];
            l.prixUnitaire = std::stod(champs[3]);
            l.quantite = std::stoi(champs[4]);

            auto it = std::find_if(ventes_.begin(), ventes_.end(),
                                    [venteId](const Vente& v) { return v.getId() == venteId; });
            if (it != ventes_.end()) it->ajouterLigne(l);
        } catch (const std::exception& e) {
            std::cerr << "[VenteManager] Ligne de détail ignorée : " << e.what() << '\n';
        }
    }
}

void VenteManager::sauvegarder() const {
    std::filesystem::path chemin(cheminVentes_);
    if (chemin.has_parent_path()) {
        std::filesystem::create_directories(chemin.parent_path());
    }
    std::ofstream fVentes(cheminVentes_, std::ios::trunc);
    std::ofstream fLignes(cheminLignes_, std::ios::trunc);

    for (const auto& v : ventes_) {
        fVentes << v.getId() << ';' << v.getDate() << ';' << v.getClientId() << '\n';
        for (const auto& l : v.getLignes()) {
            fLignes << v.getId() << ';' << l.produitId << ';' << l.nomProduit << ';'
                    << l.prixUnitaire << ';' << l.quantite << '\n';
        }
    }
}

int VenteManager::prochainId() const {
    int maxId = 0;
    for (const auto& v : ventes_) maxId = std::max(maxId, v.getId());
    return maxId + 1;
}

std::optional<Vente> VenteManager::effectuerVente(const std::vector<std::pair<int,int>>& panier,
                                                    int clientId,
                                                    Stock& stock,
                                                    ClientManager& clients) {
    for (const auto& [produitId, quantite] : panier) {
        Produit* p = stock.trouverParId(produitId);
        if (!p || p->getQuantite() < quantite) {
            return std::nullopt;
        }
    }

    Vente vente(prochainId(), Utils::dateHeureActuelle(), clientId);

    for (const auto& [produitId, quantite] : panier) {
        Produit* p = stock.trouverParId(produitId);
        p->retirerStock(quantite);
        LigneVente ligne{produitId, p->getNom(), p->getPrix(), quantite};
        vente.ajouterLigne(ligne);
    }

    stock.sauvegarder();

    if (clientId != -1) {
        Client* c = clients.trouverParId(clientId);
        if (c) {
            c->ajouterPoints(vente.total());
            clients.sauvegarder();
        }
    }

    ventes_.push_back(vente);
    sauvegarder();
    return vente;
}

double VenteManager::chiffreAffairesTotal() const {
    double total = 0.0;
    for (const auto& v : ventes_) total += v.total();
    return total;
}

std::vector<std::pair<std::string,int>> VenteManager::produitsLesPlusVendus(int topN) const {
    std::map<std::string,int> compteurs;
    for (const auto& v : ventes_) {
        for (const auto& l : v.getLignes()) {
            compteurs[l.nomProduit] += l.quantite;
        }
    }

    std::vector<std::pair<std::string,int>> resultat(compteurs.begin(), compteurs.end());
    std::sort(resultat.begin(), resultat.end(),
              [](const auto& a, const auto& b) { return a.second > b.second; });

    if (static_cast<int>(resultat.size()) > topN) resultat.resize(topN);
    return resultat;
}
