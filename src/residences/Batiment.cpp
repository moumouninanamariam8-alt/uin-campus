#include "uincampus/residences/Batiment.hpp"
#include <algorithm>
#include <numeric>
#include <utility>
#include "uincampus/residences/ErreurResidence.hpp"
#include "uincampus/residences/Validation.hpp"
namespace uin::residences {
Batiment::Batiment(std::string code, std::string nom)
: code_{std::move(code)}, nom_{std::move(nom)} {
if (estVideOuBlanc(code_)) {
throw ErreurResidence{"Bâtiment : le code ne peut pas être vide."};
}
if (estVideOuBlanc(nom_)) {
throw ErreurResidence{"Bâtiment " + code_ + " : le nom ne peut pas être vide."};
}
}
bool Batiment::contientChambre(std::string_view numero) const noexcept {
return std::ranges::any_of(
chambres_, [numero](const Chambre& c) { return c.numero() == numero; });
}
void Batiment::ajouterChambre(Chambre chambre) {
if (contientChambre(chambre.numero())) {
throw ErreurResidence{"Bâtiment " + code_ + " : la chambre " + chambre.numero()
+ " existe déjà."};
}
chambres_.push_back(std::move(chambre));
}
Chambre& Batiment::chambre(std::string_view numero) {
const auto it = std::ranges::find_if(
chambres_, [numero](const Chambre& c) { return c.numero() == numero; });
if (it == chambres_.end()) {
throw ErreurResidence{"Bâtiment " + code_ + " : la chambre " + std::string{numero}
+ " n'existe pas."};
}
return *it;
}
const Chambre& Batiment::chambre(std::string_view numero) const {
const auto it = std::ranges::find_if(
chambres_, [numero](const Chambre& c) { return c.numero() == numero; });
if (it == chambres_.end()) {
throw ErreurResidence{"Bâtiment " + code_ + " : la chambre " + std::string{numero}
+ " n'existe pas."};
}
return *it;
}
std::optional<std::string> Batiment::premiereChambrePouvantAccueillir() const {
const auto it = std::ranges::find_if(
chambres_, [](const Chambre& c) { return c.peutAccueillir(); });
if (it == chambres_.end()) {
return std::nullopt; // « rien »
}
return it->numero();
}
std::optional<std::string> Batiment::numeroChambreDe(std::string_view matricule) const {
const auto it = std::ranges::find_if(
chambres_, [matricule](const Chambre& c) { return c.estOccupeePar(matricule); });
if (it == chambres_.end()) {
return std::nullopt;
}
return it->numero();
}
std::size_t Batiment::capaciteTotale() const noexcept {
return std::accumulate(
chambres_.begin(), chambres_.end(), std::size_t{0},
[](std::size_t total, const Chambre& c) { return total + c.capacite(); });
}
std::size_t Batiment::nombreOccupants() const noexcept {
return std::accumulate(
chambres_.begin(), chambres_.end(), std::size_t{0},
[](std::size_t total, const Chambre& c) { return total + c.nombreOccupants(); });
}
std::size_t Batiment::placesDisponibles() const noexcept {
return std::accumulate(
chambres_.begin(), chambres_.end(), std::size_t{0},
[](std::size_t total, const Chambre& c) {
return total + (c.peutAccueillir() ? c.placesLibres() : std::size_t{0});
});
}
}
// namespace uin::residences
