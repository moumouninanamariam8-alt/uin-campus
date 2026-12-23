# Dossier de conception — Sujet 6 : Résidences universitaires

**Projet intégrateur — POO en C++ moderne (UIN-Campus)**
Équipe : Moumouni Nana Mariama ,Hamadou Garba Alfari Ramla , Soumaila Nomao Souraya
         
  ·  Module : `residences universitaires`  ·  Espace de noms : `uin::residences`
Jalon 1 — fichier `docs/conception.md`


---

## 1. Reformulation du sujet et périmètre retenu

L'université attribue des chambres en résidence selon des critères sociaux et académiques, gère les loyers et les états des lieux. Le module `residences` s'appuie sur le socle UIN-Campus (`Etudiant`, `Matricule`, `Journal`) sans le modifier.

### Socle fonctionnel (obligatoire, version 1.1)

| Réf. | Exigence | Classes principales |
|---|---|---|
| RSD-01 | Gérer résidences, bâtiments et chambres (numéro, type simple/double, capacité, état) | `Residence`, `Batiment`, `Chambre` |
| RSD-02 | Enregistrer les demandes de logement avec leurs critères (distance, situation sociale, résultats académiques) | `DemandeLogement` |
| RSD-03 | Classer les demandes selon une politique configurable et attribuer les chambres | `PolitiqueAttribution`, `Attribution`, `GestionResidence` |
| RSD-04 | Gérer les entrées et sorties avec état des lieux | `Sejour`, `EtatDesLieux` |
| RSD-05 | Suivre les loyers mensuels (entiers, en francs CFA) et les impayés | `Loyer` |

### Fonctionnalités avancées visées (au moins deux)

D'après les fichiers du dépôt, l'équipe vise :

- **Liste d'attente et réattribution automatique** à la libération d'une chambre (patron Observateur) : `ListeAttente`.
- **Plusieurs politiques d'attribution comparées** sur les mêmes demandes : `PolitiqueAttribution` et ses variantes.

