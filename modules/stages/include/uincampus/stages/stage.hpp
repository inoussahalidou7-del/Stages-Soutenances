#pragma once

#include <string>
#include "uincampus/stages/organisme.hpp"

namespace uin::stages {

enum class EtatStage {
    propose,
    convention_signee,
    en_cours,
    rapport_depose,
    soutenu,
    valide
};

class Stage {
private:
    std::string sujet_;
    Organisme organisme_;
    std::string matricule_etudiant_;
    std::string date_debut_;
    std::string date_fin_;
    EtatStage etat_ = EtatStage::propose;

public:
    Stage(std::string sujet, Organisme organisme,
          std::string matricule_etudiant,
          std::string date_debut, std::string date_fin);

    const std::string& sujet() const;
    const Organisme& organisme() const;
    const std::string& matriculeEtudiant() const;
    const std::string& dateDebut() const;
    const std::string& dateFin() const;

    EtatStage etat() const noexcept;
    void transitionnerVers(EtatStage nouvel_etat);
};

}
