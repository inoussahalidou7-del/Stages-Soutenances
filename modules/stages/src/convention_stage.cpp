#include "uincampus/stages/convention_stage.hpp"
#include <stdexcept>
#include <utility>

namespace uin::stages {

    ConventionStage::ConventionStage(int identifiant, std::string id_etudiant, int id_organisme, int id_tuteur, int id_enseignant_encadrant, std::string sujet, std::string date_debut, std::string date_fin) //NOLINT
        : identifiant_(identifiant), id_etudiant_(std::move(id_etudiant)), id_organisme_(id_organisme),
          id_tuteur_(id_tuteur), id_enseignant_encadrant_(id_enseignant_encadrant),
          sujet_(std::move(sujet)), date_debut_(std::move(date_debut)), date_fin_(std::move(date_fin)) {

        if (sujet_.empty()) {
            throw std::invalid_argument("Le sujet de la convention ne peut pas etre vide.");
        }
        if (date_debut_ > date_fin_) {
            throw std::invalid_argument("La date de debut doit etre avant la date de fin.");
        }
    }

    bool ConventionStage::verifierInformations() const {
    return !sujet_.empty() && !date_debut_.empty() && !date_fin_.empty()
        && date_debut_ <= date_fin_;
    }

    void ConventionStage::modifierConvention(std::string sujet, std::string date_debut, std::string date_fin) {
        if (sujet.empty() || date_debut > date_fin) {
            throw std::invalid_argument("Convention invalide.");
        }
        sujet_ = std::move(sujet);
        date_debut_ = std::move(date_debut);
        date_fin_ = std::move(date_fin);
    }

} // namespace uin::stages