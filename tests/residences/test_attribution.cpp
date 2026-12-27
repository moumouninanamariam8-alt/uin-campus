#include "uincampus/residences/GestionResidence.hpp"
#include "verif.hpp"

using namespace uin::residences;
using verif::exiger;
using verif::exigerErreur;

namespace {

GestionResidence installation(int chambresSimples) {
    GestionResidence g;
    g.ajouterResidence(Residence{"R1", "Residence Centrale", "Niamey"});
    g.ajouterBatiment("R1", Batiment{"B1", "Bloc A"});
    for (int i = 1; i <= chambresSimples; ++i) {
        g.ajouterChambre("B1", Chambre{"10" + std::to_string(i), TypeChambre::Simple});
    }
    return g;
}

const Date kJour = dateDepuisTexte("2026-10-01");

}  // namespace

int main() {
    verif::Verification v;

    v.cas("politique : scores dans [0 ; 100] pour toutes les politiques", [] {
        const DemandeLogement d{"D1", "M1", 250.0, SituationSociale::Difficile, 14.0};
        for (const char* nom : {"sociale", "equilibree", "merite", "merite_strict"}) {
            const double s = creerPolitique(nom)->score(d);
            exiger(s >= 0.0 && s <= 100.0, "score hors limites");
        }
    });

    v.cas("egalite de score departagee de facon deterministe (par identifiant)", [] {
        auto g = installation(1);
        g.ajouterDemande(DemandeLogement{"D2", "M2", 100.0, SituationSociale::Moyenne, 12.0});
        g.ajouterDemande(DemandeLogement{"D1", "M1", 100.0, SituationSociale::Moyenne, 12.0});
        const auto politique = creerPolitique("equilibree");
        const auto classees = g.classer(*politique);
        exiger(classees.size() == 2 && classees[0]->id() == "D1", "D1 doit passer avant D2");
        const auto attributions = g.attribuer(*politique, kJour);
        exiger(attributions.size() == 1 && attributions[0].matricule() == "M1", "M1 obtient l'unique chambre");
    });

    v.cas("deux politiques classent differemment les memes demandes", [] {
        auto g = installation(2);
        g.ajouterDemande(DemandeLogement{"D1", "M1", 400.0, SituationSociale::TresDifficile, 8.0});
        g.ajouterDemande(DemandeLogement{"D2", "M2", 5.0, SituationSociale::Favorable, 19.0});
        exiger(g.classer(*creerPolitique("sociale")).front()->id() == "D1", "sociale : D1");
        exiger(g.classer(*creerPolitique("merite_strict")).front()->id() == "D2", "merite : D2");
    });

    v.cas("ERREUR : attribution impossible (plus de chambres) -> liste d'attente", [] {
        auto g = installation(1);
        g.ajouterDemande(DemandeLogement{"D1", "M1", 300.0, SituationSociale::Difficile, 15.0});
        g.ajouterDemande(DemandeLogement{"D2", "M2", 10.0, SituationSociale::Favorable, 10.0});
        const auto attributions = g.attribuer(*creerPolitique("sociale"), kJour);
        exiger(attributions.size() == 1, "une seule attribution");
        exiger(g.trouverDemande("D2")->statut() == StatutDemande::ListeAttente, "D2 en attente");
        exiger(g.listeAttente().contient("D2"), "D2 dans la liste");
    });

    v.cas("ERREUR : matricule inconnu du socle refuse", [] {
        GestionResidence g{[](const std::string& m) { return m == "M1"; }};
        exigerErreur<ErreurResidence>(
            [&] { g.ajouterDemande(DemandeLogement{"D9", "INCONNU", 10.0, SituationSociale::Moyenne, 10.0}); },
            "matricule inconnu");
        g.ajouterDemande(DemandeLogement{"D1", "M1", 10.0, SituationSociale::Moyenne, 10.0});
    });

    v.cas("ERREUR : donnees de demande invalides refusees", [] {
        exigerErreur<ErreurResidence>([] { DemandeLogement d{"D1", "M1", 10.0, SituationSociale::Moyenne, 25.0}; }, "moyenne 25");
        exigerErreur<ErreurResidence>([] { DemandeLogement d{"D1", "M1", -1.0, SituationSociale::Moyenne, 10.0}; }, "distance < 0");
    });

    v.cas("ajouterDemandes : tout ou rien (un doublon annule tout le lot)", [] {
        auto g = installation(1);
        g.ajouterDemande(DemandeLogement{"D1", "M1", 10.0, SituationSociale::Moyenne, 10.0});
        std::vector<DemandeLogement> lot;
        lot.emplace_back("D2", "M2", 10.0, SituationSociale::Moyenne, 10.0);
        lot.emplace_back("D1", "M3", 10.0, SituationSociale::Moyenne, 10.0);  // id deja pris
        exigerErreur<ErreurResidence>([&] { g.ajouterDemandes(std::move(lot)); }, "doublon");
        exiger(g.demandes().size() == 1, "aucune demande ajoutee");
    });

    v.cas("chambre double : deux etudiants servis dans la meme chambre", [] {
        GestionResidence g;
        g.ajouterResidence(Residence{"R1", "Residence Centrale", "Niamey"});
        g.ajouterBatiment("R1", Batiment{"B1", "Bloc A"});
        g.ajouterChambre("B1", Chambre{"201", TypeChambre::Double});
        g.ajouterDemande(DemandeLogement{"D1", "M1", 10.0, SituationSociale::Moyenne, 10.0});
        g.ajouterDemande(DemandeLogement{"D2", "M2", 20.0, SituationSociale::Moyenne, 10.0});
        const auto attributions = g.attribuer(*creerPolitique("equilibree"), kJour);
        exiger(attributions.size() == 2 && g.trouverChambre("B1", "201")->placesLibres() == 0, "double remplie");
    });

    return v.bilan();
}
