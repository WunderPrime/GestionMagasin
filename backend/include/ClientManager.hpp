#pragma once
#include <vector>
#include <string>
#include "Client.hpp"

class ClientManager {
public:
    explicit ClientManager(std::string cheminFichier);

    void charger();
    void sauvegarder() const;

    int prochainId() const;

    void ajouterClient(const Client& c);
    bool supprimerClient(int id);
    Client* trouverParId(int id);
    std::vector<Client> rechercherParNom(const std::string& motCle) const;

    const std::vector<Client>& tous() const { return clients_; }

private:
    std::string cheminFichier_;
    std::vector<Client> clients_;
};
