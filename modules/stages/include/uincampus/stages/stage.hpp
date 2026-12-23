#pragma once
#include <string>

namespace uin::stages {

enum class EtatStage {
    Propose,
    ConventionSignee,
    EnCours,
    Soutenu,
    Valide
};

/**
* @brief Représente le suivi d'un stage pour un étudiant.
* Invariant : Un stage doit être lié à une convention valide.
*/
class Stage {
private:
    int identifiant_;
    int id_convention_;
    EtatStage etat_;
    std::string date_debut_;
    std::string date_fin_;

public:
    Stage() = default;
    Stage(int identifiant, int id_convention, EtatStage etat, std::string date_debut, std::string date_fin);

    int identifiant() const noexcept;
    int idConvention() const noexcept;
    EtatStage etat() const noexcept;
    const std::string& dateDebut() const noexcept;
    const std::string& dateFin() const noexcept;

    bool transitionValide(EtatStage nouvelEtat) const;
    void changerEtat(EtatStage nouvelEtat);
};

} // namespace uin::stages