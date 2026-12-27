# Rapport final — Sujet 6 : Résidences universitaires

Équipe : Moumouni Nana Mariama,Hamadou Garba Alfari Ramla,Soumaila Nomao Souraya  ·  Module : `POO/residences universitaires`  ·  Version :  v2.0


---

## 1. Introduction

**Contexte.** Attribution de chambres en résidence universitaire selon des critères sociaux et académiques, suivi des loyers et des états des lieux, dans le cadre du projet UIN-Campus.

**Objectifs.** Concevoir et réaliser en C++ moderne le module `POO/residences` au-dessus du socle UIN-Campus.

**Périmètre réalisé.** 
RSD-01   Gérer les résidences, bâtiments et chambres (numéro, type : simple, double, capacité, état)
RSD-02   Enregistrer les demandes de logement des étudiants du socle, avec leurs critères (distance du domicile, situation sociale, résultats académiques)
RSD-03   Classer les demandes selon une politique d’attribution configurable, et attribuer les chambres
RSD-04   Gérer les entrées et sorties, avec état des lieux
RSD-05   Suivre les loyers mensuels (montants entiers en francs CFA) et les impayés


## 2. Analyse

- **Acteurs** : gestionnaire de résidence, étudiant, responsable financier.
- **Cas d'utilisation** : voir `docs/conception.md`, section 2 (UC1 à UC7). 
- **Règles métier** : capacité d'une chambre jamais dépassée ; classement selon une politique configurable avec départage déterministe ; loyers en entiers (FCFA) ; une demande a un seul état à la fois.Une chambre en maintenance n'a aucun occupant;un meme matricule ne peut pas etre ajoute deux foix dans une chambre;une demande annulee ne peut pas etre annulee de nouveau.

## 3. Conception

Reprendre et mettre à jour depuis `docs/conception.md` :

1. Diagramme de classes (section 3).
2. Responsabilités et invariants (section 4).
3. Relations et propriété (section 5).
4. Hiérarchie ou variant, généricité, patrons (section 6).
5. Gestion des erreurs et garanties (section 6).
6. Persistance (section 7).


## 4. Réalisation

- **Organisation du code** : `include/uincampus/residences/`, `src/`, `app/main.cpp`, `tests/`, `donnees/` ; CMake et CI 
- **Points techniques remarquables** :  une enumeration StatutDemande represente les etats d'une demande.Le patron Strategique permet de changer la politique de classement.
- **Difficultés rencontrées et solutions** : la difficultes rencontrer c'est lors de la compilation comme le code a ete scinde en 3 partie alors les codes ne se ressemblait pas ya des partie qui ne se trouvit pas dans les restes des codes alors pour resoudre le probleme ont a fait la correction des tout les codes a partir de nos codes qu'on a fait afin de pouvoir les compiler sans problemes. 

## 5. Qualité

- **Stratégie de test** : le test sont dans tests/residences/ et se lancent avec CTest.Les quatre tests(attribution,chambre,lista d'attente,sejour) reussissent.
- **Couverture** : non mesuree
- **Outils et CI** : compilation avec CMake(GCC 14.2.0,C++23,options -Wall -Wextra -Wpedantic -Wshadow -Wconversion).Integratin continue prepare avec GitHub actions(.github/workflows/ci.yml,GCC 14 et CLang 18).
- **Résultats de la revue croisée** : aucune revue croisee documentee

## 6. Bilan

- **Écarts avec le dossier de conception et leurs raisons** : Certains methodes des classes ont changes au cours du developpement (par exemple dans chambre et LiateAttente),sans que les anciens tests suivent.Nous avons adapte ces tests au code final.
- **Limites** : l'application s'utilise en console sans interface graphique.la couverture des tests n'est pas mesures et l'integration continue n'est pas en place.
- **Perspectives** : Mettre en place l'integration continue avec GitHub actions,mesurer la couverture des tests et ajouter une interface graphique.

## 7. Annexes

- **Demandes de modification du socle** : ya une modification au niveau de CMakeLists.txt,y compris au niveau du programme principale,ya egalement une modification au niveau du README.md.
- **Déclaration d'usage d'outils d'assistance** : Pour l'assitance on a utiliser CLAUDE et chatGPT(rediger le rapport,comprendre les erreurs de compilation e surtout comprendre le projet qui nous a ete demandee de realiser).Sa nous a aider a la redaction du rapport,correction de CMake,adapter des tests correction de differents codes etc...
- **Sources citées** : le cours de POO du ZIP envoyer,la documentation C++ dont std::variant
