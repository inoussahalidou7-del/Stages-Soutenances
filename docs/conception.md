# Conception du module Stages et Soutenances

## 1. Présentation du projet

Le projet consiste à développer un module de gestion des stages et des soutenances destiné à compléter le système UIN-Campus.

Ce module doit permettre de gérer les organismes d'accueil, les offres de stage, les conventions, le suivi des stages, la composition des jurys et la planification des soutenances.

Le développement sera réalisé en C++ moderne, en respectant les principes de la programmation orientée objet.

## 2. Objectifs du module

Le module Stages et Soutenances poursuit les objectifs suivants :

- Gérer les organismes d'accueil et leurs offres de stage.
- Créer et suivre les conventions de stage.
- Contrôler les différentes étapes d'évolution d'un stage.
- Constituer les jurys de soutenance en respectant les règles définies.
- Planifier les soutenances sans conflit de salle ou de disponibilité des membres du jury.
- Enregistrer et recharger les données du module.

## 3. Périmètre fonctionnel

Le module comprend cinq fonctionnalités principales :

- STG-01 : Gestion des organismes d'accueil et des offres de stage.
- STG-02 : Création et gestion des conventions de stage.
- STG-03 : Suivi de l'état d'avancement des stages.
- STG-04 : Composition des jurys de soutenance.
- STG-05 : Planification des soutenances.

Les fonctionnalités avancées seront envisagées après la réalisation des fonctionnalités principales.

## 4. Identification des classes

Le module Stages et Soutenances sera organisé autour des classes suivantes :

- **OrganismeAccueil** : représente une entreprise ou une structure qui accueille les stagiaires.
- **OffreStage** : représente une proposition de stage publiée par un organisme d'accueil.
- **ConventionStage** : représente l'accord de stage reliant l'étudiant, l'organisme d'accueil et les encadrants.
- **Stage** : assure le suivi et l'évolution du stage.
- **Jury** : représente les membres chargés d'évaluer la soutenance.
- **Soutenance** : représente une séance de soutenance avec sa date, son heure, sa salle et son jury.
- **GestionnaireStage** : coordonne les opérations de gestion des stages.
- **ServicePlanning** : organise les soutenances et vérifie les conflits de planning.

## 5. Attributs et méthodes des classes

Chaque classe possède des attributs qui décrivent ses informations et des méthodes qui définissent ses actions.

### 5.1 OrganismeAccueil

Attributs proposés :
- Identifiant
- Nom
- Adresse
- Téléphone
- Email

Méthodes proposées :
- Ajouter un organisme
- Modifier les informations
- Consulter les informations

### 5.2 OffreStage

Attributs proposés :
- Identifiant
- Intitulé
- Description
- Conditions
- Date limite
- Identifiant de l'organisme

Méthodes proposées :
- Créer une offre
- Modifier une offre
- Consulter les offres

### 5.3 ConventionStage

Attributs proposés :
- Identifiant
- Identifiant de l'étudiant
- Identifiant de l'organisme
- Identifiant du tuteur
- Identifiant de l'enseignant encadrant
- Sujet du stage
- Date de début
- Date de fin

Méthodes proposées :
- Créer une convention
- Modifier une convention
- Vérifier les informations

### 5.4 Stage

Attributs proposés :
- Identifiant
- Identifiant de la convention
- État du stage
- Date de début
- Date de fin

Méthodes proposées :
- Consulter l'état du stage
- Modifier l'état du stage
- Vérifier une transition d'état

### 5.5 Jury

Attributs proposés :
- Identifiant
- Président
- Rapporteur
- Encadrant

Méthodes proposées :
- Ajouter un membre
- Vérifier la composition du jury
- Vérifier les conditions de désignation du président

### 5.6 Soutenance

Attributs proposés :
- Identifiant
- Date
- Heure
- Durée
- Salle
- Jury

Méthodes proposées :
- Planifier une soutenance
- Modifier une programmation
- Vérifier les conflits

### 5.7 Services Techniques
#### Persistance

La persistance n'est pas une classe : elle est assurée par des fonctions libres déclarées dans
include/uincampus/stages/persistance.hpp et implémentées dans src/persistance.cpp, dans le namespace uin::stages. Ce choix évite d'introduire un état inutile (aucun attribut) et correspond à la couche « Services du module ».
| Fonction | Rôle | Exigence |
|---|---|---|
| to_json / from_json | Sérialisation / désérialisation de OrganismeAccueil, ConventionStage, Stage | EF-C02 |
| sauvegarderDonnees(const GestionnaireStage&, const std::string&) | Écrit un JSON versionné (version: 1) via un fichier .tmp puis renommage atomique | EF-C02, EF-C04 |
| chargerDonnees(GestionnaireStage&, const std::string&) | Vérifie la version, charge les sections, lève une exception claire en cas d'erreur | EF-C01, EF-C03 |
|exporterConventionsCSV(const GestionnaireStage&, const std::string&)| Export CSV avec BOM UTF-8 et séparateur ';' | EF-C06 |

