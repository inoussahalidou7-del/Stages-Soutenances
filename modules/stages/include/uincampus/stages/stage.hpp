#pragma once
#include <string>
#include <stdexcept>

namespace uin::stages {

// Énumération pour les états du stage (STG-03)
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

    int identifiant() const { return identifiant_; }
    int idConvention() const { return id_convention_; }
    EtatStage etat() const { return etat_; }
    const std::string& dateDebut() const { return date_debut_; }
    const std::string& dateFin() const { return date_fin_; }

    // Méthode pour changer d'état (la logique de transition sera gérée par ton camarade)
    void changerEtat(EtatStage nouvelEtat) { etat_ = nouvelEtat; }
};

} // namespace uin::stages