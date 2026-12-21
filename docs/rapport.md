# Rapport final — UIN-Campus : Module Stages et Soutenances

## 1. Introduction

### 1.1 Contexte
Le socle UIN-Campus fourni pour le cours de Programmation Orientée Objet en C++ moderne
est un système de gestion académique (étudiants, enseignants, UE, notes, délibérations).
Le projet intégrateur consiste à étendre ce socle par un module de domaine complet,
développé en équipe, en appliquant les bonnes pratiques du C++ moderne et du génie logiciel.

Notre équipe a pris en charge le sujet **« Stages et soutenances »** : gestion des organismes
d’accueil, des offres de stage, des conventions, du suivi des stages, des jurys et de la
planification des soutenances.

### 1.2 Objectifs et périmètre réalisé
Nous avons visé le **niveau de base** du cahier des charges, complété par plusieurs
éléments d’approfondissement :

- Gestion des organismes d’accueil, offres, conventions, stages, jurys et soutenances (STG-01 à STG-05).
- Persistance JSON versionnée avec sauvegarde atomique (EF-C01, EF-C02, EF-C04).
- Export CSV compatible tableur français (EF-C06).
- Menu interactif avec saisie robuste (EF-C05).
- Rapport de synthèse à l’écran (EF-C09).
- Options de ligne de commande `--aide`, `--help`, `--version` (EF-C10).
- Tests GoogleTest et programmes de vérification autonomes.
- Planification des soutenances via `ServicePlanning`.

## 2. Analyse

### 2.1 Acteurs
- **Étudiant** : effectue un stage, représenté par son matricule.
- **Organisme d’accueil** : entreprise ou institution qui propose des offres et accueille le stagiaire.
- **Enseignant encadrant** : suit l’étudiant côté académique.
- **Tuteur en entreprise** : suit l’étudiant côté organisme.
- **Jury** : évalue la soutenance (président, rapporteur, encadrant).
- **Administration / secrétariat** : utilise l’application console.

### 2.2 Cas d’utilisation principaux
1. Ajouter un organisme d’accueil.
2. Ajouter une offre de stage.
3. Créer une convention de stage.
4. Ajouter un stage et suivre son état.
5. Composer un jury et vérifier ses contraintes.
6. Planifier une soutenance sans conflit de salle ni de membre de jury.
7. Exporter les conventions en CSV.
8. Afficher un rapport de synthèse.
9. Sauvegarder et recharger les données.

### 2.3 Règles métier et invariants
- Le nom d’un organisme ne peut pas être vide.
- Une offre de stage doit avoir un titre et une description non vides.
- Une convention doit avoir un sujet non vide et des dates cohérentes (`date_debut <= date_fin`).
- Un stage doit avoir des dates cohérentes et un état valide parmi `Propose`, `ConventionSignee`, `EnCours`, `Soutenu`, `Valide`.
- Un jury doit respecter : président avec un grade suffisant, l’encadrant ne peut pas être président, pas de doublon de membre.
- Une soutenance enregistre une note entre 0 et 20.
- Le planning vérifie l’absence de conflits de salle et de membre de jury.

## 3. Conception

### 3.1 Architecture
Architecture en couches imposée par la section 6.3 du cahier des charges :

- **Domaine** : `OrganismeAccueil`, `OffreStage`, `ConventionStage`, `Stage`, `Jury`, `Soutenance`.
- **Services** : `GestionnaireStage` (coordination CRUD), `ServicePlanning` (planification des soutenances), `Persistance` (fonctions libres de sérialisation).
- **Application** : `app/main.cpp` (interface console, menu interactif).
- **Socle** : `Etudiant`, `Enseignant`, `UE`, `Note`, etc. utilisés par composition ou référence (matricule, identifiants).

### 3.2 Règle d’or
Le socle UIN-Campus n’a pas été modifié. Tout le code du module est isolé dans
`modules/stages/` et dans le namespace `uin::stages`.

