#include <iostream>
#include <string>
#include <string_view>
#include "uincampus/residences/Batiment.h"
#include "uincampus/residences/ErreurResidence.h"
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
Batiment b{"B1", "Bâtiment Nord"};
verifier("bâtiment neuf : 0 chambre", b.nombreChambres() == 0);
verifier("aucune chambre à proposer quand il n'y en a pas",
!b.premiereChambrePouvantAccueillir().has_value());
b.ajouterChambre(Chambre{"101", TypeChambre::Simple});
b.ajouterChambre(Chambre{"102", TypeChambre::Double});
verifier("capacité 3 et 3 places disponibles",
b.capaciteTotale() == 3 && b.placesDisponibles() == 3);
// TEST DU SUJET : chambre double à moitié occupée
b.chambre("102").ajouterOccupant("M001");
verifier("double à moitié occupée",
b.chambre("102").estDemiOccupee() && b.placesDisponibles() == 2);
verifier("première chambre à proposer : 101",
b.premiereChambrePouvantAccueillir().value_or("") == "101");
b.chambre("101").ajouterOccupant("M002");
verifier("101 pleine : on propose la 102",
b.premiereChambrePouvantAccueillir().value_or("") == "102");
// TEST DU SUJET : plus aucune chambre disponible
b.chambre("102").ajouterOccupant("M003");
verifier("attribution impossible : plus de chambre",
!b.premiereChambrePouvantAccueillir().has_value()
&& b.placesDisponibles() == 0 && b.nombreOccupants() == 3);
verifier("M003 habite la 102", b.numeroChambreDe("M003").value_or("") == "102");
verifier("M999 n'habite nulle part", !b.numeroChambreDe("M999").has_value());
// TEST DU SUJET : sortie puis réattribution
b.chambre("101").retirerOccupant("M002");
verifier("sortie puis réattribution possible",
b.premiereChambrePouvantAccueillir().value_or("") == "101");
// Cas d'erreur
attendreErreur("erreur : numéro de chambre en double",
[&] { b.ajouterChambre(Chambre{"101", TypeChambre::Double}); });
attendreErreur("erreur : chambre inconnue",
[&] { static_cast<void>(b.chambre("999")); });
attendreErreur("erreur : code vide", [] { Batiment x{" ", "Nom"}; });
attendreErreur("erreur : nom vide", [] { Batiment x{"B2", ""}; });
std::cout << (echecs == 0 ? "Tout est bon.\n" : "Il y a des échecs.\n");
return echecs == 0 ? 0 : 1;
}

