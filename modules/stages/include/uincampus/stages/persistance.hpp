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

    // OffreStage
    void to_json(nlohmann::json& j, const OffreStage& o);
    void from_json(const nlohmann::json& j, OffreStage& o);

    // Jury
    void to_json(nlohmann::json& j, const Jury& jr);
    void from_json(const nlohmann::json& j, Jury& jr);

    // Soutenance
    void to_json(nlohmann::json& j, const Soutenance& s);
    void from_json(const nlohmann::json& j, Soutenance& s);

    // Persistance globale
    void sauvegarderDonnees(const GestionnaireStage& gestionnaire, const std::string& chemin);
    void chargerDonnees(GestionnaireStage& gestionnaire, const std::string& chemin);
    void exporterConventionsCSV(const GestionnaireStage& gestionnaire, const std::string& chemin);
}