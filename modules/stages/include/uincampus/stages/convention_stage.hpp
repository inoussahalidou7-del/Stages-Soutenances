#pragma once
#include <string>

namespace uin::stages {

/**
* @brief Représente la convention de stage liant l'étudiant, l'organisme et l'UIN.
* Invariant : Le sujet ne peut pas être vide, et la date de début doit précéder la date de fin.
*/
class ConventionStage {
private:
    int identifiant_;
    std::string id_etudiant_;
    int id_organisme_;
    int id_tuteur_;
    int id_enseignant_encadrant_;
    std::string sujet_;
    std::string date_debut_;
    std::string date_fin_;

public:
    ConventionStage() = default;
    ConventionStage(int identifiant, std::string id_etudiant, int id_organisme, int id_tuteur, int id_enseignant_encadrant, std::string sujet, std::string date_debut, std::string date_fin);

    int identifiant() const { return identifiant_; }
    int idOrganisme() const { return id_organisme_; }
    int idTuteur() const { return id_tuteur_; }
    int idEnseignantEncadrant() const { return id_enseignant_encadrant_; }

    const std::string& idEtudiant() const { return id_etudiant_; }
    const std::string& sujet() const { return sujet_; }
    const std::string& dateDebut() const { return date_debut_; }
    const std::string& dateFin() const { return date_fin_; }

    bool verifierInformations() const;
    void modifierConvention(std::string sujet, std::string date_debut, std::string date_fin);

};

} // namespace uin::stages
