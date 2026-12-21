#include <iostream>
#include <string>
#include <regex>
#include <cctype>
#include <stdexcept>
#include "uincampus/stages/gestionnaire_stage.hpp"
#include "uincampus/stages/persistance.hpp"

// ==========================================
// FONCTIONS DE SAISIE ROBUSTE
// ==========================================

// 1. Lit un entier (rejette les lettres)
int lireEntier(const std::string& message) {
    int valeur;
    while (true) {
        std::cout << message;
        std::string saisie;
        std::getline(std::cin, saisie);
        try {
            std::size_t pos;
            valeur = std::stoi(saisie, &pos);
            if (pos != saisie.length()) {
                throw std::invalid_argument("Caracteres invalides.");
            }
            return valeur;
        } catch (...) {
            std::cout << "Erreur : veuillez entrer un nombre valide .\n";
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
            if (std::isalpha(static_cast<unsigned char>(c))) {
                contientLettre = true;
                break;
            }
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
            if (std::isalpha(static_cast<unsigned char>(c))) {
                aLettre = true;
                break;
            }
        }

        if (std::regex_match(saisie, formatAdresse) && aLettre) return saisie;
        std::cout << "Erreur : adresse invalide (ex: Bobiel).\n";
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
        std::cout << "Erreur : le telephone ne doit contenir que des chiffres, espaces ou tirets.\n";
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
        std::cout << "Erreur : format d'email invalide (ex: contact@orange.ne).\n";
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
                int joursDansMois[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

                if ((annee % 4 == 0 && annee % 100 != 0) || (annee % 400 == 0)) {
                    joursDansMois[2] = 29;
                }

                if (jour < 1 || jour > joursDansMois[mois]) {
                    estValide = false;
                }
            }

            if (estValide) return saisie;
        }

        std::cout << "Erreur : date invalide ou inexistante. Utilisez AAAA-MM-JJ.\n";
    }
}

// ==========================================
// PROGRAMME PRINCIPAL
// ==========================================