### 3.3 Diagramme de classes (résumé)
- `OrganismeAccueil` : identifiant, nom, adresse, téléphone, email ; `operator==`.
- `OffreStage` : titre, description, `OrganismeAccueil` (composition) ; `operator==`, `operator<<`.
- `ConventionStage` : identifiant, id_etudiant, id_organisme, id_tuteur, id_enseignant_encadrant, sujet, dates.
- `Stage` : identifiant, id_convention, état (`EtatStage`), dates.
- `Jury` : président, grade_président, rapporteur, encadrant, grade_minimum ; `operator==`, `operator<<`.
- `Soutenance` : sujet, date, heure, salle, `Jury`, note.
- `GestionnaireStage` : vecteurs d’organismes, conventions, stages, offres, jurys, soutenances ; méthodes d’ajout et de recherche (`std::optional`).
- `ServicePlanning` : planification et vérification des conflits.

### 3.4 Choix de conception
- **Composition** : `Stage` et `ConventionStage` référencent les entités par identifiants ; `OffreStage` contient un `OrganismeAccueil` par valeur ; `Soutenance` contient un `Jury` par valeur.
- **Immutabilité** : la plupart des attributs sont privés, exposés par des getters `const`.
- **Objets valeur** : `Jury`, `OffreStage`, `OrganismeAccueil` implémentent `operator==`.
- **Dates** : chaînes au format `YYYY-MM-DD`, validées par une regex et par la vérification du calendrier (années bissextiles).
- **Erreurs** : exceptions standard (`std::invalid_argument`, `std::runtime_error`) avec messages clairs ; `std::optional` pour les recherches pouvant échouer.
- **Persistance** : fonctions libres dans `uin::stages` (pas de classe), séparation des responsabilités.
- **Surcharge de flux** : `operator<<` pour `Jury` et `OffreStage`.

## 4. Réalisation

### 4.1 Classes du domaine
Chaque classe est séparée en `.hpp` (interface + Doxygen `@brief`) et `.cpp` (implémentation).
Les constructeurs valident les invariants et lèvent `std::invalid_argument` en cas de violation.
Les getters sont `const` et `noexcept` lorsque c’est possible.

### 4.2 Persistance JSON
- `to_json` / `from_json` pour toutes les classes du domaine.
- `sauvegarderDonnees` écrit dans `chemin + ".tmp"`, vérifie le flux, puis renomme atomiquement via `std::filesystem::rename`.
- `chargerDonnees` vérifie la version (`version: 2`), les sections obligatoires, charge d’abord dans des vecteurs temporaires, puis ajoute au `GestionnaireStage` (chargement transactionnel).
- Compatibilité avec la version 1 (sections `offres`, `jurys`, `soutenances` optionnelles).
- Export CSV des conventions avec BOM UTF-8 (`\xEF\xBB\xBF`) et séparateur `;`.

### 4.3 Menu interactif
`app/main.cpp` propose un menu complet (options 1 à 8, 0 pour quitter).
La saisie utilise des fonctions dédiées :
- `lireEntier` (refuse les lettres et les chaînes mixtes comme `1gh`),
- `lireTexte`, `lireNom`, `lireAdresse`, `lireTelephone`, `lireEmail`,
- `lireDate` (format `AAAA-MM-JJ` + vérification du calendrier).
Les erreurs métier sont capturées par `try/catch` pour éviter tout crash.

### 4.4 Options de ligne de commande
- `--version` affiche `uin-stages 1.0` et retourne 0.
- `--aide` / `--help` affiche l’usage et retourne 0.
- Option inconnue : message d’erreur et code retour 2.

## 5. Qualité et bilan

### 5.1 Tests
#### Tests GoogleTest
Suite `uin-stages-tests` :
- `TestStage` : création valide, dates inversées refusées.
- `TestConventionStage` : création valide, sujet vide refusé.
- `TestPersistance` : sauvegarde et rechargement d’un organisme et vérification des données.

