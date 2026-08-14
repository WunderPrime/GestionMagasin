#pragma once
#include "Stock.hpp"
#include "ClientManager.hpp"
#include "VenteManager.hpp"

// Serveur HTTP exposant l'API REST de gestion de magasin,
// et servant également les fichiers statiques du frontend.
class ApiServer {
public:
    ApiServer();

    // Démarre le serveur (bloquant) sur le port donné.
    void demarrer(int port);

private:
    Stock stock_;
    ClientManager clients_;
    VenteManager ventes_;
};
