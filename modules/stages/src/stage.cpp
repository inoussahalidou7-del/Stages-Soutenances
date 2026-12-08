#include "uincampus/stages/stage.hpp"
#include <stdexcept>
#include <utility>

namespace uin::stages {

    Stage::Stage(std::string sujet, Organisme organisme, std::string matricule_etudiant, std::string date_debut, std::string date_fin)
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
        if (date_debut_ > date_fin_) {
            throw std::invalid_argument("La date de debut doit etre avant la date de fin.");
        }
    }

    const std::string& Stage::sujet() const { return sujet_; }
    const Organisme& Stage::organisme() const { return organisme_; }
    const std::string& Stage::matriculeEtudiant() const { return matricule_etudiant_; }
    const std::string& Stage::dateDebut() const { return date_debut_; }
    const std::string& Stage::dateFin() const { return date_fin_; }

} // namespace uin::stages