Liste d'attente et réattribution automatique,Plusieurs politiques d'attribution comparées
 : confirmer les deux fonctionnalités avancées réellement retenues et retirer les autres.]`

---

## 2. Cas d'utilisation principaux

**Acteurs** : le *gestionnaire de résidence* (acteur principal), l'*étudiant* (demandeur, acteur secondaire), le *responsable financier* (suivi des loyers).

| N° | Cas d'utilisation | Acteur | Scénario nominal |
|---|---|---|---|
| UC1 | Enregistrer une demande | Gestionnaire | Saisie ou import CSV d'une demande avec ses critères ; la demande passe à l'état *EnAttente*. |
| UC2 | Classer et attribuer | Gestionnaire | Choix d'une politique ; classement des demandes ; attribution d'une chambre à chaque demande classée tant qu'il reste des places. |
| UC3 | Enregistrer une entrée | Gestionnaire | Création du séjour et de l'état des lieux d'entrée ; la chambre accueille l'étudiant. |
| UC4 | Enregistrer une sortie | Gestionnaire | Clôture du séjour, état des lieux de sortie, libération de la place ; la liste d'attente est notifiée. |
| UC5 | Suivre les loyers | Responsable financier | Enregistrement des paiements mensuels ; liste des impayés. |
| UC6 | Signaler un incident | Gestionnaire | Création, prise en charge puis clôture d'un incident sur une chambre. |
| UC7 | Produire des rapports | Gestionnaire | Taux d'occupation par résidence, loyers impayés. |

**Scénarios alternatifs importants**

- UC2 : plus aucune chambre disponible → l'attribution échoue proprement (erreur dédiée), la demande reste *EnAttente*.
- UC2 : deux demandes de même score → départage déterministe par un critère secondaire (identifiant de la demande).
- UC3 : chambre double déjà à moitié occupée → l'étudiant peut y être placé, la chambre devient *Occupee*.
- UC4 : sortie d'un étudiant → réattribution automatique à la première demande de la liste d'attente.

---

## 3. Diagramme de classes

```mermaid
classDiagram
  direction TB

  class Residence {
    -string nom
    -vector~Batiment~ batiments
    +ajouterBatiment(b)
    +chambresLibres() vector~Chambre~
  }
  class Batiment {
    -string nom
    -vector~Chambre~ chambres
    +ajouterChambre(c)
    +tauxOccupation() double
  }
  class Chambre {
    -int numero
    -TypeChambre type
    -int capacite
    -EtatChambre etat
    -vector~Matricule~ occupants
    +placesRestantes() int
    +accueillir(m)
    +liberer(m)
    +abonner(o)
  }
  class TypeChambre {
    <<enumeration>>
    Simple
    Double
  }
  class EtatChambre {
    <<variant>>
    Libre
    PartiellementOccupee
    Occupee
    EnTravaux
  }

  class DemandeLogement {
    -int id
    -Matricule etudiant
    -CriteresAttribution criteres
    -EtatDemande etat
    +changerEtat(e)
  }
  class CriteresAttribution {
    -int distanceKm
    -int situationSociale
    -double moyenne
  }
  class EtatDemande {
    <<variant>>
    EnAttente
    Attribuee
    Refusee
    Annulee
  }

  class PolitiqueAttribution {
    <<interface>>
    +nom() string
    +score(d) double*
  }
  class PolitiqueSociale
  class PolitiqueAcademique
  class PolitiqueDistance
  class PolitiquePonderee

  class Attribution {
    -int idDemande
    -Matricule etudiant
    -int numeroChambre
    -string date
  }
  class Sejour {
    -Matricule etudiant
    -int numeroChambre
    -string dateEntree
    -optional~string~ dateSortie
    +estEnCours() bool
    +cloturer(date)
  }
  class EtatDesLieux {
    -TypeEtatDesLieux type
    -Matricule etudiant
    -int numeroChambre
    -string date
    -string observations
  }
  class Loyer {
    -Matricule etudiant
    -int mois
    -int montantFcfa
    -int montantPaye
    +reste() int
    +estImpaye() bool
  }

  class ObservateurLiberation {
    <<interface>>
    +surChambreLiberee(numero)*
  }
  class ListeAttente {
    -deque~DemandeLogement~ file
    +ajouter(d)
    +surChambreLiberee(numero)
  }
  class Incident {
    -int id
    -int numeroChambre
    -string description
    -StatutIncident statut
    +prendreEnCharge()
    +cloturer()
  }
  class Rapports {
    +tauxOccupation(residence) double
    +loyersImpayes() vector~Loyer~
  }
  class Persistence {
    +chargerCampus(chemin)
    +importerDemandes(chemin)
    +sauvegarder(chemin)
  }
  class GestionResidence {
    -vector~Residence~ residences
    -vector~DemandeLogement~ demandes
    -vector~Sejour~ sejours
    -unique_ptr~PolitiqueAttribution~ politique
    +enregistrerDemande(d)
    +classerDemandes() vector~DemandeLogement~
    +attribuer(d) Attribution
    +entrer(a, edl) Sejour
    +sortir(s, edl)
    +changerPolitique(p)
  }

  class Matricule {
    <<socle>>
  }
  class Journal {
    <<socle>>
  }

  Residence "1" *-- "1..*" Batiment
  Batiment "1" *-- "1..*" Chambre
  Chambre --> TypeChambre
  Chambre --> EtatChambre
  Chambre o-- Matricule : occupants
  DemandeLogement *-- CriteresAttribution
  DemandeLogement --> EtatDemande
  PolitiqueAttribution <|.. PolitiqueSociale
  PolitiqueAttribution <|.. PolitiqueAcademique
  PolitiqueAttribution <|.. PolitiqueDistance
  PolitiqueAttribution <|.. PolitiquePonderee
  GestionResidence o-- PolitiqueAttribution
  GestionResidence *-- Residence
  GestionResidence *-- DemandeLogement
  GestionResidence *-- Sejour
  GestionResidence ..> Attribution : crée
  GestionResidence ..> EtatDesLieux
  GestionResidence ..> Loyer
  Chambre ..> ObservateurLiberation : notifie
  ObservateurLiberation <|.. ListeAttente
  GestionResidence o-- ListeAttente
  Incident ..> Chambre
  Rapports ..> GestionResidence
  Persistence ..> GestionResidence
  GestionResidence ..> Journal
  Sejour --> Matricule
