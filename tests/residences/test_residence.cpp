#include <iostream>
#include <string>
#include <string_view>
#include <utility>
#include "uincampus/residences/ErreurResidence.h"
#include "uincampus/residences/Residence.h"
using namespace uin::residences;
// autorisé ici : c'est un .cpp, pas un .h
int main() {
int echecs = 0;
auto verifier = [&echecs](std::string_view nom, bool condition) {
std::cout << (condition ? "[OK]" : "[ECHEC] ") << nom << '\n';
if (!condition) { ++echecs; }
};
auto attendreErreur = [&verifier](std::string_view nom, auto&& action) {
bool lancee = false;
try { action(); } catch (const ErreurResidence&) { lancee = true; }
verifier(nom, lancee);
};
Residence r{"R1", "Résidence Fatima"};
verifier("résidence neuve : aucune chambre à proposer",
!r.premiereChambrePouvantAccueillir().has_value());
// On prépare deux bâtiments, puis on les « donne » à la résidence (std::move).
Batiment a{"A", "Bâtiment A"};
a.ajouterChambre(Chambre{"101", TypeChambre::Simple});
a.ajouterChambre(Chambre{"102", TypeChambre::Double});
Batiment b{"B", "Bâtiment B"};
b.ajouterChambre(Chambre{"201", TypeChambre::Simple});
r.ajouterBatiment(std::move(a));
r.ajouterBatiment(std::move(b));
verifier("3 chambres, capacité 4, 4 places disponibles",
r.nombreChambres() == 3 && r.capaciteTotale() == 4 && r.placesDisponibles() == 4);
// TEST DU SUJET : chambre double à moitié occupée
r.chambre("A", "102").ajouterOccupant("M001");
verifier("double à moitié occupée",
r.chambre("A", "102").estDemiOccupee() && r.placesDisponibles() == 3);
verifier("première chambre à proposer : A/101",
r.premiereChambrePouvantAccueillir() == EmplacementChambre{"A", "101"});
r.chambre("A", "101").ajouterOccupant("M002");
r.chambre("A", "102").ajouterOccupant("M003");
verifier("bâtiment A plein : on propose B/201",
r.premiereChambrePouvantAccueillir() == EmplacementChambre{"B", "201"});
// TEST DU SUJET : attribution impossible, plus aucune chambre
r.chambre("B", "201").ajouterOccupant("M004");
verifier("attribution impossible : plus de chambre",
!r.premiereChambrePouvantAccueillir().has_value()
&& r.placesDisponibles() == 0 && r.nombreOccupants() == 4);
verifier("M004 habite B/201", r.localiserOccupant("M004") == EmplacementChambre{"B", "201"});
verifier("M999 n'habite nulle part", !r.localiserOccupant("M999").has_value());
// TEST DU SUJET : sortie puis réattribution
r.chambre("B", "201").retirerOccupant("M004");
verifier("sortie puis réattribution possible",
r.premiereChambrePouvantAccueillir() == EmplacementChambre{"B", "201"});
// Cas d'erreur
attendreErreur("erreur : code de bâtiment en double", [&] {
Batiment autre{"A", "Autre bâtiment"};
r.ajouterBatiment(std::move(autre));
});
attendreErreur("erreur : bâtiment inconnu", [&] { static_cast<void>(r.batiment("Z")); });
attendreErreur("erreur : chambre inconnue", [&] { static_cast<void>(r.chambre("A", "999")); });
attendreErreur("erreur : code de résidence vide", [] { Residence x{" ", "Nom"}; });
attendreErreur("erreur : nom de résidence vide", [] { Residence x{"R2", ""}; });
std::cout << (echecs == 0 ? "Tout est bon.\n" : "Il y a des échecs.\n");
return echecs == 0 ? 0 : 1;
}
