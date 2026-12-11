#pragma once
#include <string>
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
    Stage()=default;
    Stage(std::string sujet, Organisme organisme, std::string matricule_etudiant, std::string date_debut, std::string date_fin);

    const std::string& sujet() const;
    const Organisme& organisme() const;
    const std::string& matriculeEtudiant() const;
    const std::string& dateDebut() const;
    const std::string& dateFin() const;
};

} // namespace uin::stages
