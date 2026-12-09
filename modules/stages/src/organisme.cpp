#include "uincampus/stages/organisme.hpp"
#include <stdexcept>
#include <utility>

namespace uin::stages {

    Organisme::Organisme(std::string nom, std::string adresse, std::string secteur)
        : nom_(std::move(nom)), adresse_(std::move(adresse)), secteur_(std::move(secteur)) {
        // Invariant (ET-10) : Le nom est obligatoire
        if (nom_.empty()) {
            throw std::invalid_argument("Le nom de l'organisme ne peut pas etre vide.");
        }
    }

    const std::string& Organisme::nom() const { return nom_; }
    const std::string& Organisme::adresse() const { return adresse_; }
    const std::string& Organisme::secteur() const { return secteur_; }

} // namespace uin::stages