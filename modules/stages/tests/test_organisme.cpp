#include <iostream>
#include "uincampus/stages/organisme.hpp"

int main() {
    try {
        // On essaie de créer une entreprise valide
        uin::stages::Organisme mon_orga("Orange", "Niamey", "Télécoms");
        std::cout << "Succes : " << mon_orga.nom() << " a ete cree.\n";

        // On teste l'invariant : on essaie de créer une entreprise avec un nom vide
        std::cout << "Test de l'invariant (nom vide)...\n";
        uin::stages::Organisme erreur("", "Adresse inconnue", "Secteur inconnu");
       
    } catch (const std::exception& e) {
        std::cout << "Erreur detectee (c'est normal !) : " << e.what() << "\n";
    }
    return 0;
}
