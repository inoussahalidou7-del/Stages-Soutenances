# UIN-Campus — Module Stages-Soutenances
Ce module étend le socle UIN-Campus pour gérer les organismes d’accueil, les offres de stage, les conventions, le suivi des stages, les jurys, les soutenances et la planification de ces dernières.

## Équipe
- Halidou Sawani Inoussa – Responsable de livraison / données et persistance
- Bachir Ousseini Ilyasine – Responsable de conception / logique métier

## Prérequis
- CMake 3.28+, Ninja, GCC 14+ ou Clang 18+

## Construction et tests
cmake --preset debug
cmake --build --preset debug
ctest --preset debug

## Utilisation
./build/debug/modules/stages/uin-stages
./build/debug/modules/stages/test_offre_stage
./build/debug/modules/stages/test_jury
./build/debug/modules/stages/test_soutenance 
--campus donnees/campus.json 
--donnees donnees/stages.json
Options : --aide, --version, --verbeux, …

## Jeux de données
Description des fichiers de `modules/stages/donnees/`.

## Documentation
cmake --build --preset debug --target documentation

## État du projet
Fonctionnalités réalisées, limites connues.