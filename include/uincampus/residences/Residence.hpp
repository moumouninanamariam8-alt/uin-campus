#pragma once
#include <cstddef>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
#include "uincampus/residences/Batiment.hpp"
#include "uincampus/residences/Chambre.hpp"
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
// Ajouts utilisés par la gestion.
Residence(std::string code, std::string nom, std::string adresse)
: Residence(std::move(code), std::move(nom)) { adresse_ = std::move(adresse); }
[[nodiscard]] const std::string& id() const noexcept { return code_; }
[[nodiscard]] const std::string& adresse() const noexcept { return adresse_; }
[[nodiscard]] const Batiment* trouverBatiment(std::string_view code) const noexcept {
for (const Batiment& b : batiments_) if (b.code() == code) return &b;
return nullptr;
}
[[nodiscard]] Batiment* trouverBatiment(std::string_view code) noexcept {
for (Batiment& b : batiments_) if (b.code() == code) return &b;
return nullptr;
}
[[nodiscard]] int places() const noexcept { return static_cast<int>(capaciteTotale()); }
[[nodiscard]] int occupees() const noexcept { return static_cast<int>(nombreOccupants()); }
// Occupe la première place libre ; donne (bâtiment, numéro) ou rien.
[[nodiscard]] std::optional<std::pair<std::string, std::string>> occuperPremierePlace() {
const auto lieu = premiereChambrePouvantAccueillir();
if (!lieu) return std::nullopt;
chambre(lieu->codeBatiment, lieu->numeroChambre).occuper();
return std::pair{lieu->codeBatiment, lieu->numeroChambre};
}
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
std::string adresse_;
};
}
// namespace uin::residences
