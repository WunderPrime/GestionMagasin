#include "ApiServer.hpp"
#include <iostream>

int main() {
    std::cout << "=== Gestion Magasin — API REST ===\n";
    ApiServer serveur;
    serveur.demarrer(8080);
    return 0;
}
