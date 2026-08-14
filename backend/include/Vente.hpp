#pragma once
#include <string>
#include <vector>

struct LigneVente {
    int produitId;
    std::string nomProduit;
    double prixUnitaire;
    int quantite;

    double sousTotal() const { return prixUnitaire * quantite; }
};

class Vente {
public:
    Vente() = default;
    Vente(int id, const std::string& date, int clientId);

    int getId() const { return id_; }
    const std::string& getDate() const { return date_; }
    int getClientId() const { return clientId_; }
    const std::vector<LigneVente>& getLignes() const { return lignes_; }

    void ajouterLigne(const LigneVente& ligne);
    double total() const;

private:
    int id_ = 0;
    std::string date_;
    int clientId_ = -1;
    std::vector<LigneVente> lignes_;
};
