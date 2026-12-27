#include <exception>
#include <iostream>
#include <string>
#include <fstream>
#include <regex>
#include <cctype>
#include <stdexcept>
#include "uincampus/stages/gestionnaire_stage.hpp"
#include "uincampus/stages/persistance.hpp"
#include "uincampus/stages/soutenance.hpp"
#include "uincampus/stages/service_planning.hpp"

using namespace uin::stages;

// ==========================================
// FONCTIONS DE SAISIE ROBUSTE
// ==========================================

// 1. Lit un entier (rejette les lettres)
int lireEntier(const std::string& message) {
    int valeur;
    while (true) {std::cout << message;
        std::string saisie;
        std::getline(std::cin, saisie);
        try {
            std::size_t pos;
            valeur = std::stoi(saisie, &pos);
            if (pos != saisie.length()) throw std::invalid_argument("Caracteres invalides.");
            return valeur;
        } catch (...) {
            std::cout << "Erreur : veuillez entrer un nombre valide.\n";
        }
    }
}
// 2. Lit un texte - refuse le vide et exige au moins une lettre
std::string lireTexte(const std::string& message) {
    std::string saisie;
    while (true) {
        std::cout << message;
        std::getline(std::cin, saisie);
        bool contientLettre = false;
        for (char c : saisie) {
            if (std::isalpha(static_cast<unsigned char>(c))) { contientLettre = true; break; }
        }
        if (!saisie.empty() && contientLettre) return saisie;
        std::cout << "Erreur : le texte doit contenir au moins une lettre et ne pas etre vide.\n";
    }
}
// 3. Valide un Nom (Lettres, espaces, tirets, apostrophes uniquement)
std::string lireNom(const std::string& message) {
    std::string saisie;
    std::regex formatNom(R"(^[a-zA-Z\s\-']+$)");
    while (true) {
        std::cout << message;
        std::getline(std::cin, saisie);
        if (std::regex_match(saisie, formatNom)) return saisie;
        std::cout << "Erreur : le nom ne doit contenir que des lettres.\n";
    }
}
// 4. Valide une Adresse (Lettres et chiffres)
std::string lireAdresse(const std::string& message) {
    std::string saisie;
    std::regex formatAdresse(R"(^[a-zA-Z0-9\s\-',\.]+$)");
    while (true) {
        std::cout << message;
        std::getline(std::cin, saisie);
        bool aLettre = false;
        for (char c : saisie) {
            if (std::isalpha(static_cast<unsigned char>(c))) { aLettre = true; break; }
        }
        if (std::regex_match(saisie, formatAdresse) && aLettre) return saisie;
        std::cout << "Erreur : adresse invalide.\n";
    }
}
// 5. Valide un Téléphone (Chiffres, espaces, tirets, +)
std::string lireTelephone(const std::string& message) {
    std::string saisie;
    std::regex formatTel(R"(^[0-9\s\-+]+$)");
    while (true) {
        std::cout << message;
        std::getline(std::cin, saisie);
        if (std::regex_match(saisie, formatTel)) return saisie;
        std::cout << "Erreur : telephone invalide.\n";
    }
}
// 6. Valide un Email
std::string lireEmail(const std::string& message) {
    std::string saisie;
    std::regex formatEmail(R"(^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$)");
    while (true) {
        std::cout << message;
        std::getline(std::cin, saisie);
        if (std::regex_match(saisie, formatEmail)) return saisie;
        std::cout << "Erreur : email invalide, ex:(contact@org.ne)\n";
    }
}
// 7. Valide une Date réelle (Format AAAA-MM-JJ + vérification du calendrier)
std::string lireDate(const std::string& message) {
    std::string saisie;
    std::regex formatDate(R"(^\d{4}-\d{2}-\d{2}$)");
    while (true) {
        std::cout << message;
        std::getline(std::cin, saisie);
        if (std::regex_match(saisie, formatDate)) {
            int annee = std::stoi(saisie.substr(0, 4));
            int mois = std::stoi(saisie.substr(5, 2));
            int jour = std::stoi(saisie.substr(8, 2));
            bool estValide = true;
            if (mois < 1 || mois > 12) {
                estValide = false;
            } else {
                int joursDansMois[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};
                if ((annee % 4 == 0 && annee % 100 != 0) || (annee % 400 == 0)) joursDansMois[2] = 29;
                if (jour < 1 || jour > joursDansMois[mois]) estValide = false;
            }
            if (estValide) return saisie;
        }
        std::cout << "Erreur : date invalide, format AAAA-MM-JJ .\n";
    }
}
// 8. Lire Double
double lireDouble(const std::string& message) {
    double valeur;
    while (true) {
        std::cout << message;
        std::string saisie;
        std::getline(std::cin, saisie);
        try {
            std::size_t pos;
            valeur = std::stod(saisie, &pos);
            if (pos != saisie.length()) throw std::invalid_argument("Caracteres invalides.");
            return valeur;
        } catch (...) {
            std::cout << "Erreur : veuillez entrer un nombre valide.\n";
        }
    }
}
// Lire Heure
std::string lireHeure(const std::string& message) {
    std::string saisie;
    std::regex formatHeure(R"(^([01]\d|2[0-3]):[0-5]\d$)");
    while (true) {
        std::cout << message;
        std::getline(std::cin, saisie);
        if (std::regex_match(saisie, formatHeure)){
            if (saisie.size() == 4){ 
            saisie= "0" + saisie;
        }
        return saisie;
        }
        std::cout << "Erreur : heure invalide. Utilisez HH:MM (ex: 09:00).\n";
    }
}

