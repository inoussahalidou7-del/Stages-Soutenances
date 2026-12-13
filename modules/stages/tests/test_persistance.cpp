#include <gtest/gtest.h>
#include "uincampus/stages/persistance.hpp"

TEST(TestPersistance, SauvegardeEtRechargement) {
    uin::stages::GestionnaireStage gestionnaire;
    gestionnaire.ajouterOrganisme(uin::stages::OrganismeAccueil(1, "Orange", "Niamey", "0000", "mail"));
   
    std::string chemin = "test_donnees.json";
    uin::stages::sauvegarderDonnees(gestionnaire, chemin);
   
    uin::stages::GestionnaireStage recharge;
    uin::stages::chargerDonnees(recharge, chemin);
   
    // EXPECT_EQ vérifie l'égalité
    EXPECT_EQ(recharge.organismes().size(), 1);
    EXPECT_EQ(recharge.organismes()[0].nom(), "Orange");
}