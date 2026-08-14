#pragma once
#include <string>

class Client {
public:
    Client() = default;
    Client(int id, const std::string& nom, const std::string& telephone,
           const std::string& email);

    int getId() const { return id_; }
    const std::string& getNom() const { return nom_; }
    const std::string& getTelephone() const { return telephone_; }
    const std::string& getEmail() const { return email_; }
    int getPointsFidelite() const { return pointsFidelite_; }

    void setNom(const std::string& nom) { nom_ = nom; }
    void setTelephone(const std::string& tel) { telephone_ = tel; }
    void setEmail(const std::string& email) { email_ = email; }

    void ajouterPoints(double montantAchat);

    std::string toCSV() const;
    static Client fromCSV(const std::string& ligne);

private:
    int id_ = 0;
    std::string nom_;
    std::string telephone_;
    std::string email_;
    int pointsFidelite_ = 0;
};
