#include "uincampus/stages/stage.hpp"

#include <stdexcept>
#include <utility>

namespace uin::stages {

Stage::Stage(std::string sujet, Organisme organisme,
             std::string matricule_etudiant,
             std::string date_debut, std::string date_fin)
    : sujet_(std::move(sujet)),
      organisme_(std::move(organisme)),
      matricule_etudiant_(std::move(matricule_etudiant)),
      date_debut_(std::move(date_debut)),
      date_fin_(std::move(date_fin))
{
    if (sujet_.empty() || matricule_etudiant_.empty()) {
        throw std::invalid_argument(
            "Le sujet et le matricule sont obligatoires."
        );
    }

    if (date_debut_ > date_fin_) {
        throw std::invalid_argument(
            "Dates du stage incoherentes."
        );
    }
}

const std::string& Stage::sujet() const
{
    return sujet_;
}

const Organisme& Stage::organisme() const
{
    return organisme_;
}

const std::string& Stage::matriculeEtudiant() const
{
    return matricule_etudiant_;
}

const std::string& Stage::dateDebut() const
{
    return date_debut_;
}

const std::string& Stage::dateFin() const
{
    return date_fin_;
}

EtatStage Stage::etat() const noexcept
{
    return etat_;
}

void Stage::transitionnerVers(EtatStage nouvel_etat)
{
    const int actuel = static_cast<int>(etat_);
    const int suivant = static_cast<int>(nouvel_etat);

    if (suivant != actuel + 1) {
        throw std::invalid_argument(
            "Transition de stage interdite."
        );
    }

    etat_ = nouvel_etat;
}

} // namespace uin::stages
