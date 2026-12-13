#include "uincampus/stages/persistance.hpp"
#include <fstream>

namespace uin::stages {

    // --- Organisme ---
    void to_json(nlohmann::json& j, const Organisme& o) {
        j = nlohmann::json{{"nom", o.nom()}, {"adresse", o.adresse()}, {"secteur", o.secteur()}};
    }

    void from_json(const nlohmann::json& j, Organisme& o) {
        o = Organisme(j.at("nom").get<std::string>(),
                      j.at("adresse").get<std::string>(),
                      j.at("secteur").get<std::string>());
    }

    // --- Stage ---
    void to_json(nlohmann::json& j, const Stage& s) {
        j = nlohmann::json{{"sujet", s.sujet()},
                           {"organisme", s.organisme()},
                           {"matricule_etudiant", s.matriculeEtudiant()},
                           {"date_debut", s.dateDebut()},
                           {"date_fin", s.dateFin()}};
    }

    void from_json(const nlohmann::json& j, Stage& s) {
        s = Stage(j.at("sujet").get<std::string>(),
                  j.at("organisme").get<Organisme>(),
                  j.at("matricule_etudiant").get<std::string>(),
                  j.at("date_debut").get<std::string>(),
                  j.at("date_fin").get<std::string>());
    }

    // --- Persistance ---
    void sauvegarderStages(const std::vector<Stage>& stages, const std::string& chemin) {
        nlohmann::json j = stages; // La bibliothèque gère std::vector automatiquement
        std::ofstream fichier(chemin);
        if (!fichier.is_open()) {
            throw std::runtime_error("Impossible d'ouvrir le fichier en ecriture : " + chemin);
        }
        fichier << j.dump(4); // 4 = indentation pour un fichier lisible
    }

    std::vector<Stage> chargerStages(const std::string& chemin) {
        std::ifstream fichier(chemin);
        if (!fichier.is_open()) {
            throw std::runtime_error("Impossible d'ouvrir le fichier en lecture : " + chemin);
        }
        nlohmann::json j;
        fichier >> j;
        return j.get<std::vector<Stage>>();
    }
}
