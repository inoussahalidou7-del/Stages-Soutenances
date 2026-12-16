#pragma once
#include <string>
#include "uincampus/stages/gestionnaire_stage.hpp"
#include <nlohmann/json.hpp>

namespace uin::stages {

    // OrganismeAccueil
    void to_json(nlohmann::json& j, const OrganismeAccueil& o);
    void from_json(const nlohmann::json& j, OrganismeAccueil& o);

    // ConventionStage
    void to_json(nlohmann::json& j, const ConventionStage& c);
    void from_json(const nlohmann::json& j, ConventionStage& c);

    // Stage
    void to_json(nlohmann::json& j, const Stage& s);
    void from_json(const nlohmann::json& j, Stage& s);

    // Persistance globale
    void sauvegarderDonnees(const GestionnaireStage& gestionnaire, const std::string& chemin);
    void chargerDonnees(GestionnaireStage& gestionnaire, const std::string& chemin);
    void exporterConventionsCSV(const GestionnaireStage& gestionnaire, const std::string& chemin);
}