#### Programmes de vérification autonomes
- `test_offre_stage` : création, comparaison, affichage, invariants.
- `test_jury` : création valide, grade insuffisant, encadrant comme président, doublon, affichage.
- `test_soutenance` : création, enregistrement d’une note valide, note invalide refusée.
- `test_service_planning` : vérification des conflits de salle et de membre de jury.

Chaque programme affiche un message de fin (`Tous les tests ... sont reussis.`) et retourne 0 en cas de succès.

#### Tests manuels du menu
- Saisies invalides (lettres dans les ID, dates impossibles comme `2024-02-30`, mois 13).
- Champs vides, options inconnues.
- Sauvegarde/rechargement.
- Export CSV (vérification du BOM et des séparateurs).

#### Résultats
Tous les tests passent. La compilation avec `g++-14 -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Wconversion` ne produit aucun avertissement.

### 5.2 Organisation du travail
#### Rôles
- **Inoussa Halidou** — Responsable de livraison + Data Manager : Git, branches, Pull Requests, `JOURNAL.md`, `OrganismeAccueil`, `ConventionStage`, `Stage`, `GestionnaireStage`, `Persistance`, menu, export CSV, options CLI, tests GoogleTest.
- **Ilyacine** — Responsable de conception + logique métier : `docs/conception.md`, `OffreStage`, `Jury`, `Soutenance`, `ServicePlanning`, tests autonomes.

#### Méthode
- Branches individuelles (`dev-inoussa`, `feature-ilyacine`) et Pull Requests vers `main` protégée.
- Revue croisée des PR et résolution des conflits (`CMakeLists.txt`, `main.cpp`).
- Développement itératif : une version minimale fonctionnelle, puis enrichissement.
- Journal de bord hebdomadaire (`JOURNAL.md`).

#### Gestion des conflits
Lors de l’intégration de `feature-ilyacine`, des conflits sont apparus sur `CMakeLists.txt` et `main.cpp`. Ils ont été résolus en conservant les deux ensembles de fonctionnalités (données/persistance/menu + offre/jury/soutenance/planning), puis validés par compilation et tests avant fusion.

### 5.3 Difficultés et solutions
- **Compilation C++23 (`<print>`)** : nécessite `g++-14`. CMake a été configuré avec `CXX=g++-14 CC=gcc-14`.
- **Dépendances externes** : `nlohmann/json` et GoogleTest récupérés via `FetchContent`.
- **Désérialisation JSON** : `get<T>()` exige un constructeur par défaut. Ajout de `= default` sur `Jury`, `Soutenance`, `OffreStage`.
- **Clé `grade_minimum`** : erreur de frappe (`grade minimum` avec espace) dans `to_json(Jury)`, corrigée en `grade_minimum`.
- **Faux positifs clangd** : résolus en régénérant `compile_commands.json` et en redémarrant clangd.
- **Conflits Git** : résolus localement, puis compilation et tests avant fusion.
- **Saisie robuste** : `std::cin` peut sauter des lignes après une erreur ; remplacé par `std::getline` + `std::stoi` + validation par regex.

### 5.4 Limites et perspectives
Limites connues :
- Journalisation applicative (`std::clog` / fichier de log) non implémentée (EF-C08).
- Second rapport exportable (EF-C09 approfondissement) non fait.
- Tests GoogleTest non étendus à toutes les classes.
- Dates en chaînes plutôt qu’en `<chrono>` (ET-20 approfondissement).

Perspectives :
- Journalisation et second rapport.
- Couverture de code et CI.
- Tests GoogleTest supplémentaires.
- Passage à `<chrono>` pour les dates.

## 6. Annexes
- Dépôt GitHub : https://github.com/inoussahalidou7-del/Stages-Soutenances
- `README.md` (modèle Annexe A)
- `docs/conception.md`
- `JOURNAL.md`
- Extraits de sorties de tests et de l’export CSV
