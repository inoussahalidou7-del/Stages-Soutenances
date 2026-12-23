#include "uincampus/stages/organisme_accueil.hpp"
#include <stdexcept>
#include <utility>
#include <ostream>

namespace uin::stages {

    OrganismeAccueil::OrganismeAccueil(int identifiant, std::string nom, std::string adresse, std::string telephone, std::string email)
        : identifiant_(identifiant), nom_(std::move(nom)), adresse_(std::move(adresse)),
          telephone_(std::move(telephone)), email_(std::move(email)) {
        if (nom_.empty()) {
            throw std::invalid_argument("Le nom de l'organisme ne peut pas etre vide.");
        }
    }
    void OrganismeAccueil::modifierInformations(std::string nom, std::string adresse, std::string telephone, std::string email) {
    if (nom.empty()) {
        throw std::invalid_argument("Le nom ne peut pas etre vide.");
    }
    nom_ = std::move(nom);
    adresse_ = std::move(adresse);
    telephone_ = std::move(telephone);
    email_ = std::move(email);}

    std::ostream& operator<<(std::ostream& os, const OrganismeAccueil& o) {
    os << "Organisme[" << o.identifiant() <<":" << o.nom() << "-" << o.adresse() << "]";
    return os;}

} // namespace uin::stages
