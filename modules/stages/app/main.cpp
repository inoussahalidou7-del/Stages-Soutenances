#include <iostream>
#include "uincampus/stages/gestionnaire_stage.hpp"
#include "uincampus/stages/persistance.hpp"

int main() {
    try {
        std::cout << "--- Test du Gestionnaire de Stages ---\n";

        // 1. Création du gestionnaire
        uin::stages::GestionnaireStage gestionnaire;

        // 2. Création des données
        uin::stages::OrganismeAccueil orga(1, "Orange", "Niamey", "80000000", "contact@orange.ne");
       
        uin::stages::ConventionStage convention(1, "ETU-123", 1, 10, 20, "Dev C++", "2024-06-01", "2024-08-31");
       
        uin::stages::Stage stage(1, 1, uin::stages::EtatStage::Propose, "2024-06-01", "2024-08-31");

        // 3. Ajout au gestionnaire
        gestionnaire.ajouterOrganisme(orga);
        gestionnaire.ajouterConvention(convention);
        gestionnaire.ajouterStage(stage);

        // 4. Sauvegarde en JSON (via ta persistance)
        std::string chemin_fichier = "donnees_test.json";
        uin::stages::sauvegarderDonnees(gestionnaire, chemin_fichier);
        std::cout << "Donnees sauvegardees dans " << chemin_fichier << "\n";

        // 5. Rechargement depuis le JSON
        uin::stages::GestionnaireStage gestionnaire_recharge;
        uin::stages::chargerDonnees(gestionnaire_recharge, chemin_fichier);
       
        std::cout << "Rechargement OK !\n";
        std::cout << "Organismes charges : " << gestionnaire_recharge.organismes().size() << "\n";
        std::cout << "Nom du 1er organisme : " << gestionnaire_recharge.organismes()[0].nom() << "\n";

    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << std::endl;
    }
    return 0;
}