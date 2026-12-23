#include "uincampus/stages/stage.hpp"
#include <stdexcept>
#include <utility>

namespace uin::stages {

    Stage::Stage(int identifiant, int id_convention, EtatStage etat, std::string date_debut, std::string date_fin) //NOLINT
        : identifiant_(identifiant),
          id_convention_(id_convention),
          etat_(etat),
          date_debut_(std::move(date_debut)),
          date_fin_(std::move(date_fin)) {
        if (date_debut_ > date_fin_) {
            throw std::invalid_argument("La date de debut doit etre avant la date de fin.");
        }
    }

    int Stage::identifiant() const noexcept { return identifiant_; }
    int Stage::idConvention() const noexcept { return id_convention_; }
    EtatStage Stage::etat() const noexcept { return etat_; }
    const std::string& Stage::dateDebut() const noexcept { return date_debut_; }
    const std::string& Stage::dateFin() const noexcept { return date_fin_; }

    bool Stage::transitionValide(EtatStage nouvelEtat) const {
        switch (etat_) {
            case EtatStage::Propose:
                return nouvelEtat == EtatStage::ConventionSignee;
            case EtatStage::ConventionSignee:
                return nouvelEtat == EtatStage::EnCours;
            case EtatStage::EnCours:
                return nouvelEtat == EtatStage::Soutenu;
            case EtatStage::Soutenu:
                return nouvelEtat == EtatStage::Valide;
            case EtatStage::Valide:
                return false;
        }
        return false;
    }

    void Stage::changerEtat(EtatStage nouvelEtat) {
        if (!transitionValide(nouvelEtat)) {
            throw std::invalid_argument("Transition d'etat interdite.");
        }
        etat_ = nouvelEtat;
    }

} // namespace uin::stages
