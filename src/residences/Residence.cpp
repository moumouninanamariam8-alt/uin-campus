#include "uincampus/residences/Residence.hpp"
#include <algorithm>
#include <numeric>
#include <utility>
#include "uincampus/residences/ErreurResidence.hpp"
#include "uincampus/residences/Validation.hpp"
namespace uin::residences {
Residence::Residence(std::string code, std::string nom)
: code_{std::move(code)}, nom_{std::move(nom)} {
if (estVideOuBlanc(code_)) {
throw ErreurResidence{"Résidence : le code ne peut pas être vide."};
}
if (estVideOuBlanc(nom_)) {
throw ErreurResidence{"Résidence " + code_ + " : le nom ne peut pas être vide."};
}
}
bool Residence::contientBatiment(std::string_view code) const noexcept {
return std::ranges::any_of(
batiments_, [code](const Batiment& b) { return b.code() == code; });
}
void Residence::ajouterBatiment(Batiment batiment) {
if (contientBatiment(batiment.code())) {
throw ErreurResidence{"Résidence " + code_ + " : le bâtiment " + batiment.code()
+ " existe déjà."};
}
batiments_.push_back(std::move(batiment));
}
Batiment& Residence::batiment(std::string_view code) {
const auto it = std::ranges::find_if(
batiments_, [code](const Batiment& b) { return b.code() == code; });
if (it == batiments_.end()) {
throw ErreurResidence{"Résidence " + code_ + " : le bâtiment " + std::string{code}
+ " n'existe pas."};
}
return *it;
}
const Batiment& Residence::batiment(std::string_view code) const {
const auto it = std::ranges::find_if(
batiments_, [code](const Batiment& b) { return b.code() == code; });
if (it == batiments_.end()) {
throw ErreurResidence{"Résidence " + code_ + " : le bâtiment " + std::string{code}
+ " n'existe pas."};
}
return *it;
}
Chambre& Residence::chambre(std::string_view codeBatiment, std::string_view numero) {
return batiment(codeBatiment).chambre(numero);
}
const Chambre& Residence::chambre(std::string_view codeBatiment, std::string_view numero) const {
return batiment(codeBatiment).chambre(numero);
}
std::optional<EmplacementChambre> Residence::premiereChambrePouvantAccueillir() const {
const auto it = std::ranges::find_if(batiments_, [](const Batiment& b) {
return b.premiereChambrePouvantAccueillir().has_value();
});
if (it == batiments_.end()) {
return std::nullopt;
}
return EmplacementChambre{it->code(), it->premiereChambrePouvantAccueillir().value()};
}
std::optional<EmplacementChambre> Residence::localiserOccupant(std::string_view matricule) const {
const auto it = std::ranges::find_if(batiments_, [matricule](const Batiment& b) {
return b.numeroChambreDe(matricule).has_value();
});
if (it == batiments_.end()) {
return std::nullopt;
}
return EmplacementChambre{it->code(), it->numeroChambreDe(matricule).value()};
}
std::size_t Residence::nombreChambres() const noexcept {
return std::accumulate(
batiments_.begin(), batiments_.end(), std::size_t{0},
[](std::size_t total, const Batiment& b) { return total + b.nombreChambres(); });
}
std::size_t Residence::capaciteTotale() const noexcept {
return std::accumulate(
batiments_.begin(), batiments_.end(), std::size_t{0},
[](std::size_t total, const Batiment& b) { return total + b.capaciteTotale(); });
}
std::size_t Residence::nombreOccupants() const noexcept {
return std::accumulate(
batiments_.begin(), batiments_.end(), std::size_t{0},
[](std::size_t total, const Batiment& b) { return total + b.nombreOccupants(); });
}
std::size_t Residence::placesDisponibles() const noexcept {
return std::accumulate(
batiments_.begin(), batiments_.end(), std::size_t{0},
[](std::size_t total, const Batiment& b) { return total + b.placesDisponibles(); });
}
}
// namespace uin::residences
