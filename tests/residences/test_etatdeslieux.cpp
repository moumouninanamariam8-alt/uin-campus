#include <iostream>
#include <string>
#include <string_view>
#include <utility>
#include "uincampus/residences/Date.h"
#include "uincampus/residences/ErreurResidence.h"
#include "uincampus/residences/EtatDesLieux.h"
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
// Une résidence avec une chambre, et un étudiant qui y entre.
Residence r{"R1", "Résidence Fatima"};
Batiment a{"A", "Bâtiment A"};
a.ajouterChambre(Chambre{"101", TypeChambre::Simple});
r.ajouterBatiment(std::move(a));
const EmplacementChambre c101{"A", "101"};
const Date dateEntree = creerDate(2026, 10, 1);
const Date dateSortie = creerDate(2027, 6, 30);
Sejour s = enregistrerEntree(r, "M201", c101, dateEntree);
// ---------- La fiche d'entrée ----------
EtatDesLieux entree = etatDesLieuxEntree(s);
verifier("fiche d'entrée : type, matricule, chambre et date repris du séjour",
entree.type() == TypeEtatDesLieux::Entree && entree.matricule() == "M201"
&& entree.emplacement() == c101 && entree.date() == dateEntree);
entree.ajouterObservation(Observation{"Lit", EtatElement::Bon, ""});
entree.ajouterObservation(Observation{"Fenêtre", EtatElement::Usage, "vitre rayée"});
entree.ajouterObservation(Observation{"Porte", EtatElement::Bon, ""});
verifier("3 observations enregistrées", entree.observations().size() == 3);
verifier("état du lit : bon", entree.etatDe("Lit") == EtatElement::Bon);
verifier("élément jamais constaté : rien", !entree.etatDe("Armoire").has_value());
attendreErreur("erreur : élément déjà constaté", [&] {
entree.ajouterObservation(Observation{"Lit", EtatElement::Usage, ""});
});
attendreErreur("erreur : nom d'élément vide", [&] {
entree.ajouterObservation(Observation{" ", EtatElement::Bon, ""});
});
verifier("refus sans effet : toujours 3 observations, lit inchangé",
entree.observations().size() == 3 && entree.etatDe("Lit") == EtatElement::Bon);
attendreErreur("erreur : pas de fiche de sortie pour un séjour en cours",
[&] { static_cast<void>(etatDesLieuxSortie(s)); });
attendreErreur("erreur : matricule vide",
[&] { EtatDesLieux x{" ", c101, TypeEtatDesLieux::Entree, dateEntree}; });
attendreErreur("erreur : date invalide",
[&] { EtatDesLieux x{"M201", c101, TypeEtatDesLieux::Entree, Date{}}; });
// ---------- La fiche de sortie et la comparaison ----------
enregistrerSortie(r, s, dateSortie);
EtatDesLieux sortie = etatDesLieuxSortie(s);
verifier("fiche de sortie : type et date repris du séjour",
sortie.type() == TypeEtatDesLieux::Sortie && sortie.date() == dateSortie);
sortie.ajouterObservation(Observation{"Lit", EtatElement::Degrade, "ressorts cassés"});
sortie.ajouterObservation(Observation{"Fenêtre", EtatElement::Usage, ""});
sortie.ajouterObservation(Observation{"Porte", EtatElement::Usage, ""});
sortie.ajouterObservation(Observation{"Armoire", EtatElement::Degrade, "porte arrachée"});
const auto abimes = elementsDeteriores(entree, sortie);
verifier("détériorés : le lit et la porte (pas la fenêtre, ni l'armoire jamais constatée)",
abimes.size() == 2 && abimes[0] == "Lit" && abimes[1] == "Porte");
verifier("à la sortie : 2 éléments dégradés (lit et armoire)",
sortie.nombreElementsDegrades() == 2 && sortie.elementsDegrades().size() == 2
&& sortie.elementsDegrades()[0] == "Lit");
EtatDesLieux sortieIdentique = etatDesLieuxSortie(s);
sortieIdentique.ajouterObservation(Observation{"Lit", EtatElement::Bon, ""});
sortieIdentique.ajouterObservation(Observation{"Fenêtre", EtatElement::Usage, ""});
verifier("rien de détérioré quand l'état est le même ou meilleur",
elementsDeteriores(entree, sortieIdentique).empty());
attendreErreur("erreur : comparer deux fiches d'entrée",
[&] { static_cast<void>(elementsDeteriores(entree, entree)); });
attendreErreur("erreur : fiches de deux étudiants différents", [&] {
const EtatDesLieux autre{"M999", c101, TypeEtatDesLieux::Sortie, dateSortie};
static_cast<void>(elementsDeteriores(entree, autre));
});
attendreErreur("erreur : fiche de sortie datée avant l'entrée", [&] {
const EtatDesLieux tot{"M201", c101, TypeEtatDesLieux::Sortie, creerDate(2026, 9, 1)};
static_cast<void>(elementsDeteriores(entree, tot));
});
std::cout << (echecs == 0 ? "Tout est bon.\n" : "Il y a des échecs.\n");
return echecs == 0 ? 0 : 1;
}
