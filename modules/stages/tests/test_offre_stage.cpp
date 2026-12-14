#include "uincampus/stages/offre_stage.hpp"
#include "uincampus/stages/organisme_accueil.hpp"
#include <cassert>
#include <stdexcept>
#include <iostream>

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
        "Developpeur C++",
        "Developpement d'applications informatiques",
        organisme
    );

    assert(offre.titre() == "Developpeur C++");
    assert(offre.description() ==
           "Developpement d'applications informatiques");
    assert(offre.organisme().nom() == "SONITEL");

    bool erreur_titre = false;

    try {
        OffreStage mauvaise(
            "",
            "Description valide",
            organisme
        );
    } catch (const std::invalid_argument&) {
        erreur_titre = true;
    }

    assert(erreur_titre);

    bool erreur_description = false;

    try {
        OffreStage mauvaise(
            "Developpeur",
            "",
            organisme
        );
    } catch (const std::invalid_argument&) {
        erreur_description = true;
    }

    assert(erreur_description);

    std::cout << "Tous les tests OffreStage sont reussis.\n";

    return 0;
}
