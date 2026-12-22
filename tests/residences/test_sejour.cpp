#include <iostream>
#include <string>
#include <string_view>
#include <utility>
#include "uincampus/residences/Date.h"
#include "uincampus/residences/ErreurResidence.h"
#include "uincampus/residences/Residence.h"
#include "uincampus/residences/Sejour.h"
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
// ---------- Les dates ----------
const Date d1 = creerDate(2026, 12, 20);
verifier("date vers texte : 2026-12-20", dateVersTexte(d1) == "2026-12-20");
verifier("texte vers date : aller-retour", texteVersDate("2026-12-20") == d1);
verifier("texte refusé : 30 février", !texteVersDate("2026-02-30").has_value());
verifier("texte refusé : des lettres", !texteVersDate("abcd-ef-gh").has_value());
verifier("5 jours entre le 20 et le 25 décembre", joursEntre(d1, creerDate(2026, 12, 25)) == 5);
verifier("année bissextile : du 28 février au 1er mars 2028 = 2 jours",
joursEntre(creerDate(2028, 2, 28), creerDate(2028, 3, 1)) == 2);
attendreErreur("erreur : date inexistante (30 février)",
[] { static_cast<void>(creerDate(2026, 2, 30)); });
// ---------- Un séjour seul ----------
Sejour s{"M001", EmplacementChambre{"A", "102"}, d1};
verifier("séjour neuf : en cours", s.estEnCours() && !s.dateSortie().has_value());
verifier("actif le jour d'entrée, pas la veille",
s.estActifLe(d1) && !s.estActifLe(creerDate(2026, 12, 19)));
verifier("durée : 3 jours au 23 décembre", s.dureeEnJours(creerDate(2026, 12, 23)) == 3);
s.terminer(creerDate(2026, 12, 25));
verifier("séjour terminé : durée fixe de 5 jours",
!s.estEnCours() && s.dureeEnJours(creerDate(2027, 1, 1)) == 5);
verifier("actif le jour de sortie, plus le lendemain",
s.estActifLe(creerDate(2026, 12, 25)) && !s.estActifLe(creerDate(2026, 12, 26)));
attendreErreur("erreur : terminer un séjour déjà terminé",
[&] { s.terminer(creerDate(2026, 12, 30)); });
attendreErreur("erreur : sortie avant l'entrée", [&] {
Sejour t{"M002", EmplacementChambre{"A", "101"}, d1};
t.terminer(creerDate(2026, 12, 19));
});
attendreErreur("erreur : matricule vide",
[&] { Sejour t{" ", EmplacementChambre{"A", "101"}, d1}; });
attendreErreur("erreur : date d'entrée invalide",
[] { Sejour t{"M003", EmplacementChambre{"A", "101"}, Date{}}; });
// ---------- Entrées et sorties dans une résidence ----------
Residence r{"R1", "Résidence Fatima"};
Batiment a{"A", "Bâtiment A"};
a.ajouterChambre(Chambre{"101", TypeChambre::Simple});
a.ajouterChambre(Chambre{"102", TypeChambre::Double});
r.ajouterBatiment(std::move(a));
const EmplacementChambre c101{"A", "101"};
const EmplacementChambre c102{"A", "102"};
const Date jour1 = creerDate(2026, 12, 21);
// TEST DU SUJET : chambre double à moitié occupée
Sejour s1 = enregistrerEntree(r, "M101", c102, jour1);
verifier("entrée : double à moitié occupée",
r.chambre("A", "102").estDemiOccupee() && r.chambre("A", "102").estOccupeePar("M101"));
attendreErreur("erreur : étudiant déjà logé dans une autre chambre",
[&] { static_cast<void>(enregistrerEntree(r, "M101", c101, jour1)); });
verifier("refus sans effet : la 101 est restée vide", r.chambre("A", "101").estVide());
Sejour s2 = enregistrerEntree(r, "M102", c102, jour1);
attendreErreur("erreur : chambre pleine",
[&] { static_cast<void>(enregistrerEntree(r, "M103", c102, jour1)); });
verifier("refus sans effet : toujours 2 occupants dans la 102",
r.chambre("A", "102").nombreOccupants() == 2);
attendreErreur("erreur : chambre inconnue", [&] {
static_cast<void>(enregistrerEntree(r, "M104", EmplacementChambre{"A", "999"}, jour1));
});
// TEST DU SUJET : attribution impossible, plus de chambre
Sejour s3 = enregistrerEntree(r, "M103", c101, jour1);
verifier("plus aucune chambre disponible",
!r.premiereChambrePouvantAccueillir().has_value() && s3.estEnCours());
// TEST DU SUJET : sortie puis réattribution
enregistrerSortie(r, s1, creerDate(2027, 1, 10));
verifier("après la sortie : séjour terminé et place libérée",
!s1.estEnCours() && !r.chambre("A", "102").estOccupeePar("M101")
&& r.premiereChambrePouvantAccueillir() == c102);
Sejour s4 = enregistrerEntree(r, "M104", c102, creerDate(2027, 1, 11));
verifier("réattribution : M104 loge dans la 102",
r.chambre("A", "102").estOccupeePar("M104") && s4.estEnCours());
attendreErreur("erreur : deuxième sortie du même séjour",
[&] { enregistrerSortie(r, s1, creerDate(2027, 1, 12)); });
attendreErreur("erreur : sortie avant l'entrée",
[&] { enregistrerSortie(r, s2, creerDate(2026, 12, 1)); });
verifier("refus sans effet : M102 est toujours logé, son séjour toujours en cours",
s2.estEnCours() && r.chambre("A", "102").estOccupeePar("M102"));
std::cout << (echecs == 0 ? "Tout est bon.\n" : "Il y a des échecs.\n");
return echecs == 0 ? 0 : 1;
}
