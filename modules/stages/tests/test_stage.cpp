#include <iostream>
#include "uincampus/stages/stage.hpp"

int main() {
    try {
        uin::stages::Organisme orga("Orange", "Niamey", "Télécoms");
       
        // Test valide
        uin::stages::Stage mon_stage("Developpement Web", orga, "ETU-123", "2024-06-01", "2024-08-31");
        std::cout << "Succes : Stage '" << mon_stage.sujet() << "' cree pour l'organisme " << mon_stage.organisme().nom() << ".\n";

        // Test invariant (date incorrecte)
        std::cout << "Test de l'invariant (dates inversees)...\n";
        uin::stages::Stage erreur("Test", orga, "ETU-123", "2024-09-01", "2024-06-01");
       
    } catch (const std::exception& e) {
        std::cout << "Erreur detectee (c'est normal !) : " << e.what() << "\n";
    }
    return 0;
}