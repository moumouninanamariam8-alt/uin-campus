#include "uincampus/residences/Batiment.hpp"
#include "uincampus/residences/Chambre.hpp"
#include "uincampus/residences/Residence.hpp"
#include "verif.hpp"

using namespace uin::residences;
using verif::exiger;
using verif::exigerErreur;

int main() {
    verif::Verification v;

    v.cas("chambre simple : une place, occupee puis liberee", [] {
        Chambre c{"101", TypeChambre::Simple};
        exiger(c.capacite() == 1 && c.placesLibres() == 1, "capacite simple");
        c.occuper();
        exiger(!c.peutAccueillir(), "complete apres une occupation");
        c.liberer();
        exiger(c.peutAccueillir(), "disponible apres liberation");
    });

    v.cas("chambre double a moitie occupee : encore une place", [] {
        Chambre c{"201", TypeChambre::Double};
        c.occuper();
        exiger(c.placesLibres() == 1 && c.peutAccueillir(), "une place libre");
        c.occuper();
        exiger(c.placesLibres() == 0 && !c.peutAccueillir(), "pleine");
    });

    v.cas("ERREUR : occuper une chambre pleine est refuse sans effet", [] {
        Chambre c{"102", TypeChambre::Simple};
        c.occuper();
        exigerErreur<ErreurResidence>([&] { c.occuper(); }, "chambre complete");
        exiger(c.nombreOccupants() == 1, "occupants inchanges");
    });

    v.cas("ERREUR : numero vide ou contenant ';' refuse", [] {
        exigerErreur<ErreurResidence>([] { Chambre c{"", TypeChambre::Simple}; }, "numero vide");
        exigerErreur<ErreurResidence>([] { Chambre c{"1;2", TypeChambre::Simple}; }, "point-virgule");
    });

    v.cas("ERREUR : chambre en maintenance ne peut pas etre occupee", [] {
        Chambre c{"103", TypeChambre::Simple, EtatChambre::EnMaintenance, 0};
        exigerErreur<ErreurResidence>([&] { c.occuper(); }, "indisponible");
    });

    v.cas("ERREUR : passer en maintenance une chambre occupee est refuse", [] {
        Chambre c{"104", TypeChambre::Simple};
        c.occuper();
        exigerErreur<ErreurResidence>([&] { c.mettreEnMaintenance(); }, "occupee");
    });

    v.cas("limite : occupants = capacite accepte, capacite + 1 refuse", [] {
        Chambre ok{"105", TypeChambre::Double, EtatChambre::Disponible, 2};
        exiger(ok.placesLibres() == 0, "double pleine a la construction");
        exigerErreur<ErreurResidence>(
            [] { Chambre c{"106", TypeChambre::Double, EtatChambre::Disponible, 3}; }, "3 occupants");
    });

    v.cas("batiment et residence : doublons refuses, totaux corrects", [] {
        Residence r{"R1", "Residence Centrale", "Niamey"};
        Batiment b{"B1", "Bloc A"};
        b.ajouterChambre(Chambre{"101", TypeChambre::Simple});
        b.ajouterChambre(Chambre{"102", TypeChambre::Double});
        exigerErreur<ErreurResidence>([&] { b.ajouterChambre(Chambre{"101", TypeChambre::Double}); }, "doublon");
        r.ajouterBatiment(b);
        exigerErreur<ErreurResidence>([&] { r.ajouterBatiment(b); }, "batiment en double");
        exiger(r.nombreChambres() == 2 && r.places() == 3 && r.occupees() == 0, "totaux");
    });

    return v.bilan();
}