// ==========================================
// SOUS-MENUS
// ==========================================

void menuOrganismes(GestionnaireStage& g) {
    int choix = -1;
    while (choix != 0) {
        std::cout << "\n--- Organismes ---\n";
        std::cout << "1. Ajouter un organisme \n2. Afficher les organismes \n3. Modifier un organisme\n4. Consulter un organisme\n0. Retour\n";
        choix = lireEntier("Votre choix : ");

        if (choix == 1) {
            int id = lireEntier("ID : ");
            std::string nom = lireNom("Nom : ");
            std::string adresse = lireAdresse("Adresse : ");
            std::string tel = lireTelephone("Telephone : ");
            std::string email = lireEmail("Email : ");
            try {
                g.ajouterOrganisme(OrganismeAccueil(id, nom, adresse, tel, email));
                std::cout << "Organisme ajoute !\n";
                std::clog << "[INFO] Ajout organisme id=" << id << "\n";
            } catch (const std::exception& e) { std::cout << "Erreur : " << e.what() << "\n"; }
        } else if (choix == 2) {
            if (g.organismes().empty()) {
                std::cout << "Aucun organisme.\n";
            } else {
                for (std::size_t i = 0; i < g.organismes().size(); ++i) {
                    std::cout << "[" << i << "] " << g.organismes()[i] << "\n";
                }
            }
        } else if (choix == 3) {
            int id = lireEntier("ID a modifier : ");
            auto opt = g.trouverOrganisme(id);
            if (!opt) { std::cout << "Introuvable.\n"; continue; }
            std::string nom = lireNom("Nouveau nom : ");
            std::string adresse = lireAdresse("Nouvelle adresse : ");
            std::string tel = lireTelephone("Nouveau telephone : ");
            std::string email = lireEmail("Nouvel email : ");
            try {
                g.modifierOrganisme(id, nom, adresse, tel, email);
                std::cout << "Organisme modifie !\n";
            } catch (const std::exception& e) { std::cout << "Erreur : " << e.what() << "\n"; }
        } else if (choix == 4) {
            int id = lireEntier("ID a consulter : ");
            auto opt = g.trouverOrganisme(id);
            if (!opt) std::cout << "Introuvable.\n";
            else std::cout << *opt << "\n";
        }
    }
}

