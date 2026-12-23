#pragma once
#include <cstddef>
#include <optional>
#include <string>
#include <string_view>
#include <vector>
#include "uincampus/residences/Batiment.h"
#include "uincampus/residences/Chambre.h"
namespace uin::residences {
// Rôle : indique où se trouve une chambre (quel bâtiment, quel numéro).
// Invariant : aucun, c'est un simple paquet de deux textes, comparable avec ==.
struct EmplacementChambre {
std::string codeBatiment;
std::string numeroChambre;
bool operator==(const EmplacementChambre&) const = default;
};
// Rôle : une résidence universitaire ; elle possède ses bâtiments.
// Invariants :
// - le code et le nom ne sont jamais vides ;
// - deux bâtiments de la résidence n'ont jamais le même code.
class Residence {
public:
Residence(std::string code, std::string nom); // lance ErreurResidence si invalide
[[nodiscard]] const std::string& code() const noexcept { return code_; }
[[nodiscard]] const std::string& nom() const noexcept { return nom_; }
[[nodiscard]] const std::vector<Batiment>& batiments() const noexcept { return batiments_; }
[[nodiscard]] std::size_t nombreBatiments() const noexcept { return batiments_.size(); }
// Lance ErreurResidence si un bâtiment porte déjà ce code.
void ajouterBatiment(Batiment batiment);
[[nodiscard]] bool contientBatiment(std::string_view code) const noexcept;
// Lancent ErreurResidence si le bâtiment (ou la chambre) n'existe pas.
[[nodiscard]] Batiment& batiment(std::string_view code);
[[nodiscard]] const Batiment& batiment(std::string_view code) const;
[[nodiscard]] Chambre& chambre(std::string_view codeBatiment, std::string_view numero);
[[nodiscard]] const Chambre& chambre(std::string_view codeBatiment,
std::string_view numero) const;
// Première chambre de la résidence qui peut accueillir quelqu'un (ou rien).
[[nodiscard]] std::optional<EmplacementChambre> premiereChambrePouvantAccueillir() const;
// Chambre où habite ce matricule (ou rien).
[[nodiscard]] std::optional<EmplacementChambre> localiserOccupant(
std::string_view matricule) const;
[[nodiscard]] std::size_t nombreChambres() const noexcept;
[[nodiscard]] std::size_t capaciteTotale() const noexcept;
[[nodiscard]] std::size_t nombreOccupants() const noexcept;
[[nodiscard]] std::size_t placesDisponibles() const noexcept;
private:
std::string code_;
std::string nom_;
std::vector<Batiment> batiments_;
};
}
// namespace uin::residences
