#pragma once
#include <string>

class Produit {
public:
    Produit() = default;
    Produit(int id, const std::string& nom, const std::string& categorie,
            double prix, int quantite, int seuilAlerte = 5);

    int getId() const { return id_; }
    const std::string& getNom() const { return nom_; }
    const std::string& getCategorie() const { return categorie_; }
    double getPrix() const { return prix_; }
    int getQuantite() const { return quantite_; }
    int getSeuilAlerte() const { return seuilAlerte_; }

    void setNom(const std::string& nom) { nom_ = nom; }
    void setCategorie(const std::string& categorie) { categorie_ = categorie; }
    void setPrix(double prix) { prix_ = prix; }
    void setQuantite(int quantite) { quantite_ = quantite; }
    void setSeuilAlerte(int seuil) { seuilAlerte_ = seuil; }

    void ajouterStock(int quantite);
    bool retirerStock(int quantite);
    bool stockFaible() const;

    std::string toCSV() const;
    static Produit fromCSV(const std::string& ligne);

private:
    int id_ = 0;
    std::string nom_;
    std::string categorie_;
    double prix_ = 0.0;
    int quantite_ = 0;
    int seuilAlerte_ = 5;
};