void menuOffres(GestionnaireStage& g) {
    int choix = -1;
    while (choix != 0) {
        std::cout << "\n--- Offres de stage ---\n";
        std::cout << "1. Publier une offre\n2. Afficher les offres\n3. Modifier une offre\n4. Consulter une offre\n0. Retour\n";
        choix = lireEntier("Votre choix : ");

        if (choix == 1) {
            int id = lireEntier("ID : ");
            std::string intitule = lireTexte("Intitule : ");
            std::string desc = lireTexte("Description : ");
            std::string cond = lireTexte("Conditions : ");
            std::string dateLim = lireDate("Date limite : ");
            int idOrga = lireEntier("ID Organisme : ");
            try {
                g.ajouterOffre(OffreStage(id, intitule, desc, cond, dateLim, idOrga));
                std::cout << "Offre ajoutee !\n";
                std::clog << "[INFO] Ajout offre id=" << id << "\n";
            } catch (const std::exception& e) { std::cout << "Erreur : " << e.what() << "\n"; }
        } else if (choix == 2) {
            if (g.offres().empty()) {
                std::cout << "Aucune offre.\n";
            } else {
                for (std::size_t i = 0; i < g.offres().size(); ++i) {
                   std::cout << "[" << i << "] " << g.offres()[i] << "\n";
                }
            }
        } else if (choix == 3) {
            int id = lireEntier("ID a modifier : ");
            auto opt = g.trouverOffre(id);
            if (!opt) { std::cout << "Introuvable.\n"; continue; }
            std::string intitule = lireTexte("Nouvel intitule : ");
            std::string desc = lireTexte("Nouvelle description : ");
            std::string cond = lireTexte("Nouvelles conditions : ");
            std::string dateLim = lireDate("Nouvelle date limite : ");
            try {
                g.modifierOffre(id, intitule, desc, cond, dateLim);
                std::cout << "Offre modifiee !\n";
            } catch (const std::exception& e) { std::cout << "Erreur : " << e.what() << "\n"; }
        } else if (choix == 4) {
            int id = lireEntier("ID a consulter : ");
            auto opt = g.trouverOffre(id);
            if (!opt) std::cout << "Introuvable.\n";
            else std::cout << *opt << "\n";
        }
    }
}

void menuConventions(GestionnaireStage& g){
    int choix = -1;
    while (choix != 0) {
        std::cout << "\n--- Conventions ---\n";
        std::cout << "1. Creer une convention\n2. Afficher les conventions\n3. Modifier une convention\n4. Verifier les informations\n0. Retour\n";
        choix = lireEntier("Votre choix : ");

        if (choix == 1) {
            int id = lireEntier("ID : ");
            int id_orga = lireEntier("ID Organisme : ");
            int id_tuteur = lireEntier("ID Tuteur : ");
            int id_ens = lireEntier("ID Enseignant : ");
            std::string id_etud = lireTexte("Matricule Etudiant : ");
            std::string sujet = lireTexte("Sujet : ");
            std::string debut = lireDate("Date debut : ");
            std::string fin = lireDate("Date fin : ");
            try {
                g.ajouterConvention(ConventionStage(id, id_etud, id_orga, id_tuteur, id_ens, sujet, debut, fin));
                std::cout << "Convention ajoutee !\n";
                std::clog << "[INFO] Ajout convention id=" << id << "\n";
            } catch (const std::exception& e) { std::cout << "Erreur : " << e.what() << "\n"; }
        } else if (choix == 2) {
            if (g.conventions().empty()) std::cout << "Aucune convention.\n";
            else for (const auto& c : g.conventions()) std::cout << "ID: " << c.identifiant() << " | Sujet: " << c.sujet() << "\n";
        } else if (choix == 3) {
            int id = lireEntier("ID a modifier : ");
            auto opt = g.trouverConvention(id);
            if (!opt) { std::cout << "Introuvable.\n"; continue; }
            std::string sujet = lireTexte("Nouveau sujet : ");
            std::string debut = lireDate("Nouvelle date debut : ");
            std::string fin = lireDate("Nouvelle date fin : ");
            try {
                g.modifierConvention(id, sujet, debut, fin);
                std::cout << "Convention modifiee !\n";
            } catch (const std::exception& e) { std::cout << "Erreur : " << e.what() << "\n"; }
        } else if (choix == 4) {
            int id = lireEntier("ID a verifier : ");
            auto opt = g.trouverConvention(id);
            if (!opt) std::cout << "Introuvable.\n";
            else if (opt->verifierInformations()) {
               std::cout << "Informations valides.\n";
               std::cout << "ID: " << opt->identifiant()
              << " | Etudiant: " << opt->idEtudiant()
              << " | Organisme: " << opt->idOrganisme()
              << " | Tuteur: " << opt->idTuteur()
              << " | Enseignant: " << opt->idEnseignantEncadrant()
              << " | Sujet: " << opt->sujet()
              << " | Debut: " << opt->dateDebut()
              << " | Fin: " << opt->dateFin() << "\n";
            } else {
                std::cout << "Informations invalides.\n";
            }

        }
    }
}

