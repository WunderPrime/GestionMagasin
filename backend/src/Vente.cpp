#include "Vente.hpp"

Vente::Vente(int id, const std::string& date, int clientId)
    : id_(id), date_(date), clientId_(clientId) {}

void Vente::ajouterLigne(const LigneVente& ligne) {
    lignes_.push_back(ligne);
}

double Vente::total() const {
    double total = 0.0;
    for (const auto& l : lignes_) total += l.sousTotal();
    return total;
}
