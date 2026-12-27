# Journal de bord — Projet Stages et Soutenances

## Mise en place et socle

**Travail réalisé :**
- Création du dépôt Git de l’équipe et configuration des accès collaborateurs.
- Mise en place de la branche `main` protégée.
- Récupération et centralisation du socle UIN-Campus (projet des TP précédents) comme base du module.
- Création de l’arborescence du module `stages` conformément à la section 6.1 :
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
- Création du module `Persistance` (fonctions libres dans `uin::stages`) et ajout de la section 5.9 dans `docs/conception.md`.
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
- La persistance est implémentée par des fonctions libres, pas par une classe : cela correspond à la couche « Services du module » du §6.3 et ne nécessite aucun état.
- Les tests GoogleTest (niveau approfondissement) sont séparés des programmes de vérification autonomes (niveau base).

---

## Intégration et qualité

**Travail réalisé :**
- Intégration des classes de Ilyacine : `OffreStage`, `Jury`, `Soutenance`, `ServicePlanning`.
- Résolution du conflit `CMakeLists.txt` et alignement des noms (`OrganismeAccueil`, `ConventionStage`).
- Séparation des exécutables de test :
  - `uin-stages-tests` : tests GoogleTest (Organisme, Convention, Stage, Persistance) ;
  - `test_offre_stage`, `test_jury`, `test_soutenance`, `test_service_planning` : programmes de vérification autonomes.
- Ajout de `operator==` pour `OrganismeAccueil` et `OffreStage`.
- Ajout de `operator<<` pour `Jury` et `OffreStage` (ET-13).
- Ajout de `std::optional` dans `GestionnaireStage` (`trouverOrganisme`, `trouverStage`, `trouverConvention`, `trouverOffre`) (ET-18).
- Vérification de la présence de `@brief` sur toutes les classes (ET-37).
- Ajout des messages de fin dans `test_jury` et `test_soutenance` (ET-30 base).
- Extension de la persistance JSON v2 à `OffreStage`, `Jury`, `Soutenance` avec compatibilité v1.
- Vérification de la compilation sans warning (ET-03).
- Tests manuels complets du menu (toutes les combinaisons, cas d’erreur, dates invalides, options CLI).

**Difficultés rencontrées :**
- `std::optional` et `operator==` manquants dans `OrganismeAccueil`.
- Erreurs de compilation dues aux signatures `operator<<` et `operator==` dans `OffreStage`.
- Caches clangd obsolètes après refactorisation (résolus par `rm -rf .cache` et `Restart clangd`).
- Clé JSON `grade minimum` vs `grade_minimum`, corrigée dans `to_json(Jury)`.
- Clé JSON `id_organisme` manquante dans `to_json(OffreStage)`, corrigée.

**Décisions prises :**
- Version JSON passée à 2 ; le chargement accepte encore la version 1 pour ne pas casser les anciens fichiers.
- `ServicePlanning` est sans état et n’a donc pas besoin d’être persisté.

---

## Finalisation, menu par classe et validations

**Travail réalisé :**
- Menu principal réorganisé par classe avec sous-menus :
  - Organismes (ajouter, afficher, modifier, consulter) ;
  - Offres (publier, afficher, modifier, consulter) ;
  - Conventions (créer, afficher, modifier, vérifier) ;
  - Stages (ajouter, afficher, consulter état, modifier état, vérifier transition) ;
  - Jurys (composer, afficher, vérifier contraintes, vérifier président) ;
  - Soutenances (programmer, afficher, enregistrer note, consulter) ;
  - Planning (planifier, vérifier conflits) ;
  - Rapport de synthèse ;
  - Export CSV ;
  - Export du rapport de synthèse (`rapport.txt`) ;
  - Quitter et sauvegarder.
- Implémentation des méthodes de conception :
  - `OrganismeAccueil::modifierInformations` ;
  - `OffreStage::modifierOffre` ;
  - `ConventionStage::modifierConvention`, `verifierInformations` ;
  - `Stage::transitionValide`, `changerEtat` ;
  - `Jury::verifierContraintes`, `verifierConditionsDesignationPresident`, `composer` ;
  - `Soutenance::enregistrerNote` ;
  - `GestionnaireStage` : `modifierOrganisme`, `modifierOffre`, `modifierConvention`, `changerEtatStage`, `trouverConvention`, `trouverOffre`, `soutenance(index)`.