- **Garantie de sûreté** : un échec de sauvegarde ne détruit jamais le fichier existant
(écriture dans 'chemin + ".tmp"', puis std::filesystem::rename).

## 6. Relations entre les classes

Les principales relations envisagées sont les suivantes :

- Un organisme d'accueil peut proposer plusieurs offres de stage.
- Une convention de stage concerne un étudiant et un organisme d'accueil.
- Une convention précise également le tuteur, l'enseignant encadrant et les dates du stage.
- Un stage est associé à une convention.
- Un jury est composé de plusieurs membres ayant des rôles différents.
- Une soutenance est associée à un jury.
- Le service de planification vérifie les disponibilités des salles et des membres du jury.

Les étudiants et les enseignants seront liés aux classes existantes du système UIN-Campus, de préférence à travers leurs identifiants.

## 7. Règles de gestion et contraintes

Le module doit respecter les règles suivantes :

- Un stage doit suivre les étapes autorisées de son cycle de vie.
- Un stage ne peut pas passer directement à un état non autorisé.
- Le président du jury doit respecter le niveau minimum de grade exigé.
- L'enseignant encadrant ne peut pas être président du jury de son propre étudiant.
- Deux soutenances ne peuvent pas être programmées dans la même salle au même moment.
- Un membre du jury ne peut pas participer à deux soutenances qui se déroulent simultanément.
- Les dates de début et de fin d'un stage doivent être cohérentes.

## 8. Architecture et organisation du module

Le module Stages et Soutenances doit compléter le système UIN-Campus sans modifier les fonctionnalités existantes du noyau.

L'organisation proposée comprend :

