#include "Produit.hpp"
#include "Utils.hpp"
#include <stdexcept>
#include <sstream>

Produit::Produit(int id, const std::string& nom, const std::string& categorie,
                  double prix, int quantite, int seuilAlerte)
    : id_(id), nom_(nom), categorie_(categorie), prix_(prix),
      quantite_(quantite), seuilAlerte_(seuilAlerte) {}

void Produit::ajouterStock(int quantite) {
    if (quantite > 0) quantite_ += quantite;
}

bool Produit::retirerStock(int quantite) {
    if (quantite <= 0 || quantite > quantite_) return false;
    quantite_ -= quantite;
    return true;
}

bool Produit::stockFaible() const {
    return quantite_ <= seuilAlerte_;
}

std::string Produit::toCSV() const {
    std::ostringstream oss;
    oss << id_ << ';' << nom_ << ';' << categorie_ << ';'
        << prix_ << ';' << quantite_ << ';' << seuilAlerte_;
    return oss.str();
}

Produit Produit::fromCSV(const std::string& ligne) {
    auto champs = Utils::split(ligne, ';');
    if (champs.size() < 6) {
        throw std::runtime_error("Ligne CSV Produit invalide: " + ligne);
    }
    Produit p;
    p.id_ = std::stoi(champs[0]);
    p.nom_ = champs[1];
    p.categorie_ = champs[2];
    p.prix_ = std::stod(champs[3]);
    p.quantite_ = std::stoi(champs[4]);
    p.seuilAlerte_ = std::stoi(champs[5]);
    return p;
}