- Définition de `ServicePlanning::planifier` et `ServicePlanning::verifierConflit`.
- Validation de l’heure de `Soutenance` au format `HH:MM` (invariant dans le constructeur).
- Saisie d’heure robuste (`lireHeure`) acceptant `9:00` et `09:00`, normalisée en `HH:MM`, refusant `15h00`.
- Protection des appels à `ServicePlanning::programmer` par `try/catch` pour éviter les arrêts brutaux.
- Affichage des index `[0]`, `[1]`, etc. dans les listes de jurys et de soutenances (puisque ces classes n’ont pas d’identifiant numérique).
- Affichage détaillé lors de la vérification d’une convention.
- Remplacement des `std::cin >>` par `lireDouble` pour éviter les boucles infinies en cas de saisie invalide.

**Difficultés rencontrées :**
- `std::cin` en état d’échec après une saisie invalide provoquant une boucle infinie dans le menu.
- `Soutenance` acceptait toute heure, ce qui faisait échouer `ServicePlanning::programmer`.
- `test_persistance.cpp` utilisait une heure invalide après l’ajout de l’invariant.
- `test_donnees.json` généré par les tests et versionné par erreur.

**Décisions prises :**
- L’heure est validée à la saisie (`lireHeure`) et dans le constructeur de `Soutenance` (format `HH:MM`).
- Les données générées (`test_donnees.json`, `sauvegarde_stages.json`, `conventions.csv`, `rapport.txt`, `journal.log`) sont ajoutées au `.gitignore` et retirées du suivi Git.

---

## Finalisation – Journalisation, rapport exportable et CI

**Travail réalisé :**
- Journalisation des actions dans `journal.log` via `std::clog` redirigé (EF-C08) :
  - `[INFO]` après chaque action réussie ;
  - `[ERREUR]` dans les blocs `catch`.
- Export du rapport de synthèse dans `rapport.txt` (EF-C09 approfondissement).
- Mise en place du workflow GitHub Actions `.github/workflows/ci.yml` :
  - installation de `g++-14`, `cmake`, `ninja` ;
  - configuration avec `CXX=g++-14 CC=gcc-14 cmake --preset debug` ;
  - compilation ;
  - exécution des tests GoogleTest et des programmes de vérification.
- Correction du nom de l’exécutable de test dans le workflow CI.
- Nettoyage du dépôt : retrait des fichiers générés du suivi Git et ajout au `.gitignore`.
- Mise à jour de `docs/conception.md` (section 5.10 Journalisation, mention du rapport exportable).
- Mise à jour de `docs/rapport.md` (journalisation, rapport exportable, CI).
- Mise à jour de `README.md` (options du menu, CI, fichiers générés).

**Difficultés rencontrées :**
- Token GitHub sans scope `workflow` refusant la création de `.github/workflows/ci.yml`.
- Ancien token mémorisé par Git (`~/.git-credentials`).
- Nom d’exécutable incorrect dans le workflow CI (exit code 127).
- Conflits de branches divergentes (`git pull` ouvrant Nano pour le message de merge).

**Décisions prises :**
- Le CI tourne sur `main` et `dev-inoussa` (et sur les Pull Requests vers `main`).
- Les fichiers générés sont ignorés par Git.
- La journalisation utilise `std::clog` redirigé vers `journal.log`, sans classe dédiée (simplicité et conformité EF-C08).

---

## Répartition du travail

| Membre | Rôle principal | Contributions |
|---|---|---|
| Inoussa | Responsable de livraison + Data Manager | Organisation Git, branches, Pull Requests, `JOURNAL.md`, `OrganismeAccueil`, `ConventionStage`, `Stage`, `GestionnaireStage`, `Persistance`, menu interactif, export CSV, options CLI, tests GoogleTest, journalisation, rapport exportable, CI |
| Ilyacine | Conception + Logique métier | `docs/conception.md`, `OffreStage`, `Jury`, `Soutenance`, `ServicePlanning`, tests autonomes, diagramme de classes |