int main(int argc, char* argv[]) {
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg == "--version") {
            std::cout << "uin-stages 1.0\n";
            return 0;
        }

        if (arg == "--aide" || arg == "--help") {
            std::cout << "Usage : uin-stages [--aide] [--version]\n";
            return 0;
        }

        std::cout << "Option inconnue : " << arg << "\n";
        return 2;
    }

    uin::stages::GestionnaireStage gestionnaire;
    std::string fichier_donnees = "sauvegarde_stages.json";
    int choix = -1;

    try {
        uin::stages::chargerDonnees(gestionnaire, fichier_donnees);
        std::cout << "Donnees chargees avec succes.\n";
    } catch (...) {
        std::cout << "Aucune donnee existante, demarrage a vide.\n";
    }

    while (choix != 0) {
        std::cout << "\n=== UIN-Campus : Gestion des Stages ===\n";
        std::cout << "1. Ajouter un organisme d'accueil\n";
        std::cout << "2. Ajouter une convention de stage\n";
        std::cout << "3. Afficher les organismes\n";
        std::cout << "4. Afficher les conventions\n";
        std::cout << "5. Ajouter un stage\n";
        std::cout << "6. Afficher les stages\n";
        std::cout << "7. Exporter les conventions en CSV\n";
        std::cout << "8. Rapport de synthese\n";
        std::cout << "0. Quitter et sauvegarder\n";

        choix = lireEntier("Votre choix : ");

        switch (choix) {
            case 1: {
                int id = lireEntier("ID : ");
                std::string nom = lireNom("Nom : ");
                std::string adresse = lireAdresse("Adresse : ");
                std::string tel = lireTelephone("Telephone : ");
                std::string email = lireEmail("Email : ");

                try {
                    gestionnaire.ajouterOrganisme(
                        uin::stages::OrganismeAccueil(id, nom, adresse, tel, email)
                    );
                    std::cout << "Organisme ajoute !\n";
                } catch (const std::exception& e) {
                    std::cout << "Erreur metier : " << e.what() << "\n";
                }
                break;
            }

            case 2: {
                int id = lireEntier("ID Convention : ");
                int id_orga = lireEntier("ID Organisme : ");
                int id_tuteur = lireEntier("ID Tuteur : ");
                int id_ens = lireEntier("ID Enseignant : ");

                std::string id_etud = lireTexte("Matricule Etudiant : ");
                std::string sujet = lireTexte("Sujet : ");
                std::string debut = lireDate("Date debut (AAAA-MM-JJ) : ");
                std::string fin = lireDate("Date fin (AAAA-MM-JJ) : ");

                try {
                    gestionnaire.ajouterConvention(
                        uin::stages::ConventionStage(
                            id, id_etud, id_orga, id_tuteur, id_ens,
                            sujet, debut, fin
                        )
                    );
                    std::cout << "Convention ajoutee !\n";
                } catch (const std::exception& e) {
                    std::cout << "Erreur metier : " << e.what() << "\n";
                }
                break;
            }

            case 3: {
                std::cout << "\n--- Liste des Organismes ---\n";
                if (gestionnaire.organismes().empty()) {
                    std::cout << "Aucun organisme enregistre.\n";
                } else {
                    for (const auto& o : gestionnaire.organismes()) {
                        std::cout << "ID: " << o.identifiant()
                                  << " | Nom: " << o.nom()
                                  << " | Adresse: " << o.adresse() << "\n";
                    }
                }
                break;
            }

            case 4: {
                std::cout << "\n--- Liste des Conventions ---\n";
                if (gestionnaire.conventions().empty()) {
                    std::cout << "Aucune convention enregistree.\n";
                } else {
                    for (const auto& c : gestionnaire.conventions()) {
                        std::cout << "ID: " << c.identifiant()
                                  << " | Sujet: " << c.sujet()
                                  << " | Etudiant: " << c.idEtudiant() << "\n";
                    }
                }
                break;
            }

            case 5: {
                int id = lireEntier("ID Stage : ");
                int id_conv = lireEntier("ID Convention : ");
                std::string debut = lireDate("Date debut (AAAA-MM-JJ) : ");
                std::string fin = lireDate("Date fin (AAAA-MM-JJ) : ");

                try {
                    gestionnaire.ajouterStage(
                        uin::stages::Stage(
                            id, id_conv,
                            uin::stages::EtatStage::Propose,
                            debut, fin
                        )
                    );
                    std::cout << "Stage ajoute !\n";
                } catch (const std::exception& e) {
                    std::cout << "Erreur metier : " << e.what() << "\n";
                }
                break;
            }
            case 6: {
                std::cout << "\n--- Liste des Stages ---\n";
                if (gestionnaire.stages().empty()) {
                    std::cout << "Aucun stage enregistre.\n";
                } else {
                    for (const auto& s : gestionnaire.stages()) {
                        std::cout << "ID: " << s.identifiant()
                                  << " | Convention: " << s.idConvention()
                                  << " | Debut: " << s.dateDebut()
                                  << " | Fin: " << s.dateFin()
                                  << " | Etat: " << static_cast<int>(s.etat())
                                  << "\n";
                    }
                }
                break;
            }

            case 7: {
                try {
                    uin::stages::exporterConventionsCSV(gestionnaire, "conventions.csv");
                    std::cout << "Export CSV reussi : conventions.csv\n";
                } catch (const std::exception& e) {
                    std::cout << "Erreur : " << e.what() << "\n";
                }
                break;
            }

            case 8: {
                std::cout << "\n--- Rapport de synthese ---\n";
                std::cout << "Organismes : " << gestionnaire.organismes().size() << "\n";
                std::cout << "Conventions : " << gestionnaire.conventions().size() << "\n";
                std::cout << "Stages : " << gestionnaire.stages().size() << "\n";
                break;
            }

            case 0: {
                std::cout << "Sauvegarde des donnees en cours...\n";
                try {
                    uin::stages::sauvegarderDonnees(gestionnaire, fichier_donnees);
                    std::cout << "Au revoir !\n";
                } catch (const std::exception& e) {
                    std::cout << "Erreur sauvegarde : " << e.what() << "\n";
                    return 1;
                }
                break;
            }

            default:
                std::cout << "Choix invalide. Veuillez reessayer.\n";
                break;
        }
    }

    return 0;
}
