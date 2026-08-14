#pragma once
#include <vector>
#include <string>
#include <optional>
#include "Vente.hpp"
#include "Stock.hpp"
#include "ClientManager.hpp"

class VenteManager {
public:
    VenteManager(std::string cheminVentes, std::string cheminLignes);

    void charger();
    void sauvegarder() const;

    int prochainId() const;

    std::optional<Vente> effectuerVente(const std::vector<std::pair<int,int>>& panier,
                                          int clientId,
                                          Stock& stock,
                                          ClientManager& clients);

    const std::vector<Vente>& toutes() const { return ventes_; }

    double chiffreAffairesTotal() const;
    std::vector<std::pair<std::string,int>> produitsLesPlusVendus(int topN = 5) const;

private:
    std::string cheminVentes_;
    std::string cheminLignes_;
    std::vector<Vente> ventes_;
};