void menuStages(GestionnaireStage& g) {
    int choix = -1;
    while (choix != 0) {
        std::cout << "\n--- Stages ---\n";
        std::cout << "1. Ajouter un stage\n2. Afficher les stages\n3. Consulter l'etat\n4. Modifier l'etat\n5. Verifier une transition\n0. Retour\n";
        choix = lireEntier("Votre choix : ");

        if (choix == 1) {
            int id = lireEntier("ID : ");
            int id_conv = lireEntier("ID Convention : ");
            std::string debut = lireDate("Date debut : ");
            std::string fin = lireDate("Date fin : ");
            try {
                g.ajouterStage(Stage(id, id_conv, EtatStage::Propose, debut, fin));
                std::cout << "Stage ajoute !\n";
                std::clog << "[INFO] Ajout stage id=" << id << "\n";
            } catch (const std::exception& e) { std::cout << "Erreur : " << e.what() << "\n"; }
        } else if (choix == 2) {
            if (g.stages().empty()) {
                std::cout << "Aucun stage.\n";
            } else {
               for (std::size_t i = 0; i < g.stages().size(); ++i) {
                    const auto& s = g.stages()[i];
                    std::cout << "[" << i << "] ID: " << s.identifiant()
                      << " | Convention: " << s.idConvention()
                      << " | Etat: " << static_cast<int>(s.etat())
                      << " | Debut: " << s.dateDebut()
                      << " | Fin: " << s.dateFin() << "\n";
                }
            }
        } else if (choix == 3) {
            int id = lireEntier("ID : ");
            auto opt = g.trouverStage(id);
            if (!opt) std::cout << "Introuvable.\n";
            else std::cout << "Etat actuel : " << static_cast<int>(opt->etat()) << "\n";
        } else if (choix == 4) {
            int id = lireEntier("ID : ");
            int e = lireEntier("Nouvel etat (0=Propose,1=ConventionSignee,2=EnCours,3=Soutenu,4=Valide) : ");
            if (e < 0 || e > 4) { std::cout << "Etat invalide.\n"; continue; }
            try {
                g.changerEtatStage(id, static_cast<EtatStage>(e));
                std::cout << "Etat modifie !\n";
                std::clog << "[INFO] Changement etat stage id=" << id << "\n";
            } catch (const std::exception& ex) { std::cout << "Erreur : " << ex.what() << "\n"; }
        } else if (choix == 5) {
            int id = lireEntier("ID : ");
            int e = lireEntier("Etat cible : ");
            auto opt = g.trouverStage(id);
            if (!opt) std::cout << "Introuvable.\n";
            else std::cout << (opt->transitionValide(static_cast<EtatStage>(e)) ? "Transition valide.\n" : "Transition interdite.\n");
        }
    }
}

void menuJurys(GestionnaireStage& g) {
    int choix = -1;
    while (choix != 0) {
        std::cout << "\n--- Jurys ---\n";
        std::cout << "1. Composer un jury\n2. Afficher les jurys\n3. Verifier les contraintes\n4. Verifier les conditions de designation du president\n0. Retour\n";
        choix = lireEntier("Votre choix : ");

        if (choix == 1) {
            std::string pres = lireNom("President : ");
            double grade = lireDouble("Grade du president : ");
            std::string rapp = lireNom("Rapporteur : ");
            std::string enc = lireNom("Encadrant : ");
            double gmin = lireDouble("Grade minimum : ");
            try {
                g.ajouterJury(Jury(pres, grade, rapp, enc, gmin));
                std::cout << "Jury ajoute !\n";
                std::clog << "[INFO] Ajout jury \n";
            } catch (const std::exception& e) { std::cout << "Erreur : " << e.what() << "\n"; }
        } else if (choix == 2) {
            if (g.jurys().empty()) {
               std::cout << "Aucun jury.\n";
            } else {
                for (std::size_t i = 0; i < g.jurys().size(); ++i) {
                  std::cout << "[" << i << "] " << g.jurys()[i] << "\n";
                }
            }
        } else if (choix == 3) {
            int idx = lireEntier("Index du jury : ");
            if (idx < 0 || static_cast<std::size_t>(idx) >= g.jurys().size()) { std::cout << "Introuvable.\n"; continue; }
            std::cout << (g.jurys()[static_cast<std::size_t>(idx)].verifierContraintes() ? "Contraintes OK.\n" : "Contraintes KO.\n");
        } else if (choix == 4) {
            int idx = lireEntier("Index du jury : ");
            if (idx < 0 || static_cast<std::size_t>(idx) >= g.jurys().size()) { std::cout << "Introuvable.\n"; continue; }
            std::cout << (g.jurys()[static_cast<std::size_t>(idx)].verifierConditionsDesignationPresident() ? "President OK.\n" : "President KO.\n");
        }
    }
}

