#include "Stock.hpp"
#include "Utils.hpp"
#include <fstream>
#include <filesystem>
#include <algorithm>
#include <iostream>

Stock::Stock(std::string cheminFichier) : cheminFichier_(std::move(cheminFichier)) {
    charger();
}

void Stock::charger() {
    produits_.clear();
    std::ifstream fichier(cheminFichier_);
    if (!fichier.is_open()) return;

    std::string ligne;
    while (std::getline(fichier, ligne)) {
        ligne = Utils::trim(ligne);
        if (ligne.empty()) continue;
        try {
            produits_.push_back(Produit::fromCSV(ligne));
        } catch (const std::exception& e) {
            std::cerr << "[Stock] Ligne ignorée : " << e.what() << '\n';
        }
    }
}

void Stock::sauvegarder() const {
    std::filesystem::path chemin(cheminFichier_);
    if (chemin.has_parent_path()) {
        std::filesystem::create_directories(chemin.parent_path());
    }
    std::ofstream fichier(cheminFichier_, std::ios::trunc);
    for (const auto& p : produits_) {
        fichier << p.toCSV() << '\n';
    }
}

int Stock::prochainId() const {
    int maxId = 0;
    for (const auto& p : produits_) maxId = std::max(maxId, p.getId());
    return maxId + 1;
}

void Stock::ajouterProduit(const Produit& p) {
    produits_.push_back(p);
    sauvegarder();
}

bool Stock::supprimerProduit(int id) {
    auto it = std::remove_if(produits_.begin(), produits_.end(),
                              [id](const Produit& p) { return p.getId() == id; });
    if (it == produits_.end()) return false;
    produits_.erase(it, produits_.end());
    sauvegarder();
    return true;
}

bool Stock::modifierProduit(int id, const std::string& nom, const std::string& categorie,
                             double prix, int quantite, int seuilAlerte) {
    Produit* p = trouverParId(id);
    if (!p) return false;
    p->setNom(nom);
    p->setCategorie(categorie);
    p->setPrix(prix);
    p->setQuantite(quantite);
    p->setSeuilAlerte(seuilAlerte);
    sauvegarder();
    return true;
}

Produit* Stock::trouverParId(int id) {
    for (auto& p : produits_) {
        if (p.getId() == id) return &p;
    }
    return nullptr;
}

std::vector<Produit> Stock::rechercherParNom(const std::string& motCle) const {
    std::vector<Produit> resultat;
    std::string motCleMin = motCle;
    std::transform(motCleMin.begin(), motCleMin.end(), motCleMin.begin(), ::tolower);
    for (const auto& p : produits_) {
        std::string nomMin = p.getNom();
        std::transform(nomMin.begin(), nomMin.end(), nomMin.begin(), ::tolower);
        if (nomMin.find(motCleMin) != std::string::npos) {
            resultat.push_back(p);
        }
    }
    return resultat;
}

std::vector<Produit> Stock::rechercherParCategorie(const std::string& categorie) const {
    std::vector<Produit> resultat;
    for (const auto& p : produits_) {
        if (p.getCategorie() == categorie) resultat.push_back(p);
    }
    return resultat;
}

std::vector<Produit> Stock::produitsStockFaible() const {
    std::vector<Produit> resultat;
    for (const auto& p : produits_) {
        if (p.stockFaible()) resultat.push_back(p);
    }
    return resultat;
}

double Stock::valeurTotaleStock() const {
    double total = 0.0;
    for (const auto& p : produits_) {
        total += p.getPrix() * p.getQuantite();
    }
    return total;
}