- **include/** : contient les fichiers d'en-tête des classes.
- **src/** : contient les implémentations des classes.
- **app/** : contient le programme principal et le menu de gestion.
- **tests/** : contient les programmes de vérification.
- **docs/** : contient la documentation du projet.

Le module utilise les données existantes du noyau, notamment les étudiants et les enseignants, en respectant les dépendances entre les composants.

## 9. Exigences de qualité et de validation

Pour garantir la qualité du module, les mesures suivantes seront appliquées :

- Respecter les principes de la programmation orientée objet.
- Produire un code lisible, organisé et réutilisable.
- Vérifier la compilation du projet avec CMake.
- Tester les fonctionnalités principales.
- Rejeter les données invalides avec des messages explicites.
- Vérifier les règles de gestion avant toute opération.
- Tester l'enregistrement et le rechargement des données.
- Éviter les modifications inutiles du noyau UIN-Campus.

Les choix de conception et les relations entre les classes seront validés avec les membres du groupe avant leur implémentation définitive.
## 10. Diagramme UML préliminaire

Le diagramme suivant présente les principales classes envisagées pour le module Stages et Soutenances ainsi que leurs relations.

```mermaid
classDiagram
    direction TB

    class OrganismeAccueil {
        -int identifiant_
        -string nom_
        -string adresse_
        -string telephone_
        -string email_
        +OrganismeAccueil() = default
        +OrganismeAccueil(int id, string nom, string adresse, string telephone, string email)
        +identifiant() int
        +nom() string
        +adresse() string
        +telephone() string
        +email() string
        +operator==(const OrganismeAccueil&) bool
    }

    class OffreStage {
        -string titre_
        -string description_
        -OrganismeAccueil organisme_
        +OffreStage() = default
        +OffreStage(string titre, string description, OrganismeAccueil organisme)
        +titre() string
        +description() string
        +organisme() OrganismeAccueil
        +operator==(const OffreStage&) bool
        +operator<<(ostream&, const OffreStage&) ostream&
    }

    class ConventionStage {
        -int identifiant_
        -string id_etudiant_
        -int id_organisme_
        -int id_tuteur_
        -int id_enseignant_encadrant_
        -string sujet_
        -string date_debut_
        -string date_fin_
        +ConventionStage() = default
        +ConventionStage(int id, string id_etudiant, int id_organisme, int id_tuteur, int id_enseignant_encadrant, string sujet, string date_debut, string date_fin)
        +identifiant() int
        +idEtudiant() string
        +idOrganisme() int
        +idTuteur() int
        +idEnseignantEncadrant() int
        +sujet() string
        +dateDebut() string
        +dateFin() string
    }

    class Stage {
        -int identifiant_
        -int id_convention_
        -EtatStage etat_
        -string date_debut_
        -string date_fin_
        +Stage() = default
        +Stage(int id, int id_convention, EtatStage etat, string date_debut, string date_fin)
        +identifiant() int
        +idConvention() int
        +etat() EtatStage
        +dateDebut() string
        +dateFin() string
        +changerEtat(EtatStage)
    }

    class EtatStage {
        <<enumeration>>
        Propose
        ConventionSignee
        EnCours
        Soutenu
        Valide
    }

    class Jury {
        -string president_
        -double grade_president_
        -string rapporteur_
        -string encadrant_
        -double grade_minimum_
        +Jury() = default
        +Jury(string president, double grade_president, string rapporteur, string encadrant, double grade_minimum)
        +president() string
        +rapporteur() string
        +encadrant() string
        +gradePresident() double
        +gradeMinimum() double
        +operator==(const Jury&) bool
        +operator<<(ostream&, const Jury&) ostream&
    }

    class Soutenance {
        -string sujet_
        -string date_
        -string heure_
        -string salle_
        -Jury jury_
        -double note_
        +Soutenance() = default
        +Soutenance(string sujet, string date, string heure, string salle, Jury jury)
        +sujet() string
        +date() string
        +heure() string
        +salle() string
        +jury() Jury
        +note() double
        +enregistrerNote(double)
    }

    class GestionnaireStage {
        -vector~OrganismeAccueil~ organismes_
        -vector~ConventionStage~ conventions_
        -vector~Stage~ stages_
        -vector~OffreStage~ offres_
        -vector~Jury~ jurys_
        -vector~Soutenance~ soutenances_
        +ajouterOrganisme(OrganismeAccueil)
        +ajouterConvention(ConventionStage)
        +ajouterStage(Stage)
        +ajouterOffre(OffreStage)
        +ajouterJury(Jury)
        +ajouterSoutenance(Soutenance)
        +organismes() vector~OrganismeAccueil~
        +conventions() vector~ConventionStage~
        +stages() vector~Stage~
        +offres() vector~OffreStage~
        +jurys() vector~Jury~
        +soutenances() vector~Soutenance~
        +trouverOrganisme(int) optional~OrganismeAccueil~
        +trouverStage(int) optional~Stage~
    }

    class ServicePlanning {
        +verifierConflit(Soutenance, vector~Soutenance~) bool
        +planifier(Soutenance, vector~Soutenance~) bool
    }

    class Persistance {
        <<service>>
        +to_json(json&, OrganismeAccueil)
        +from_json(json&, OrganismeAccueil&)
        +to_json(json&, OffreStage)
        +from_json(json&, OffreStage&)
        +to_json(json&, ConventionStage)
        +from_json(json&, ConventionStage&)
        +to_json(json&, Stage)
        +from_json(json&, Stage&)
        +to_json(json&, Jury)
        +from_json(json&, Jury&)
        +to_json(json&, Soutenance)
        +from_json(json&, Soutenance&)
        +sauvegarderDonnees(GestionnaireStage, string)
        +chargerDonnees(GestionnaireStage&, string)
        +exporterConventionsCSV(GestionnaireStage, string)
    }

    %% Relations
    OrganismeAccueil "1" <-- "*" OffreStage : propose
    OrganismeAccueil "1" <-- "*" ConventionStage : accueille
    ConventionStage "1" <-- "0..1" Stage : concerne
    Stage --> EtatStage
    Jury "1" <-- "*" Soutenance : évalue
    ServicePlanning ..> Soutenance : planifie

    GestionnaireStage o-- "*" OrganismeAccueil
    GestionnaireStage o-- "*" ConventionStage
    GestionnaireStage o-- "*" Stage
    GestionnaireStage o-- "*" OffreStage
    GestionnaireStage o-- "*" Jury
    GestionnaireStage o-- "*" Soutenance

    Persistance ..> GestionnaireStage : sérialise
    Persistance ..> OffreStage
    Persistance ..> Jury
    Persistance ..> Soutenance
    Persistance ..> ConventionStage
    Persistance ..> Stage
    Persistance ..> OrganismeAccueil

## 11. Plan de tests et de validation

Les tests permettront de vérifier le bon fonctionnement du module Stages et Soutenances ainsi que le respect des règles de gestion.

### 11.1 Tests fonctionnels

Les tests suivants sont prévus :

| Test | Description | Résultat attendu |
|---|---|---|
| TEST-01 | Créer un organisme d'accueil valide | Organisme créé |
| TEST-02 | Créer une offre de stage | Offre enregistrée |
| TEST-03 | Créer une convention valide | Convention créée |
| TEST-04 | Effectuer une transition d'état autorisée | Transition acceptée |
| TEST-05 | Effectuer une transition d'état interdite | Opération rejetée |
| TEST-06 | Désigner un président de jury ayant un grade insuffisant | Désignation rejetée |
| TEST-07 | Désigner l'encadrant comme président du jury | Désignation rejetée |
| TEST-08 | Programmer deux soutenances dans la même salle au même moment | Conflit détecté |
| TEST-09 | Programmer deux soutenances avec un même membre de jury indisponible | Conflit détecté |
| TEST-10 | Enregistrer puis recharger les données | Données retrouvées correctement |

### 11.2 Critères de qualité

Le module devra respecter les critères suivants :

- Le code doit être lisible et organisé.
- Les responsabilités des classes doivent être clairement définies.
- Les erreurs doivent être traitées avec des messages compréhensibles.
- Les données invalides doivent être rejetées.
- Le programme doit compiler sans avertissements avec les options de compilation demandées.
- Les fonctionnalités principales doivent être couvertes par des tests.

### 11.3 Validation finale

La validation du module reposera sur la réussite des tests fonctionnels, la vérification des règles de gestion, la compilation du projet et le contrôle de la cohérence entre le code et le document de conception.
