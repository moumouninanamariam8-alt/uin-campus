# Rapport final — Sujet 6 : Résidences universitaires

Équipe : Moumouni Nana Mariama,Hamadou Garba Alfari Ramla,Soumaila Nomao Souraya  ·  Module : `POO/residences universitaires`  ·  Version : [À COMPLÉTER : v1.1 / v2.0]


---

## 1. Introduction

**Contexte.** Attribution de chambres en résidence universitaire selon des critères sociaux et académiques, suivi des loyers et des états des lieux, dans le cadre du projet UIN-Campus.

**Objectifs.** Concevoir et réaliser en C++ moderne le module `residences` au-dessus du socle UIN-Campus.

**Périmètre réalisé.** [À COMPLÉTER : exigences RSD-01 à RSD-05 réalisées, fonctionnalités avancées retenues, ce qui n'a pas été fait.]

## 2. Analyse

- **Acteurs** : gestionnaire de résidence, étudiant, responsable financier.
- **Cas d'utilisation** : voir `docs/conception.md`, section 2 (UC1 à UC7). [À COMPLÉTER : mettre à jour si le périmètre a changé.]
- **Règles métier** : capacité d'une chambre jamais dépassée ; classement selon une politique configurable avec départage déterministe ; loyers en entiers (FCFA) ; une demande a un seul état à la fois. [À COMPLÉTER]

## 3. Conception

Reprendre et mettre à jour depuis `docs/conception.md` :

1. Diagramme de classes (section 3).
2. Responsabilités et invariants (section 4).
3. Relations et propriété (section 5).
4. Hiérarchie ou variant, généricité, patrons (section 6).
5. Gestion des erreurs et garanties (section 6).
6. Persistance (section 7).

[À COMPLÉTER : ajuster chaque point à l'état final du code.]

## 4. Réalisation

- **Organisation du code** : `include/uincampus/residences/`, `src/`, `app/main.cpp`, `tests/`, `donnees/` ; CMake et CI.
- **Points techniques remarquables** : [À COMPLÉTER : exemples possibles : `std::variant` pour les états, politiques en Stratégie, tri avec projections, garantie forte de l'attribution.]
- **Difficultés rencontrées et solutions** : [À COMPLÉTER]

## 5. Qualité

- **Stratégie de test** : [À COMPLÉTER : liste des tests, cas incontournables couverts.]
- **Couverture** : [À COMPLÉTER : chiffres réels, outil utilisé.]
- **Outils et CI** : [À COMPLÉTER : `.github/workflows/ci.yml`, compilateurs, options d'avertissement.]
- **Résultats de la revue croisée** : [À COMPLÉTER : voir `docs/revue/`.]

## 6. Bilan

- **Écarts avec le dossier de conception et leurs raisons** : [À COMPLÉTER]
- **Limites** : [À COMPLÉTER]
- **Perspectives** : [À COMPLÉTER]

## 7. Annexes

- **Demandes de modification du socle** : [À COMPLÉTER, ou « aucune »]
- **Déclaration d'usage d'outils d'assistance** : [À COMPLÉTER : indiquer honnêtement les outils utilisés (par exemple un assistant IA), pour quelles tâches et ce qui a été vérifié par l'équipe.]
- **Sources citées** : [À COMPLÉTER]
