#include "Client.hpp"
#include "Utils.hpp"
#include <stdexcept>
#include <sstream>

Client::Client(int id, const std::string& nom, const std::string& telephone,
               const std::string& email)
    : id_(id), nom_(nom), telephone_(telephone), email_(email) {}

void Client::ajouterPoints(double montantAchat) {
    pointsFidelite_ += static_cast<int>(montantAchat / 10.0);
}

std::string Client::toCSV() const {
    std::ostringstream oss;
    oss << id_ << ';' << nom_ << ';' << telephone_ << ';' << email_ << ';' << pointsFidelite_;
    return oss.str();
}

Client Client::fromCSV(const std::string& ligne) {
    auto champs = Utils::split(ligne, ';');
    if (champs.size() < 5) {
        throw std::runtime_error("Ligne CSV Client invalide: " + ligne);
    }
    Client c;
    c.id_ = std::stoi(champs[0]);
    c.nom_ = champs[1];
    c.telephone_ = champs[2];
    c.email_ = champs[3];
    c.pointsFidelite_ = std::stoi(champs[4]);
    return c;
}
