#pragma once
#include <vector>
#include <fstream>
#include <string>
#include "uincampus/stages/organisme_accueil.hpp"
#include "uincampus/stages/convention_stage.hpp"
#include "uincampus/stages/stage.hpp"
#include "uincampus/stages/offre_stage.hpp"
#include "uincampus/stages/jury.hpp"
#include "uincampus/stages/soutenance.hpp"

namespace uin::stages {

/**
* @brief Centralise les organismes, conventions et stages du module.
* Responsabilités : ajout des entités et accès en lecture aux collections.
*/
class GestionnaireStage {
private:
    std::vector<OrganismeAccueil> organismes_;
    std::vector<ConventionStage> conventions_;
    std::vector<Stage> stages_;
    std::vector<OffreStage> offres_;
    std::vector<Jury> jurys_;
    std::vector<Soutenance> soutenances_;
    mutable std::ofstream journal_;

public:
    GestionnaireStage() = default;

    void ajouterOrganisme(const OrganismeAccueil& orga);
    void ajouterConvention(const ConventionStage& conv);
    void ajouterStage(const Stage& stage);
    void ajouterOffre(const OffreStage& o) { offres_.push_back(o); }
    void ajouterJury(const Jury& j) { jurys_.push_back(j); }
    void ajouterSoutenance(const Soutenance& s) { soutenances_.push_back(s); }
    void modifierOrganisme(int id, std::string nom, std::string adresse, std::string telephone, std::string email);
    void modifierOffre(int id, std::string intitule, std::string description, std::string conditions, std::string date_limite);
    void modifierConvention(int id, std::string sujet, std::string date_debut, std::string date_fin);
    void changerEtatStage(int id, EtatStage nouvelEtat);
    void journaliser(const std::string& message) const;


    const std::vector<OrganismeAccueil>& organismes() const;
    const std::vector<ConventionStage>& conventions() const;
    const std::vector<Stage>& stages() const;
    const std::vector<OffreStage>& offres() const { return offres_; }
    const std::vector<Jury>& jurys() const { return jurys_; }
    const std::vector<Soutenance>& soutenances() const { return soutenances_; }
    
    std::optional<OrganismeAccueil> trouverOrganisme(int identifiant) const;
    std::optional<Stage> trouverStage(int identifiant) const;
    std::optional<ConventionStage> trouverConvention(int id) const;
    std::optional<OffreStage> trouverOffre(int id) const;

    Soutenance& soutenance(std::size_t index);
    const Soutenance& soutenance(std::size_t index) const ;
};

} // namespace uin::stages
