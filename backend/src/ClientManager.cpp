#include "ClientManager.hpp"
#include "Utils.hpp"
#include <fstream>
#include <filesystem>
#include <algorithm>
#include <iostream>

ClientManager::ClientManager(std::string cheminFichier) : cheminFichier_(std::move(cheminFichier)) {
    charger();
}

void ClientManager::charger() {
    clients_.clear();
    std::ifstream fichier(cheminFichier_);
    if (!fichier.is_open()) return;

    std::string ligne;
    while (std::getline(fichier, ligne)) {
        ligne = Utils::trim(ligne);
        if (ligne.empty()) continue;
        try {
            clients_.push_back(Client::fromCSV(ligne));
        } catch (const std::exception& e) {
            std::cerr << "[ClientManager] Ligne ignorée : " << e.what() << '\n';
        }
    }
}

void ClientManager::sauvegarder() const {
    std::filesystem::path chemin(cheminFichier_);
    if (chemin.has_parent_path()) {
        std::filesystem::create_directories(chemin.parent_path());
    }
    std::ofstream fichier(cheminFichier_, std::ios::trunc);
    for (const auto& c : clients_) {
        fichier << c.toCSV() << '\n';
    }
}

int ClientManager::prochainId() const {
    int maxId = 0;
    for (const auto& c : clients_) maxId = std::max(maxId, c.getId());
    return maxId + 1;
}

void ClientManager::ajouterClient(const Client& c) {
    clients_.push_back(c);
    sauvegarder();
}

bool ClientManager::supprimerClient(int id) {
    auto it = std::remove_if(clients_.begin(), clients_.end(),
                              [id](const Client& c) { return c.getId() == id; });
    if (it == clients_.end()) return false;
    clients_.erase(it, clients_.end());
    sauvegarder();
    return true;
}

Client* ClientManager::trouverParId(int id) {
    for (auto& c : clients_) {
        if (c.getId() == id) return &c;
    }
    return nullptr;
}

std::vector<Client> ClientManager::rechercherParNom(const std::string& motCle) const {
    std::vector<Client> resultat;
    std::string motCleMin = motCle;
    std::transform(motCleMin.begin(), motCleMin.end(), motCleMin.begin(), ::tolower);
    for (const auto& c : clients_) {
        std::string nomMin = c.getNom();
        std::transform(nomMin.begin(), nomMin.end(), nomMin.begin(), ::tolower);
        if (nomMin.find(motCleMin) != std::string::npos) {
            resultat.push_back(c);
        }
    }
    return resultat;
}
