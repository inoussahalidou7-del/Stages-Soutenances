# Journal de bord — Projet Stages et Soutenances

## Mise en place et socle

**Travail réalisé :**
- Création du dépôt Git de l’équipe et configuration des accès collaborateurs.
- Mise en place de la branche 'main' protégée.
- Récupération et centralisation du socle UIN-Campus (projet des TP précédents) comme base du module.
- Création de l’arborescence du module "stages" conformément à la section 6.1 :
  - `modules/stages/include/uincampus/stages/`
  - `modules/stages/src/`
  - `modules/stages/app/`
  - `modules/stages/tests/`
  - `modules/stages/donnees/`
  - `docs/` et `docs/revue/`
  - `JOURNAL.md`
- Création des classes `OrganismeAccueil`, `ConventionStage` et `Stage` (STG-01 à STG-03) avec séparation `.hpp` / `.cpp`.
- Ajout des invariants dans les constructeurs :
  - nom d’organisme non vide ;
  - dates de convention cohérentes ;
  - dates de stage cohérentes.
- Mise en place de la documentation Doxygen (`@brief`) sur les classes.

**Difficultés rencontrées :**
- Conflits entre l’extension C/C++ de Microsoft et clangd.
- Problème de chemins d’inclusion après la séparation socle / module.
- Ancien fichier `compile_commands.json` pointant vers le dossier du socle.

**Décisions prises :**
- Le socle reste intact à la racine ; tout le code du module est isolé dans `modules/stages/`.
- Namespace unique `uin::stages` pour éviter les conflits.
- Branches individuelles (`dev-inoussa`, `feature-ilyacine`) et Pull Requests vers `main`.

---

## Données, persistance et menu

**Travail réalisé :**
- Création de la classe `GestionnaireStage` pour centraliser organismes, conventions et stages.
- Implémentation de la persistance JSON avec `nlohmann/json` :
  - `to_json` / `from_json` pour les classes du domaine ;
  - `sauvegarderDonnees` / `chargerDonnees` ;
  - ajout du champ `version` dans le fichier JSON (EF-C02) ;
  - sauvegarde atomique via fichier `.tmp` puis `std::filesystem::rename` (EF-C04).
- Création du module `Persistance` (fonctions libres dans `uin::stages`) et ajout de la section 5.7 dans `docs/conception.md`.
- Implémentation du menu interactif (EF-C05) dans `app/main.cpp` :
  - ajout d’organismes ;
  - ajout de conventions ;
  - affichage des organismes et conventions ;
  - ajout et affichage des stages ;
  - export CSV ;
  - rapport de synthèse ;
  - quitter et sauvegarder.
- Mise en place d’une saisie robuste :
  - `lireEntier` (refuse les lettres) ;
  - `lireTexte` (refuse le vide) ;
  - `lireNom` (lettres, espaces, tirets, apostrophes) ;
  - `lireAdresse` (lettres et chiffres) ;
  - `lireTelephone` (chiffres, espaces, tirets, `+`) ;
  - `lireEmail` (format email) ;
  - `lireDate` (format `AAAA-MM-JJ` + vérification du calendrier, années bissextiles).
- Export CSV des conventions (EF-C06) avec BOM UTF-8 et séparateur `;`.
- Options de ligne de commande `--aide`, `--help` et `--version` (EF-C10) avec codes de retour 0, 1, 2.
- Rapport de synthèse à l’écran (EF-C09).

**Difficultés rencontrées :**
- Configuration de `nlohmann/json` via `FetchContent` et visibilité des en-têtes pour clangd.
- Obligation d’un constructeur par défaut pour `nlohmann::json::get<T>()`.
- Compilation avec `g++-14` nécessaire pour `<print>` et C++23.
- Conflits Git sur `modules/stages/CMakeLists.txt` lors de l’intégration de la branche de Ilyacine.

**Décisions prises :**
- La persistance est implémentée par des fonctions libres, pas par une classe : cela correspond à la couche « Services du module » du 6.3 et ne nécessite aucun état.
- Les tests GoogleTest (niveau approfondissement) sont séparés des programmes de vérification autonomes (niveau base).

---

## Intégration et qualité

**Travail réalisé :**
- Intégration des classes de Ilyacine : `OffreStage`, `Jury`, `Soutenance`.
- Résolution du conflit `CMakeLists.txt` et alignement des noms (`OrganismeAccueil`, `ConventionStage`).
- Séparation des exécutables de test :
  - `uin-stages-tests` : tests GoogleTest (Organisme, Convention, Stage, Persistance) ;
  - `test_offre_stage`, `test_jury`, `test_soutenance` : programmes de vérification autonomes.
- Ajout de `operator==` pour `OrganismeAccueil` et `OffreStage`.
- Ajout de `operator<<` pour `Jury` et `OffreStage` (ET-13).
- Ajout de `std::optional` dans `GestionnaireStage` (`trouverOrganisme`, `trouverStage`) (ET-18).
- Vérification de la présence de `@brief` sur toutes les classes (ET-37).
- Ajout des messages de fin dans `test_jury` et `test_soutenance` (ET-30 base).
- Extension de la persistance JSON v2 à `OffreStage`, `Jury`, `Soutenance` avec compatibilité v1.
- Vérification de la compilation sans warning (ET-03).
- Tests manuels complets du menu (toutes les combinaisons, cas d’erreur, dates invalides, options CLI).

**Difficultés rencontrées :**
- `std::optional` et `operator==` manquants dans `OrganismeAccueil`.
- Erreurs de compilation dues aux signatures `operator<<` et `operator==` dans `OffreStage`.
- Caches clangd obsolètes après refactorisation (résolus par `rm -rf .cache` et `Restart clangd`).

**Décisions prises :**
- Version JSON passée à 2 ; le chargement accepte encore la version 1 pour ne pas casser les anciens fichiers.
- `ServicePlanning` est sans état et n’a donc pas besoin d’être persisté.

---

## Répartition du travail

| Membre | Rôle principal | Contributions |
|---|---|---|
| Inoussa | Responsable de livraison + Data Manager | Organisation Git, branches, Pull Requests, `JOURNAL.md`, `OrganismeAccueil`, `ConventionStage`, `Stage`, `GestionnaireStage`, `Persistance`, menu interactif, export CSV, options CLI, tests GoogleTest |
| Ilyacine | Conception + Logique métier | `docs/conception.md`, `OffreStage`, `Jury`, `Soutenance`, tests autonomes, diagramme de classes, `ServicePlanning` (en cours) |

---

## Reste à faire avant le Jalon 3

- `ServicePlanning` (STG-05) côté Ilyacine.
- Mise à jour de `docs/conception.md` : ajout de `Persistance`, `GestionnaireStage`, opérations CRUD.
- Rapport final `docs/rapport.md` (5 à 8 pages).
- Revue croisée (section 9 du cahier des charges).
- Éventuellement : journalisation (`std::clog`), second rapport exportable, tests GoogleTest pour les classes de Ilyacine.
