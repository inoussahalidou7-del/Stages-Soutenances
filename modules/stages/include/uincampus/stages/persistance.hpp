#pragma once
#include <string>
#include <vector>
#include "uincampus/stages/stage.hpp"
#include <nlohmann/json.hpp>

namespace uin::stages {

    // Fonctions de sérialisation pour Organisme
    void to_json(nlohmann::json& j, const Organisme& o);
    void from_json(const nlohmann::json& j, Organisme& o);

    // Fonctions de sérialisation pour Stage
    void to_json(nlohmann::json& j, const Stage& s);
    void from_json(const nlohmann::json& j, Stage& s);

    // Fonctions de haut niveau pour la persistance
    void sauvegarderStages(const std::vector<Stage>& stages, const std::string& chemin);
    std::vector<Stage> chargerStages(const std::string& chemin);
}

