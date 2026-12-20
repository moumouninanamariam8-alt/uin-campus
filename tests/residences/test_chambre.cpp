#include <iostream>
#include <string>
#include <string_view>
#include "uincampus/residences/Chambre.h"
#include "uincampus/residences/ErreurResidence.h"
using namespace uin::residences;
// autorisé ici : c'est un .cpp, pas un .h
int main() {
int echecs = 0;
auto verifier = [&echecs](std::string_view nom, bool condition) {
std::cout << (condition ? "[OK]" : "[ECHEC] ") << nom << '\n';
if (!condition) { ++echecs; }
};
// Vérifie qu'une action lance bien une ErreurResidence
auto attendreErreur = [&verifier](std::string_view nom, auto&& action) {
bool lancee = false;
try { action(); } catch (const ErreurResidence&) { lancee = true; }
verifier(nom, lancee);
};
// Cas 1 : chambre simple valide
Chambre simple{"A101", TypeChambre::Simple};
verifier("simple : capacité 1 et vide", simple.capacite() == 1 && simple.estVide());
// Cas 2 : TEST DU SUJET, chambre double à moitié occupée
Chambre dbl{"B201", TypeChambre::Double};
dbl.ajouterOccupant("M001");
verifier("double à moitié occupée",
dbl.estDemiOccupee() && dbl.placesLibres() == 1 && dbl.peutAccueillir());
// Cas 3 : la chambre devient pleine
dbl.ajouterOccupant("M002");
verifier("double pleine", dbl.estPleine() && !dbl.peutAccueillir());
// Cas 4 : ERREUR, troisième occupant refusé (et rien n'a changé)
attendreErreur("erreur : chambre pleine", [&] { dbl.ajouterOccupant("M003"); });
verifier("toujours 2 occupants après refus", dbl.nombreOccupants() == 2);
// Cas 5 : ERREUR, numéro vide
attendreErreur("erreur : numéro vide", [] { Chambre c{"", TypeChambre::Simple}; });
// Cas 6 : ERREUR, retirer quelqu'un qui n'habite pas là
attendreErreur("erreur : retrait d'un inconnu", [&] { dbl.retirerOccupant("M999"); });
// Cas 7 : sortie puis nouvelle arrivée (base de la réattribution)
dbl.retirerOccupant("M001");
dbl.ajouterOccupant("M004");
verifier("sortie puis réattribution", dbl.estOccupeePar("M004") && !dbl.estOccupeePar("M001"));
// Cas 8 : ERREUR, maintenance refusée s'il reste des occupants
attendreErreur("erreur : maintenance avec occupants", [&] { dbl.mettreEnMaintenance(); });
// Cas 9 : ERREUR, doublon de matricule
attendreErreur("erreur : matricule en double", [&] { dbl.ajouterOccupant("M004"); });
std::cout << (echecs == 0 ? "Tout est bon.\n" : "Il y a des échecs.\n");
return echecs == 0 ? 0 : 1;
}

