#include <iostream>
#include <vector>
#include "uincampus/stages/persistance.hpp"

int main() {
    try {
        // Création d'un stage
        uin::stages::Organisme orga("Orange", "Niamey", "Télécoms");
        uin::stages::Stage stage("Dev C++", orga, "ETU-123", "2024-06-01", "2024-08-31");
       
        std::vector<uin::stages::Stage> mes_stages = {stage};

        // Sauvegarde
        uin::stages::sauvegarderStages(mes_stages, "test.json");
        std::cout << "Stage sauvegarde !" << std::endl;

        // Rechargement
        auto charges = uin::stages::chargerStages("test.json");
        std::cout << "Stage recharge : " << charges[0].sujet() << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << std::endl;
    }
    return 0;
}