void menuSoutenances(GestionnaireStage& g) {
    int choix = -1;
    while (choix != 0) {
        std::cout << "\n--- Soutenances ---\n";
        std::cout << "1. Programmer une soutenance\n2. Afficher les soutenances\n3. Enregistrer une note\n4. Consulter une soutenance\n0. Retour\n";
        choix = lireEntier("Votre choix : ");

        if (choix == 1) {
            std::string sujet = lireTexte("Sujet : ");
            std::string date = lireDate("Date : ");
            std::string heure = lireHeure("Heure (HH:MM): ");
            std::string salle = lireTexte("Salle : ");
            int idx = lireEntier("Index du jury : ");
            if (idx < 0 || static_cast<std::size_t>(idx) >= g.jurys().size()) { std::cout << "Jury introuvable.\n"; continue; }
            try {
                g.ajouterSoutenance(Soutenance(sujet, date, heure, salle, g.jurys()[static_cast<std::size_t>(idx)]));
                std::cout << "Soutenance ajoutee !\n";
                std::clog << "[INFO] Ajout soutenance \n";
            } catch (const std::exception& e) { std::cout << "Erreur : " << e.what() << "\n"; }
        } else if (choix == 2) {
            if (g.soutenances().empty()) {
                std::cout << "Aucune soutenance.\n";
            } else {
                for (std::size_t i = 0; i < g.soutenances().size(); ++i) {
                    const auto& s = g.soutenances()[i];
                    std::cout << "[" << i << "] Sujet: " << s.sujet()
                      << " | Date: " << s.date()
                      << " | Heure: " << s.heure()
                      << " | Salle: " << s.salle()
                      << " | Note: " << s.note() << "\n";
                }
            }
        } else if (choix == 3) {
            int idx = lireEntier("Index de la soutenance : ");
            if (idx < 0 || static_cast<std::size_t>(idx) >= g.soutenances().size()) {
                std::cout << "Introuvable.\n";
                continue;
            }
            double note = lireDouble("Note (0-20) : ");
            try {
                g.soutenance(static_cast<std::size_t>(idx)).enregistrerNote(note);
                std::cout << "Note enregistree.\n";
            } catch (const std::exception& e) {
                std::cout << "Erreur : " << e.what() << "\n";
            }
        } else if (choix == 4) {
            int idx = lireEntier("Index : ");
            if (idx < 0 || static_cast<std::size_t>(idx) >= g.soutenances().size()) { std::cout << "Introuvable.\n"; continue; }
            const auto& s = g.soutenances()[static_cast<std::size_t>(idx)];
            std::cout << "Sujet: " << s.sujet() << "\nDate: " << s.date() << "\nHeure: " << s.heure()
                      << "\nSalle: " << s.salle() << "\nNote: " << s.note() << "\n";
        }
    }
}

void menuPlanning(GestionnaireStage& g) {
    int choix = -1;
    while (choix != 0) {
        std::cout << "\n--- Planning ---\n";
        std::cout << "1. Planifier une soutenance\n2. Verifier les conflits\n0. Retour\n";
        choix = lireEntier("Votre choix : ");
        ServicePlanning planning;

        if (choix == 1) {
            int idx = lireEntier("Index de la soutenance : ");
            if (idx < 0 || static_cast<std::size_t>(idx) >= g.soutenances().size()) { std::cout << "Introuvable.\n"; continue; }
            int duree = lireEntier("Duree (minutes):");
            try {
                planning.programmer(g.soutenances()[static_cast<std::size_t>(idx)], duree);
                std::cout << "Soutenance planifiee.\n";
                std::clog << "[INFO] Planning soutenance index=" << idx << "\n";
            } catch (const std::exception& e) {
                std::cout << "Erreur planning : " << e.what() << "\n";
            }
        } else if (choix == 2) {
            int idx = lireEntier("Index de la soutenance : ");
            if (idx < 0 || static_cast<std::size_t>(idx) >= g.soutenances().size()) { std::cout << "Introuvable.\n"; continue; }
            bool conflit = planning.verifierConflit(g.soutenances()[static_cast<std::size_t>(idx)], g.soutenances());
            std::cout << (conflit ? "Conflit detecte.\n" : "Aucun conflit.\n");
        }
    }
}