```

**Liens avec le socle** : `Matricule` identifie l'étudiant partout dans le module (on ne copie pas l'objet `Etudiant`) ; `Journal` reçoit les traces des opérations importantes (attribution, entrée, sortie).

---

## 4. Responsabilité, invariants et type de chaque classe principale

| Classe | Type | Responsabilité | Invariants |
|---|---|---|---|
| `Residence` | entité | Regroupe les bâtiments d'une résidence | nom non vide ; numéros de bâtiments uniques |
| `Batiment` | entité | Regroupe les chambres d'un bâtiment | numéros de chambres uniques dans le bâtiment |
| `Chambre` | entité | Gère ses occupants et son état | `occupants.size() <= capacite` ; l'état est cohérent avec le nombre d'occupants ; pas d'occupant en double |
| `DemandeLogement` | entité | Représente la demande d'un étudiant | identifiant unique ; un seul état à la fois ; un étudiant a au plus une demande active |
| `CriteresAttribution` | objet valeur | Regroupe les critères de classement | `distanceKm >= 0` ; moyenne dans l'échelle de notation |
| `PolitiqueAttribution` | service (stratégie) | Calcule un score par demande | `score` est déterministe et sans effet de bord |
| `Attribution` | objet valeur | Résultat immuable d'une attribution | référence une demande et une chambre existantes |
| `Sejour` | entité | Période d'occupation d'une chambre | `dateSortie` absente ou postérieure à `dateEntree` |
| `EtatDesLieux` | objet valeur | Constat d'entrée ou de sortie | type, date et chambre renseignés |
| `Loyer` | entité | Loyer mensuel d'un étudiant (entier, FCFA) | `0 <= montantPaye <= montantFcfa` ; montants entiers |
| `ListeAttente` | service (observateur) | File des demandes sans chambre, réattribution à la libération | ordre de la file stable et déterministe |
| `Incident` | entité | Signalement et suivi d'un problème | transitions d'état autorisées : Ouvert → EnCours → Resolu |
| `Rapports` | service | Statistiques et états récapitulatifs | lecture seule, ne modifie pas le domaine |
| `Persistence` | service | Lecture/écriture JSON et import CSV | un fichier invalide n'altère pas l'état en mémoire |
| `GestionResidence` | service (façade) | Orchestre les cas d'utilisation | opérations atomiques (garantie forte pour l'attribution) |

Le **domaine** (`Residence` à `Incident`) ne dépend ni de la console, ni de JSON, ni des fichiers. Seule `Persistence` connaît JSON et CSV ; seul `app/main.cpp` connaît la console.

---

## 5. Représentation des relations et de la propriété

| Relation | Choix | Justification |
|---|---|---|
| `Residence` → `Batiment` → `Chambre` | composition, `std::vector` par valeur | La résidence possède ses bâtiments ; durée de vie liée. |
| `GestionResidence` → `PolitiqueAttribution` | `std::unique_ptr` | Propriété exclusive d'un objet polymorphe ; changement de politique à l'exécution. |
| `Chambre` → observateurs | pointeur ou référence non possédante | Le sujet ne possède pas ses observateurs ; la durée de vie est gérée par `GestionResidence`. |
| `Attribution`, `Sejour`, `EtatDesLieux`, `Loyer` → chambre/étudiant | identifiants (`numeroChambre`, `Matricule`) | Évite les pointeurs pendants et simplifie la persistance. |
| `DemandeLogement` → étudiant | `Matricule` | Le socle reste propriétaire de `Etudiant`. |

`[À COMPLÉTER : vérifier ces choix par rapport au code réel et au chapitre 14.]`

---

## 6. Hiérarchie ou variant, généricité, patrons

**Hiérarchie (héritage + polymorphisme dynamique)** pour les politiques d'attribution : l'ensemble des politiques est *ouvert* (on peut en ajouter sans modifier le service). `PolitiqueSociale`, `PolitiqueAcademique`, `PolitiqueDistance` et `PolitiquePonderee` implémentent `PolitiqueAttribution`.

**`std::variant`** pour `EtatChambre` et `EtatDemande` : les états forment un ensemble *fermé* et connu ; `std::visit` rend le traitement exhaustif et vérifié à la compilation, sans allocation dynamique.

**Patrons envisagés**

| Patron | Où | Justification |
|---|---|---|
| Stratégie | `PolitiqueAttribution` | Comparer plusieurs politiques sur les mêmes demandes. |
| Observateur | `Chambre` → `ListeAttente` | Réattribution automatique quand une chambre se libère, sans couplage direct. |
| Façade | `GestionResidence` | Point d'entrée unique pour `app/main.cpp`. |

**Classement** : tri avec projections et critère secondaire (identifiant de la demande) pour départager les égalités de score de façon déterministe.

**Gestion des erreurs et garanties** : exceptions dédiées (attribution impossible, chambre indisponible, données invalides). L'attribution offre la **garantie forte** : on travaille sur une copie de la chambre et de la demande, puis on valide (échange) seulement si tout a réussi.

---

## 7. Format de persistance

Format retenu : **JSON** pour la sauvegarde de l'état du campus (via `nlohmann_json`), **CSV** pour les jeux de données d'exemple et l'import des demandes (`donnees/campus.csv`, `donnees/demandes_import.csv`).

Exemple de fichier JSON (annoté ci-dessous) :

```json
{
  "residences": [
    {
      "nom": "Residence Centrale",
      "batiments": [
        {
          "nom": "Batiment A",
          "chambres": [
            { "numero": 101, "type": "double", "capacite": 2, "occupants": ["M-0001"] },
            { "numero": 102, "type": "simple", "capacite": 1, "occupants": [] }
          ]
        }
      ]
    }
  ],
  "demandes": [
    {
      "id": 1,
      "etudiant": "M-0002",
      "criteres": { "distanceKm": 320, "situationSociale": 3, "moyenne": 14.5 },
      "etat": "EnAttente"
    }
  ],
  "loyers": [
    { "etudiant": "M-0001", "mois": 12, "montantFcfa": 15000, "montantPaye": 15000 }
  ]
}
```

Annotations : `type` vaut `simple` ou `double` ; `occupants` liste des matricules ; `etat` est l'un des états du variant `EtatDemande` ; les montants sont des entiers en francs CFA. Les valeurs ci-dessus sont des exemples. `[À COMPLÉTER : colonnes exactes des deux fichiers CSV.]`

Un fichier invalide lève une erreur `DonneesInvalides` et laisse l'état en mémoire inchangé.

---

## 8. Stratégie de test

Les tests du module doivent couvrir les quatre cas incontournables du sujet. `[À COMPLÉTER : vérifier que chaque ligne ci-dessous correspond bien au contenu réel de vos fichiers de test.]`

| Fichier de test | Ce qu'il vérifie |
|---|---|
| `test_chambre.cpp` | Chambre double à moitié occupée ; capacité jamais dépassée ; états cohérents |
| `test_attribution.cpp` | Égalité de score départagée de façon déterministe ; attribution impossible (plus de chambres) ; changement de politique |
| `test_liste_attente.cpp` | Réattribution automatique à la libération d'une chambre |
| `test_sejour.cpp` | Entrée, sortie, clôture du séjour ; sortie puis réattribution |
| `test_loyer.cpp` *(prévu)* | Montants entiers, calcul du reste, impayés |
| `test_persistence.cpp` *(prévu)* | Aller-retour JSON ; fichier invalide sans effet sur l'état |

Outil : l'équipe utilise un en-tête maison `verif.h`. `[À COMPLÉTER : justifier ce choix, ou migrer vers GoogleTest comme prévu par la section 6.2 du cahier des charges.]` Les tests sont lancés en CI (`.github/workflows/ci.yml`) ; la branche principale doit rester verte.

---

## 9. Planning et répartition des rôles

| Rôle | Responsable | Périmètre |
|---|---|---|
| Domaine (chambres, demandes) | Ramala Alfari Garba | `Residence`, `Batiment`, `Chambre`, `DemandeLogement` |
| Attribution et politiques | Souraya Nomao | `PolitiqueAttribution`, `Attribution`, `GestionResidence` |
| Séjours, états des lieux, loyers | Nana Mariama | `Sejour`, `EtatDesLieux`, `Loyer` |
| Persistance, rapports, application | Nana Mariama Moumouni | `Persistence`, `Rapports`, `app/main.cpp` |
| Tests, CI, documentation | Nana Mariama Moumouni | `tests/`, `ci.yml`, `docs/` |

| Étape | Échéance | Contenu |
|---|---|---|
| Jalon 1 | fin S2 | Dossier de conception |
| Jalon 2 | fin S4 | Version 1.1 : socle fonctionnel testé, CI verte, revue croisée |
| Version 2.0 | [À COMPLÉTER] | Fonctionnalités avancées, rapport final |
