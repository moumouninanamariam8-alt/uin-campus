#include "uincampus/residences/Chambre.hpp"
#include <algorithm>
#include <cctype>
#include <utility>
#include "uincampus/residences/ErreurResidence.hpp"
namespace uin::residences {
std::string_view texte(TypeChambre type) noexcept {
return type == TypeChambre::Simple ? "simple" : "double";
}
std::string_view texte(EtatChambre etat) noexcept {
return etat == EtatChambre::Disponible ? "disponible" : "en maintenance";
}
Chambre::Chambre(std::string numero, TypeChambre type)
: numero_{std::move(numero)}, type_{type} {
// all_of est vrai aussi pour un texte vide : on refuse « vide » et « que des espaces »
const bool numeroVide = std::ranges::all_of(numero_, [](unsigned char c) { return std::isspace(c) != 0; });
if (numeroVide || numero_.find(';') != std::string::npos) {
throw ErreurResidence{"Chambre : le numéro est invalide."};
}
}
Chambre::Chambre(std::string numero, TypeChambre type, EtatChambre etat, int occupants)
: Chambre(std::move(numero), type) {
if (occupants < 0 || static_cast<std::size_t>(occupants) > capacite()
|| (etat == EtatChambre::EnMaintenance && occupants != 0)) {
throw ErreurResidence{"Chambre " + numero_ + " : nombre d'occupants invalide."};
}
etat_ = etat;
anonymes_ = static_cast<std::size_t>(occupants);
}
void Chambre::occuper() {
if (!peutAccueillir()) {
throw ErreurResidence{"Chambre " + numero_ + " : aucune place disponible."};
}
++anonymes_;
}
void Chambre::liberer() {
if (anonymes_ > 0) {
--anonymes_;
} else if (!occupants_.empty()) {
occupants_.pop_back();
} else {
throw ErreurResidence{"Chambre " + numero_ + " : déjà vide."};
}
}
std::size_t Chambre::capacite() const noexcept {
return type_ == TypeChambre::Simple ? 1 : 2;
}
std::size_t Chambre::placesLibres() const noexcept {
return capacite() - nombreOccupants(); // jamais négatif grâce à l'invariant
}
bool Chambre::estPleine() const noexcept { return placesLibres() == 0; }
bool Chambre::estDemiOccupee() const noexcept {
return !estVide() && !estPleine();
}
bool Chambre::estOccupeePar(std::string_view matricule) const noexcept {
return std::ranges::find(occupants_, matricule) != occupants_.end();
}
bool Chambre::peutAccueillir() const noexcept {
return etat_ == EtatChambre::Disponible && !estPleine();
}
void Chambre::ajouterOccupant(std::string_view matricule) {
const std::string mat{matricule};
if (mat.empty()) {
throw ErreurResidence{"Chambre " + numero_ + " : le matricule est vide."};
}
if (etat_ == EtatChambre::EnMaintenance) {
throw ErreurResidence{"Chambre " + numero_ + " : en maintenance, impossible d'y loger "
+ mat + "."};
}
if (estOccupeePar(matricule)) {
throw ErreurResidence{"Chambre " + numero_ + " : " + mat + " y habite déjà."};
}
if (estPleine()) {
throw ErreurResidence{"Chambre " + numero_ + " : la chambre est pleine."};
}
occupants_.push_back(mat);
}
void Chambre::retirerOccupant(std::string_view matricule) {
// std::erase supprime les éléments égaux et dit combien il en a supprimé
if (std::erase(occupants_, matricule) == 0) {
const std::string message = "Chambre" + numero_ + " :" + std::string{matricule};
throw ErreurResidence{message + "n'y habite pas."};
}
}
void Chambre::mettreEnMaintenance() {
if (!estVide()) {
throw ErreurResidence{"Chambre " + numero_ + " : il reste des occupants, maintenance impossible."};
}
etat_ = EtatChambre::EnMaintenance;
}
void Chambre::remettreEnService() noexcept { etat_ = EtatChambre::Disponible; }
}
// namespace uin::residences
