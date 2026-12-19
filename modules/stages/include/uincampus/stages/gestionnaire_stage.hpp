#pragma once
#include <vector>
#include "uincampus/stages/organisme_accueil.hpp"
#include "uincampus/stages/convention_stage.hpp"
#include "uincampus/stages/stage.hpp"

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

public:
    GestionnaireStage() = default;

    void ajouterOrganisme(const OrganismeAccueil& orga);
    void ajouterConvention(const ConventionStage& conv);
    void ajouterStage(const Stage& stage);

    const std::vector<OrganismeAccueil>& organismes() const;
    const std::vector<ConventionStage>& conventions() const;
    const std::vector<Stage>& stages() const;
};

} // namespace uin::stages
