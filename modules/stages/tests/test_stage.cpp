#include "uincampus/stages/stage.hpp"

#include <iostream>
#include <stdexcept>
#include <string>

int main()
{
    int reussis = 0;
    int echecs = 0;

    auto verifier = [&](const std::string& nom, bool resultat) {
        if (resultat) {
            std::cout << "[OK] " << nom << '\n';
            ++reussis;
        } else {
            std::cout << "[ECHEC] " << nom << '\n';
            ++echecs;
        }
    };

    uin::stages::Organisme organisme(
        "UIN", "Niamey", "Education"
    );

    try {
        uin::stages::Stage stage(
            "Developpement logiciel",
            organisme,
            "ETU001",
            "2026-01-01",
            "2026-06-01"
        );

        verifier("Creation d'un stage valide",
                 stage.sujet() == "Developpement logiciel");

        verifier("Association avec le bon organisme",
                 stage.organisme().nom() == "UIN");

        verifier("Matricule de l'etudiant",
                 stage.matriculeEtudiant() == "ETU001");

        verifier("Dates du stage",
                 stage.dateDebut() == "2026-01-01"
                 && stage.dateFin() == "2026-06-01");

    } catch (const std::exception& e) {
        std::cout << "[ECHEC] Creation valide : " << e.what() << '\n';
        ++echecs;
    }

    auto rejeter = [&](const std::string& nom, auto operation) {
        try {
            operation();
            verifier(nom, false);
        } catch (const std::invalid_argument&) {
            verifier(nom, true);
        }
    };

    rejeter("Rejet d'un sujet vide", [&] {
        uin::stages::Stage s(
            "", organisme, "ETU001", "2026-01-01", "2026-06-01"
        );
    });

    rejeter("Rejet d'un matricule vide", [&] {
        uin::stages::Stage s(
            "Developpement", organisme, "", "2026-01-01", "2026-06-01"
        );
    });

    rejeter("Rejet de dates incoherentes", [&] {
        uin::stages::Stage s(
            "Developpement", organisme, "ETU001",
            "2026-06-01", "2026-01-01"
        );
    });
    uin::stages::Stage cycle(
        "Stage informatique", organisme, "ETU002",
        "2026-01-01", "2026-06-01"
    );

    verifier("Etat initial propose",
             cycle.etat() == uin::stages::EtatStage::propose);

    try {
        cycle.transitionnerVers(uin::stages::EtatStage::convention_signee);
        cycle.transitionnerVers(uin::stages::EtatStage::en_cours);
        cycle.transitionnerVers(uin::stages::EtatStage::rapport_depose);
        cycle.transitionnerVers(uin::stages::EtatStage::soutenu);
        cycle.transitionnerVers(uin::stages::EtatStage::valide);

        verifier("Cycle de vie complet",
                 cycle.etat() == uin::stages::EtatStage::valide);
    } catch (const std::exception&) {
        verifier("Cycle de vie complet", false);
    }

    rejeter("Rejet d'une transition interdite", [&] {
        uin::stages::Stage autre(
            "Stage informatique", organisme, "ETU003",
            "2026-01-01", "2026-06-01"
        );

        autre.transitionnerVers(uin::stages::EtatStage::en_cours);
    });
    std::cout << "\nBilan : " << reussis << " reussis, "
              << echecs << " echecs.\n";

    return echecs == 0 ? 0 : 1;
}
