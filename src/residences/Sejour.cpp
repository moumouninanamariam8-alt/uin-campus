#include "uincampus/residences/Sejour.hpp"
#include <utility>
#include "uincampus/residences/ErreurResidence.hpp"
#include "uincampus/residences/Validation.hpp"
namespace uin::residences {
Sejour::Sejour(std::string matricule, EmplacementChambre emplacement, Date dateEntree)
: matricule_{std::move(matricule)},
emplacement_{std::move(emplacement)},
dateEntree_{dateEntree} {
if (estVideOuBlanc(matricule_)) {
throw ErreurResidence{"Séjour : le matricule ne peut pas être vide."};
}
if (estVideOuBlanc(emplacement_.codeBatiment) || estVideOuBlanc(emplacement_.numeroChambre)) {
throw ErreurResidence{"Séjour de " + matricule_
+ " : le bâtiment et le numéro de chambre sont obligatoires."};
}
if (!dateEntree_.ok()) {
throw ErreurResidence{"Séjour de " + matricule_ + " : la date d'entrée est invalide."};
}
}
bool Sejour::estActifLe(const Date& jour) const noexcept {
return jour >= dateEntree_ && (!dateSortie_.has_value() || jour <= *dateSortie_);
}
long Sejour::dureeEnJours(const Date& aujourdhui) const {
const Date fin = dateSortie_.value_or(aujourdhui);
if (!fin.ok() || fin < dateEntree_) {
throw ErreurResidence{"Séjour de " + matricule_
+ " : impossible de calculer la durée (date de fin invalide ou "
"avant l'entrée)."};
}
return joursEntre(dateEntree_, fin);
}
void Sejour::terminer(const Date& dateSortie) {
if (dateSortie_.has_value()) {
throw ErreurResidence{"Séjour de " + matricule_ + " : il est déjà terminé."};
}
if (!dateSortie.ok()) {
throw ErreurResidence{"Séjour de " + matricule_ + " : la date de sortie est invalide."};
}
if (dateSortie < dateEntree_) {
throw ErreurResidence{"Séjour de " + matricule_ + " : la sortie ("+ dateVersTexte(dateSortie) + ") est avant l'entrée ("+ dateVersTexte(dateEntree_) + ")."};
}
dateSortie_ = dateSortie;
}
Sejour enregistrerEntree(Residence& residence, std::string matricule,
const EmplacementChambre& emplacement, const Date& dateEntree) {
// 1. On crée le séjour d'abord : s'il est invalide, rien n'a été modifié.
Sejour sejour{std::move(matricule), emplacement, dateEntree};
// 2. Un étudiant n'habite qu'une chambre à la fois.
if (const auto actuel = residence.localiserOccupant(sejour.matricule())) {
throw ErreurResidence{"Séjour : " + sejour.matricule() + " habite déjà la chambre "
+ actuel->numeroChambre + " du bâtiment " + actuel->codeBatiment
+ "."};
}
// 3. Seule étape qui modifie quelque chose. Si elle lance, rien n'a changé.
residence.chambre(emplacement.codeBatiment, emplacement.numeroChambre)
.ajouterOccupant(sejour.matricule());
return sejour;
}
void enregistrerSortie(Residence& residence, Sejour& sejour, const Date& dateSortie) {
// 1. On essaie d'abord sur une copie : si ça lance, rien n'a été modifié.
Sejour copie = sejour;
copie.terminer(dateSortie);
// 2. On libère la chambre. Si ça lance, rien n'a changé non plus.
const EmplacementChambre& lieu = sejour.emplacement();
residence.chambre(lieu.codeBatiment, lieu.numeroChambre).retirerOccupant(sejour.matricule());
// 3. Tout a réussi : on remplace le séjour par la copie terminée.
sejour = std::move(copie);
}
}
// namespace uin::residences