// ==========================================
// PROGRAMME PRINCIPAL
// ==========================================

int main(int argc, char* argv[]) {
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--version") { std::cout << "uin-stages 1.0\n"; return 0; }
        if (arg == "--aide" || arg == "--help") { std::cout << "Usage : uin-stages [--aide] [--version]\n"; return 0; }
        std::cout << "Option inconnue : " << arg << "\n";
        return 2;
    }

    GestionnaireStage gestionnaire;
    std::string fichier_donnees = "sauvegarde_stages.json";
    int choix = -1;
    std::ofstream logFile("journal.log", std::ios::app);
    if (logFile.is_open()) {
        std::clog.rdbuf(logFile.rdbuf());
    }

    try {
        chargerDonnees(gestionnaire, fichier_donnees);
        std::cout << "Donnees chargees avec succes.\n";
    } catch (const std::exception& e) {
        std::cout << "Aucune donnee existante("<< e.what() <<"), demarrage a vide.\n";
        std::clog << "[ERREUR] " << e.what() << "\n";
    }

    while (choix != 0) {
        std::cout << "\n=== UIN-Campus : Gestion des Stages ===\n";
        std::cout << "1. Organismes\n";
        std::cout << "2. Offres de stage\n";
        std::cout << "3. Conventions\n";
        std::cout << "4. Stages\n";
        std::cout << "5. Jurys\n";
        std::cout << "6. Soutenances\n";
        std::cout << "7. Planning\n";
        std::cout << "8. Rapport de synthese\n";
        std::cout << "9. Exporter les conventions en CSV\n";
        std::cout << "10. Exporter le rapport de synthese\n";
        std::cout << "0. Quitter et sauvegarder\n";

        choix = lireEntier("Votre choix : ");

        switch (choix) {
            case 1: menuOrganismes(gestionnaire); break;
            case 2: menuOffres(gestionnaire); break;
            case 3: menuConventions(gestionnaire); break;
            case 4: menuStages(gestionnaire); break;
            case 5: menuJurys(gestionnaire); break;
            case 6: menuSoutenances(gestionnaire); break;
            case 7: menuPlanning(gestionnaire); break;
            case 8: {
                std::cout << "\n--- Rapport de synthese ---\n";
                std::cout << "Organismes : " << gestionnaire.organismes().size() << "\n";
                std::cout << "Offres : " << gestionnaire.offres().size() << "\n";
                std::cout << "Conventions : " << gestionnaire.conventions().size() << "\n";
                std::cout << "Stages : " << gestionnaire.stages().size() << "\n";
                std::cout << "Jurys : " << gestionnaire.jurys().size() << "\n";
                std::cout << "Soutenances : " << gestionnaire.soutenances().size() << "\n";
                break;
            }
            case 9: {
                try {
                    exporterConventionsCSV(gestionnaire, "conventions.csv");
                    std::cout << "Export CSV reussi : conventions.csv\n";
                    std::clog << "[INFO] Export CSV\n";
                } catch (const std::exception& e) { std::cout << "Erreur : " << e.what() << "\n"; }
                break;
            }
            case 10: {
                std::ofstream f("rapport.txt");
                if (!f.is_open()) {
                    std::cout << "Impossible d'ouvrir rapport.txt.\n";
                    break;
                }
                f << "Rapport de synthese UIN-Campus - Stages\n";
                f << "Organismes : " << gestionnaire.organismes().size() << "\n";
                f << "Offres : " << gestionnaire.offres().size() << "\n";
                f << "Conventions : " << gestionnaire.conventions().size() << "\n";
                f << "Stages : " << gestionnaire.stages().size() << "\n";
                f << "Jurys : " << gestionnaire.jurys().size() << "\n";
                f << "Soutenances : " << gestionnaire.soutenances().size() << "\n";
                std::cout << "Rapport exporte : rapport.txt\n";
                std::clog << "[INFO] Export rapport\n";
                break;
            }
            case 0: {
                std::cout << "Sauvegarde des donnees en cours...\n";
                try {
                    sauvegarderDonnees(gestionnaire, fichier_donnees);
                    std::cout << "Au revoir !\n";
                } catch (const std::exception& e) {
                    std::cout << "Erreur sauvegarde : " << e.what() << "\n";
                    std::clog << "[ERREUR]" << e.what() << "\n";
                    return 1;
                }
                break;
            }
            default: std::cout << "Choix invalide.\n"; break;
        }
    }
    return 0;
}
