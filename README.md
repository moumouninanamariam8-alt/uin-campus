# UIN-Campus

## Versions des outils
 -g++ --version
 -clang++ --version
 -cmake --version
 -ninja --version
 -gdb --version
 -git --version

## Commandes de construction
cmake --preset debug
cmake --build --preset debug
./build/debug/uin-campus 


# UIN-Campus — Module Résidences universitaires (sujet 6)

Module de gestion des résidences de l'UIN : résidences, bâtiments et chambres, demandes de
logement des étudiants, classement selon une politique d'attribution configurable, attribution des
chambres, entrées/sorties avec état des lieux, loyers mensuels (en francs CFA entiers) et impayés,
liste d'attente, incidents, rapports et exports CSV pour tableur français.

Niveau visé : **base** (C++20, CSV, hiérarchie polymorphe, exceptions métier, programme de vérification).

## Équipe
- Hamadou Garba Alfari Ramla — (residences,batiments,chambres,Sejour,EtatDesLieux,Date,ErreueResidence,Validation,outils)
- Soumaila Nomao Souraya — (DemendeLogement,Attribution,ListeAttente)
- Moumouni Nana Mariama  — (Loyer,Incident,GestionResidence,Persistence,Rapports,PolitiqueAttribution,app/main,donnees)

## Prérequis
- CMake 3.20+, GCC 13+ ou Clang 17+ (C++20). Aucune bibliothèque externe.

## Construction et tests
    cmake -S . -B build
    cmake --build build
    ctest --test-dir build --output-on-failure

Sans CMake (g++ seul), depuis `modules/residences` :

    g++ -std=c++20 -Wall -Wextra -Iinclude src/*.cpp app/main.cpp -o uin-residences
    g++ -std=c++20 -Wall -Wextra -Iinclude src/*.cpp tests/test_sejour.cpp -o test_sejour && ./test_sejour

## Utilisation
    ./build/modules/residences/uin-residences \
        --campus modules/residences/donnees/campus.csv --donnees mes_donnees.csv

Options : `--aide`, `--version`, `--campus FICHIER`, `--donnees FICHIER`.
Codes de retour : 0 succès, 1 erreur (ex. fichier corrompu), 2 saisie interrompue (Ctrl+D).

Scénario type : créer une résidence, un bâtiment, des chambres → importer
`donnees/demandes_import.csv` (menu 5) → attribuer (7) → entrée (9) → loyer (11) → paiement (12) →
rapports (15, 16) → export (17) → sauvegarde (18).
