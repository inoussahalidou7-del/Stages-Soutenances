# jour 1
**Creation de l'arborescence, ajout du socle et des dossiers de documentation
## Repartition des roles
**Responsable de livraison: Halidou Sawani Inoussa
**Responsable de conception: Bachir Ousseini Ilyasine
## Organisation Git 
Nous utilisons la branche 'main' comme branche de reference.
**Chaque membre travaille sur sa branche et propose son code via des Pull Requests.
# jour 2
## Travail réalisé
**Creation de la classe 'OrganismeAccueil' avec ses invariants (nom non vide) et sa documentation Doxygen
**Creation de la classe 'Stage' avec composition de 'OrganismeAccueil' et invariants (sujet non vide, coherence des dates)
**Ecriture des premiers tests de validation manuels pour les classes 'OrganismeAccueil' et 'Stage'
## Difficultes rencomtrees
**Probleme de reseau
## Decisions prises
**Application stricte de la règle d'or (Section 2.3) : le socle reste intact à la racine, notre code est totalement isolé dans le dossier 'modules/stages'.
**Utilisation du namespace 'uin::stages' pour éviter tout conflit de noms.
# jour 3
## Travail réalisé
**Creation des fichiers d'implémentation '.cpp' correspondants ('OrganismeAccueil.cpp' et 'stage.cpp') pour séparer les interfaces de la logique metier.
**Ajout des invariants (ET-10) dans les constructeurs (ex: refus d'un nom d'OrganismeAccueil vide, cohérence des dates de stage).
**Configuration du fichier 'CMakeLists.txt' du module pour compiler les nouveaux fichiers '.cpp' et générer les commandes de compilation.
## Décisions prises
**Utilisation de la directive CMake `CMAKE_EXPORT_COMPILE_COMMANDS=ON` pour générer un fichier de compilation propre et adapté aux chemins relatifs du projet de groupe.
**Application stricte de la règle d'or : le socle reste intact à la racine, tout notre code est isolé dans le namespace 'uin::stages'.
# jour 4
## Travail réalisé
**Création de la structure de la classe 'ConventionStage' avec composition du 'Stage' et invariants sur les tuteurs.
**Création du fichier 'main.cpp' minimaliste dans le module pour valider la génération de l'exécutable.
**Configuration complète du `CMakeLists.txt` du module (bibliothèque + exécutable).
## Difficultés rencontrées
**Aucun 
## Décisions prises
**Le `main.cpp` sera enrichi plus tard pour accueillir le menu interactif (EF-C05). Pour l'instant, il sert de point d'entrée technique.
