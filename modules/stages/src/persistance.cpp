#include "uincampus/stages/persistance.hpp"
#include <fstream>
#include <stdexcept>

namespace uin::stages {

    // --- Organisme ---
    void to_json(nlohmann::json& j, const OrganismeAccueil& o) {
        j = nlohmann::json{{"id", o.identifiant()}, {"nom", o.nom()}, {"adresse", o.adresse()}, {"tel", o.telephone()}, {"email", o.email()}};
    }
    void from_json(const nlohmann::json& j, OrganismeAccueil& o) {
        o = OrganismeAccueil(j.at("id").get<int>(), j.at("nom").get<std::string>(), j.at("adresse").get<std::string>(), j.at("tel").get<std::string>(), j.at("email").get<std::string>());
    }

    // --- Convention ---
    void to_json(nlohmann::json& j, const ConventionStage& c) {
        j = nlohmann::json{{"id", c.identifiant()}, {"id_etudiant", c.idEtudiant()}, {"id_organisme", c.idOrganisme()}, {"id_tuteur", c.idTuteur()}, {"id_ens", c.idEnseignantEncadrant()}, {"sujet", c.sujet()}, {"debut", c.dateDebut()}, {"fin", c.dateFin()}};
    }
    void from_json(const nlohmann::json& j, ConventionStage& c) {
        c = ConventionStage(j.at("id").get<int>(), j.at("id_etudiant").get<std::string>(), j.at("id_organisme").get<int>(), j.at("id_tuteur").get<int>(), j.at("id_ens").get<int>(), j.at("sujet").get<std::string>(), j.at("debut").get<std::string>(), j.at("fin").get<std::string>());
    }

    // --- Stage ---
    void to_json(nlohmann::json& j, const Stage& s) {
        // On sauvegarde l'état sous forme d'entier pour éviter les problèmes de texte
        j = nlohmann::json{{"id", s.identifiant()}, {"id_conv", s.idConvention()}, {"etat", static_cast<int>(s.etat())}, {"debut", s.dateDebut()}, {"fin", s.dateFin()}};
    }
    void from_json(const nlohmann::json& j, Stage& s) {
        s = Stage(j.at("id").get<int>(), j.at("id_conv").get<int>(), static_cast<EtatStage>(j.at("etat").get<int>()), j.at("debut").get<std::string>(), j.at("fin").get<std::string>());
    }

    // --- Persistance Globale ---
    void sauvegarderDonnees(const GestionnaireStage& gestionnaire, const std::string& chemin) {
        nlohmann::json j;
        j["organismes"] = gestionnaire.organismes();
        j["conventions"] = gestionnaire.conventions();
        j["stages"] = gestionnaire.stages();

        std::ofstream fichier(chemin);
        if (!fichier.is_open()) throw std::runtime_error("Impossible d'ouvrir le fichier en ecriture.");
        fichier << j.dump(4);
    }

    void chargerDonnees(GestionnaireStage& gestionnaire, const std::string& chemin) {
        std::ifstream fichier(chemin);
        if (!fichier.is_open()) throw std::runtime_error("Impossible d'ouvrir le fichier en lecture.");
        nlohmann::json j;
        fichier >> j;

        for (const auto& item : j.at("organismes")) gestionnaire.ajouterOrganisme(item.get<OrganismeAccueil>());
        for (const auto& item : j.at("conventions")) gestionnaire.ajouterConvention(item.get<ConventionStage>());
        for (const auto& item : j.at("stages")) gestionnaire.ajouterStage(item.get<Stage>());
    }

    void exporterConventionsCSV(const GestionnaireStage& gestionnaire, const std::string& chemin) {
        std::ofstream fichier(chemin, std::ios::binary);
        if (!fichier.is_open()) { throw std::runtime_error("Impossible d'ouvrir le fichier CSV : " + chemin);
        }

        // BOM pour Excel français
        fichier << "\xEF\xBB\xBF";

        fichier << "id;id_etudiant;id_organisme;id_tuteur;id_enseignant;sujet;date_debut;date_fin\n";

        for (const auto& c : gestionnaire.conventions()) {
            fichier << c.identifiant() << ';'
                << c.idEtudiant() << ';'
                << c.idOrganisme() << ';'
                << c.idTuteur() << ';'
                << c.idEnseignantEncadrant() << ';'
                << c.sujet() << ';'
                << c.dateDebut() << ';'
                << c.dateFin() << '\n';
        }
    }
}
