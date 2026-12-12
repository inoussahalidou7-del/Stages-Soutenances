#pragma once
#include <string>

namespace uin::stages {

/**
* @brief Représente un organisme d'accueil (entreprise, institution).
* Invariant : Le nom de l'organisme ne peut pas être vide.
*/
class OrganismeAccueil {
private:
    int identifiant_;
    std::string nom_;
    std::string adresse_;
    std::string telephone_;
    std::string email_;

public:
    // Constructeur par défaut requis pour la désérialisation JSON
    OrganismeAccueil() = default;

    OrganismeAccueil(int identifiant, std::string nom, std::string adresse, std::string telephone, std::string email);

    int identifiant() const { return identifiant_; }
    const std::string& nom() const { return nom_; }
    const std::string& adresse() const { return adresse_; }
    const std::string& telephone() const { return telephone_; }
    const std::string& email() const { return email_; }
};

} // namespace uin::stages
