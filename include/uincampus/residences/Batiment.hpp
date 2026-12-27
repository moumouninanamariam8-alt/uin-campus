#pragma once
#include <cstddef>
#include <optional>
#include <string>
#include <string_view>
#include <vector>
#include "uincampus/residences/Chambre.hpp"
namespace uin::residences {
// Rôle : un bâtiment d'une résidence ; il possède ses chambres.
// Invariants :
// - le code et le nom ne sont jamais vides ;
// - deux chambres du bâtiment n'ont jamais le même numéro.
class Batiment {
public:
Batiment(std::string code, std::string nom); // lance ErreurResidence si invalide
// Ajouts utilisés par la gestion.
[[nodiscard]] const std::string& id() const noexcept { return code_; }
[[nodiscard]] const Chambre* trouverChambre(std::string_view numero) const noexcept {
for (const Chambre& c : chambres_) if (c.numero() == numero) return &c;
return nullptr;
}
[[nodiscard]] Chambre* trouverChambre(std::string_view numero) noexcept {
for (Chambre& c : chambres_) if (c.numero() == numero) return &c;
return nullptr;
}
[[nodiscard]] const std::string& code() const noexcept { return code_; }
[[nodiscard]] const std::string& nom() const noexcept { return nom_; }
[[nodiscard]] const std::vector<Chambre>& chambres() const noexcept { return chambres_; }
[[nodiscard]] std::size_t nombreChambres() const noexcept { return chambres_.size(); }
// Lance ErreurResidence si une chambre porte déjà ce numéro.
void ajouterChambre(Chambre chambre);
[[nodiscard]] bool contientChambre(std::string_view numero) const noexcept;
// Donnent accès à une chambre ; lancent ErreurResidence si elle n'existe pas.
[[nodiscard]] Chambre& chambre(std::string_view numero);
[[nodiscard]] const Chambre& chambre(std::string_view numero) const;
// Numéro de la première chambre qui peut accueillir quelqu'un (ou rien).
[[nodiscard]] std::optional<std::string> premiereChambrePouvantAccueillir() const;
// Numéro de la chambre où habite ce matricule (ou rien).
[[nodiscard]] std::optional<std::string> numeroChambreDe(std::string_view matricule) const;
[[nodiscard]] std::size_t capaciteTotale() const noexcept;
[[nodiscard]] std::size_t nombreOccupants() const noexcept;
[[nodiscard]] std::size_t placesDisponibles() const noexcept;
// hors chambres en maintenance
private:
std::string code_;
std::string nom_;
std::vector<Chambre> chambres_;
};
}
// namespace uin::residences
