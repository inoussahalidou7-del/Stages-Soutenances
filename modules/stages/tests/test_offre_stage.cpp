#include "uincampus/stages/offre_stage.hpp"
#include "uincampus/stages/organisme_accueil.hpp"
#include <cassert>
#include <stdexcept>
#include <iostream>
#include <sstream>

using namespace uin::stages;

int main()
{
    OrganismeAccueil organisme(
        1,
        "SONITEL",
        "Niamey",
        "80000000",
        "contact@sonitel.ne"
    );

    OffreStage offre(
        1,
        "Developpeur C++",
        "Developpement d'applications informatiques",
        "Bac+2 Informatique",
        "2026-12-31",
        10
    );
    
    assert(offre.identifiant() == 1);
    assert(offre.intitule() == "Developpeur C++");
    assert(offre.description() == "Developpement d'applications informatiques");
    assert(offre.conditions() == "Bac+2 Informatique");
    assert(offre.dateLimite() == "2026-12-31");
    assert(offre.idOrganisme() == 10);

    OffreStage copie = offre;
    assert(offre==copie);

    bool erreur_intitule = false;

    try {
        OffreStage mauvaise(2,"","Description valide", "Conditions", "2026-12-31", 10);
    } catch (const std::invalid_argument&) {
        erreur_intitule = true;
    }

    assert(erreur_intitule);

    bool erreur_description = false;

    try {
        OffreStage mauvaise(3, "Intitule valide", "", "Conditions", "2026-12-31", 10);
    } catch (const std::invalid_argument&) {
        erreur_description = true;
    }

    assert(erreur_description);

    bool erreur_date = false;
    try {
        OffreStage mauvaise(4, "Intitule valide", "Description valide", "Conditions", "", 10);
    } catch (const std::invalid_argument&) {
        erreur_date = true;
    }
    assert(erreur_date);

    offre.modifierOffre("Developpeur C++ Senior","Developpement d'applications critiques","Bac+2 + experience", "2027-01-15");

    assert(offre.intitule() == "Developpeur C++ Senior");
    assert(offre.description() == "Developpement d'applications critiques");
    assert(offre.conditions() == "Bac+2 + experience");
    assert(offre.dateLimite() == "2027-01-15");

    std::ostringstream sortie;
    sortie << offre;
    assert(sortie.str().find("Developpeur C++ Senior") != std::string::npos);

    std::cout << "Tous les tests OffreStage sont reussis.\n";
    return 0;
}

