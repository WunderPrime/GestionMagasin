#pragma once
#include <vector>
#include <string>
#include "Produit.hpp"

class Stock {
public:
    explicit Stock(std::string cheminFichier);

    void charger();
    void sauvegarder() const;

    int prochainId() const;

    void ajouterProduit(const Produit& p);
    bool supprimerProduit(int id);
    bool modifierProduit(int id, const std::string& nom, const std::string& categorie,
                          double prix, int quantite, int seuilAlerte);

    Produit* trouverParId(int id);
    std::vector<Produit> rechercherParNom(const std::string& motCle) const;
    std::vector<Produit> rechercherParCategorie(const std::string& categorie) const;

    const std::vector<Produit>& tous() const { return produits_; }
    std::vector<Produit> produitsStockFaible() const;

    double valeurTotaleStock() const;

private:
    std::string cheminFichier_;
    std::vector<Produit> produits_;
};
