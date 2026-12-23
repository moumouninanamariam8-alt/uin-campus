#include "uincampus/residences/EtatDesLieux.hpp"
#include <algorithm>
#include <iterator>
#include <utility>
#include "uincampus/residences/ErreurResidence.hpp"
#include "uincampus/residences/Validation.hpp"
namespace uin::residences {
std::string_view texte(TypeEtatDesLieux type) noexcept {
return type == TypeEtatDesLieux::Entree ? "entrée" : "sortie";
}
std::string_view texte(EtatElement etat) noexcept {
switch (etat) {
case EtatElement::Bon:
return "bon";
case EtatElement::Usage:
return "usé";
case EtatElement::Degrade:
return "dégradé";
}
return "inconnu"; // jamais atteint, mais le compilateur le demande
}
EtatDesLieux::EtatDesLieux(std::string matricule, EmplacementChambre emplacement,
TypeEtatDesLieux type, Date date)
: matricule_{std::move(matricule)},
emplacement_{std::move(emplacement)},
type_{type},
date_{date} {
if (estVideOuBlanc(matricule_)) {
throw ErreurResidence{"État des lieux : le matricule ne peut pas être vide."};
}
if (estVideOuBlanc(emplacement_.codeBatiment) || estVideOuBlanc(emplacement_.numeroChambre)) {
throw ErreurResidence{"État des lieux de " + matricule_
+ " : le bâtiment et le numéro de chambre sont obligatoires."};
}
if (!date_.ok()) {
throw ErreurResidence{"État des lieux de " + matricule_ + " : la date est invalide."};
}
}
void EtatDesLieux::ajouterObservation(Observation observation) {
if (estVideOuBlanc(observation.element)) {
throw ErreurResidence{"État des lieux de " + matricule_
+ " : le nom de l'élément ne peut pas être vide."};
}
if (etatDe(observation.element).has_value()) {
throw ErreurResidence{"État des lieux de " + matricule_ + " : l'élément « "
+ observation.element + " » est déjà constaté."};
}
observations_.push_back(std::move(observation));
}
std::optional<EtatElement> EtatDesLieux::etatDe(std::string_view element) const noexcept {
const auto it = std::ranges::find_if(
observations_, [element](const Observation& o) { return o.element == element; });
if (it == observations_.end()) {
return std::nullopt;
}
return it->etat;
}
std::vector<std::string> EtatDesLieux::elementsDegrades() const {
std::vector<Observation> degradees;
std::ranges::copy_if(observations_, std::back_inserter(degradees),
[](const Observation& o) { return o.etat == EtatElement::Degrade; });
std::vector<std::string> noms;
std::ranges::transform(degradees, std::back_inserter(noms), &Observation::element);
return noms;
}
std::size_t EtatDesLieux::nombreElementsDegrades() const noexcept {
return static_cast<std::size_t>(std::ranges::count_if(
observations_, [](const Observation& o) { return o.etat == EtatElement::Degrade; }));
}
EtatDesLieux etatDesLieuxEntree(const Sejour& sejour) {
return EtatDesLieux{sejour.matricule(), sejour.emplacement(), TypeEtatDesLieux::Entree,
sejour.dateEntree()};
}
EtatDesLieux etatDesLieuxSortie(const Sejour& sejour) {
if (sejour.estEnCours()) {
throw ErreurResidence{"État des lieux de " + sejour.matricule()
+ " : le séjour est encore en cours, pas de fiche de sortie."};
}
return EtatDesLieux{sejour.matricule(), sejour.emplacement(), TypeEtatDesLieux::Sortie,
*sejour.dateSortie()};
}
std::vector<std::string> elementsDeteriores(const EtatDesLieux& entree, const EtatDesLieux& sortie) {
if (entree.type() != TypeEtatDesLieux::Entree || sortie.type() != TypeEtatDesLieux::Sortie) {
throw ErreurResidence{"États des lieux : il faut comparer une fiche d'entrée "
"et une fiche de sortie."};
}
if (entree.matricule() != sortie.matricule() || entree.emplacement() != sortie.emplacement()) {
throw ErreurResidence{"États des lieux : les deux fiches ne concernent pas "
"le même étudiant dans la même chambre."};
}
if (sortie.date() < entree.date()) {
throw ErreurResidence{"États des lieux de " + entree.matricule()
+ " : la fiche de sortie est datée avant la fiche d'entrée."};
}
// Un élément est « détérioré » s'il était constaté à l'entrée et que son état est pire.
const auto estPire = [&entree](const Observation& apres) {
const auto avant = entree.etatDe(apres.element);
return avant.has_value() && apres.etat > *avant;
};
std::vector<Observation> pires;
std::ranges::copy_if(sortie.observations(), std::back_inserter(pires), estPire);
std::vector<std::string> noms;
std::ranges::transform(pires, std::back_inserter(noms), &Observation::element);
return noms;
}
}
// namespace uin::residences
