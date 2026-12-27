#include "uincampus/residences/GestionResidence.hpp"
#include "uincampus/residences/ListeAttente.hpp"
#include "verif.hpp"

using namespace uin::residences;
using verif::exiger;
using verif::exigerErreur;

int main() {
    verif::Verification v;

    v.cas("liste vide : prochain et depiler ne renvoient rien", [] {
        ListeAttente l;
        exiger(l.vide(), "liste vide");
    });

    v.cas("ordre d'insertion respecte (premier arrive, premier servi)", [] {
        ListeAttente l;
        l.ajouter("D1");
        l.ajouter("D2");
        l.ajouter("D3");
        exiger(l.ids().front() == "D1" && l.taille() == 3, "tete D1");
        exiger(l.retirer("D1") && l.retirer("D2") && l.taille() == 1, "ordre D1, D2");
    });

    v.cas("ERREUR : doublon et identifiant invalide refuses sans effet", [] {
        ListeAttente l;
        l.ajouter("D1");
        exigerErreur<ErreurResidence>([&] { l.ajouter("D1"); }, "doublon");
        exigerErreur<ErreurResidence>([&] { l.ajouter(""); }, "identifiant vide");
        exiger(l.taille() == 1, "taille inchangee");
    });

    v.cas("retirer : renvoie vrai si present, faux sinon", [] {
        ListeAttente l;
        l.ajouter("D1");
        exiger(l.retirer("D1") && !l.retirer("D1") && l.vide(), "retrait");
    });

    v.cas("la liste suit le classement de la politique apres attribution", [] {
        GestionResidence g;
        g.ajouterResidence(Residence{"R1", "Residence Centrale", "Niamey"});
        g.ajouterBatiment("R1", Batiment{"B1", "Bloc A"});
        g.ajouterChambre("B1", Chambre{"101", TypeChambre::Simple});
        g.ajouterDemande(DemandeLogement{"D1", "M1", 10.0, SituationSociale::Favorable, 10.0});
        g.ajouterDemande(DemandeLogement{"D2", "M2", 400.0, SituationSociale::TresDifficile, 10.0});
        g.ajouterDemande(DemandeLogement{"D3", "M3", 200.0, SituationSociale::Difficile, 10.0});
        g.attribuer(*creerPolitique("sociale"), dateDepuisTexte("2026-10-01"));
        exiger(g.trouverDemande("D2")->statut() == StatutDemande::Attribuee, "D2 la plus prioritaire servie");
        exiger(g.listeAttente().ids() == std::vector<std::string>{"D3", "D1"}, "attente : D3 puis D1");
    });

    v.cas("annuler une demande en attente la retire de la liste", [] {
        GestionResidence g;
        g.ajouterDemande(DemandeLogement{"D1", "M1", 10.0, SituationSociale::Moyenne, 10.0});
        g.attribuer(*creerPolitique("sociale"), dateDepuisTexte("2026-10-01"));  // aucune chambre
        exiger(g.listeAttente().contient("D1"), "D1 en attente");
        g.annulerDemande("D1");
        exiger(g.listeAttente().vide() && g.trouverDemande("D1")->statut() == StatutDemande::Annulee, "annulee");
    });

    v.cas("ERREUR : demande annulee ne revient pas en arriere", [] {
        GestionResidence g;
        g.ajouterDemande(DemandeLogement{"D1", "M1", 10.0, SituationSociale::Moyenne, 10.0});
        g.annulerDemande("D1");
        exigerErreur<ErreurResidence>([&] { g.annulerDemande("D1"); }, "deja annulee");
    });

    return v.bilan();
}
