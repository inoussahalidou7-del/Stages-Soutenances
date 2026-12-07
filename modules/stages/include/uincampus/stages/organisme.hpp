#pragma once
#include <string>
#include <stdexcept>
#include <utility>

namespace uin::stages {

/**
* @brief Represente un organisme d'accueil (une entreprise, une institution).
* Invariant : le nom de l'organisme ne peut jamais etre vide.
*/
class Organisme {
private:
    std::string nom_;
    std::string adresse_;
    std::string secteur_;

public:
    // Constructeur
    Organisme(std::string nom, std::string adresse, std::string secteur)
        : nom_(std::move(nom)), adresse_(std::move(adresse)), secteur_(std::move(secteur)) {
        // Invariant (ET-10) : Le nom est obligatoire
        if (nom_.empty()) {
            throw std::invalid_argument("Le nom de l'organisme ne peut pas etre vide.");
        }
    }

    // Methodes de consultation (const)
    const std::string& nom() const { return nom_; }
    const std::string& adresse() const { return adresse_; }
    const std::string& secteur() const { return secteur_; }
};

} // namespace uin::stages