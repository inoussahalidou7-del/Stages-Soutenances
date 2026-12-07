**Creation de l'arborescence, ajout du socle et des dossiers de documentation
## Repartition des roles
**Responsable de livraison: Halidou Sawani Inoussa
**Responsable de conception: Bachir Ousseini Ilyasine
## Organisation Git 
Nous utilisons la branche 'main' comme branche de reference.
**Chaque membre travaille sur sa branche et propose son code via des Pull Requests.
## Travail réalisé
**Creation de la classe 'Organisme' avec ses invariants (nom non vide) et sa documentation Doxygen
**Creation de la classe 'Stage' avec composition de 'Organisme' et invariants (sujet non vide, coherence des dates)
**Ecriture des premiers tests de validation manuels pour les classes 'Organisme' et 'Stage'
## Difficultes rencomtrees
**Probleme de reseau
## Decisions prises
**Application stricte de la règle d'or (Section 2.3) : le socle reste intact à la racine, notre code est totalement isolé dans le dossier 'modules/stages'.
**Utilisation du namespace 'uin::stages' pour éviter tout conflit de noms.