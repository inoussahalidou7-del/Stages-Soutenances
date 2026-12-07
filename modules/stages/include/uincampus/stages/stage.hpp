#pragma once
#include <string>
#include <stdexcept>
#include <utility>
#include "uincampus/stages/organisme.hpp"

namespace uin::stages {

/**
* @brief Représente un stage effectué par un étudiant.
* Invariants : Le sujet et le matricule ne peuvent pas être vides.
* La date de début doit être antérieure ou égale à la date de fin.
*/
class Stage {
private:
    std::string sujet_;
    Organisme organisme_; // Composition : un stage possède un organisme
    std::string matricule_etudiant_;
    std::string date_debut_;
    std::string date_fin_;

public:
    // Constructeur
    Stage(std::string sujet, Organisme organisme, std::string matricule_etudiant, std::string date_debut, std::string date_fin)
        : sujet_(std::move(sujet)),
          organisme_(std::move(organisme)),
          matricule_etudiant_(std::move(matricule_etudiant)),
          date_debut_(std::move(date_debut)),
          date_fin_(std::move(date_fin)) {
       
        // Invariants (ET-10)
        if (sujet_.empty()) {
            throw std::invalid_argument("Le sujet du stage ne peut pas etre vide.");
        }
        if (matricule_etudiant_.empty()) {
            throw std::invalid_argument("Le matricule de l'etudiant est obligatoire.");
        }
        // Comparaison de dates au format YYYY-MM-DD (ex: "2024-05-01" < "2024-08-31")
        if (date_debut_ > date_fin_) {
            throw std::invalid_argument("La date de debut doit etre avant la date de fin.");
        }
    }

    // Accesseurs (const - ET-12)
    const std::string& sujet() const { return sujet_; }
    const Organisme& organisme() const { return organisme_; }
    const std::string& matriculeEtudiant() const { return matricule_etudiant_; }
    const std::string& dateDebut() const { return date_debut_; }
    const std::string& dateFin() const { return date_fin_; }
};

} // namespace uin::stages