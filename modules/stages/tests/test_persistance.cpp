#include <gtest/gtest.h>
#include "uincampus/stages/offre_stage.hpp"
#include "uincampus/stages/persistance.hpp"
#include "uincampus/stages/soutenance.hpp"

TEST(TestPersistance, SauvegardeEtRechargement) {
    uin::stages::GestionnaireStage gestionnaire;
    gestionnaire.ajouterOrganisme(uin::stages::OrganismeAccueil(1, "Orange", "Niamey", "0000", "mail"));
    gestionnaire.ajouterOffre(uin::stages::OffreStage(1,"Developpeur C++","Developpement d'applications informatiques","Bac+2 Informatique", "2026-12-31",10));
    gestionnaire.ajouterJury(uin::stages::Jury("Professeur A", 15.0, "Professeur B", "Professeur C", 10.0));
    gestionnaire.ajouterSoutenance(uin::stages::Soutenance("Gestion des stages", "2026-12-20", "09:00", "Salle 1", gestionnaire.jurys()[0]));
   
    std::string chemin = "test_donnees.json";
    uin::stages::sauvegarderDonnees(gestionnaire, chemin);

    uin::stages::GestionnaireStage recharge;
    uin::stages::chargerDonnees(recharge, chemin);

    // EXPECT_EQ vérifie l'égalité
    EXPECT_EQ(recharge.organismes().size(), 1u);
    EXPECT_EQ(recharge.offres().size(), 1u);
    EXPECT_EQ(recharge.jurys().size(), 1u);
    EXPECT_EQ(recharge.soutenances().size(), 1u);
    EXPECT_EQ(recharge.soutenances()[0].jury().president(), "Professeur A");
}