#pragma once
#include <cstddef>
#include <string>
#include <string_view>
#include <vector>
#include "uincampus/residences/Outils.hpp"
namespace uin::residences {
enum class TypeChambre { Simple, Double };
enum class EtatChambre { Disponible, EnMaintenance };
// Donnent le texte à afficher pour un type ou un état.
[[nodiscard]] std::string_view texte(TypeChambre type) noexcept;
[[nodiscard]] std::string_view texte(EtatChambre etat) noexcept;
inline constexpr std::array<std::pair<TypeChambre, std::string_view>, 2> kNomsTypeChambre{
{{TypeChambre::Simple, "simple"}, {TypeChambre::Double, "double"}}};
inline constexpr std::array<std::pair<EtatChambre, std::string_view>, 2> kNomsEtatChambre{
{{EtatChambre::Disponible, "disponible"}, {EtatChambre::EnMaintenance, "maintenance"}}};
[[nodiscard]] inline std::string versTexte(TypeChambre t) { return enumVersTexte(kNomsTypeChambre, t); }
[[nodiscard]] inline std::string versTexte(EtatChambre e) { return enumVersTexte(kNomsEtatChambre, e); }
// Rôle : une chambre de résidence et les matricules de ses occupants.
// Invariants :
// - le numéro n'est jamais vide ;
// - capacité = 1 (simple) ou 2 (double) ;
// - 0 <= nombre d'occupants <= capacité, sans matricule en double ;
// - une chambre en maintenance n'a aucun occupant.
class Chambre {
public:
Chambre(std::string numero, TypeChambre type); // lance ErreurResidence si invalide
// Ajout : recharge une chambre dont on ne connaît que le nombre d'occupants.
Chambre(std::string numero, TypeChambre type, EtatChambre etat, int occupants);
// Ajout : occupe / libère une place sans matricule.
void occuper();
void liberer();
[[nodiscard]] const std::string& numero() const noexcept { return numero_; }
[[nodiscard]] TypeChambre type() const noexcept { return type_; }
[[nodiscard]] EtatChambre etat() const noexcept { return etat_; }
[[nodiscard]] std::size_t capacite() const noexcept;
[[nodiscard]] const std::vector<std::string>& occupants() const noexcept { return occupants_; }
[[nodiscard]] std::size_t nombreOccupants() const noexcept { return occupants_.size() + anonymes_; }
[[nodiscard]] std::size_t placesLibres() const noexcept;
[[nodiscard]] bool estVide() const noexcept { return nombreOccupants() == 0; }
[[nodiscard]] bool estPleine() const noexcept;
[[nodiscard]] bool estDemiOccupee() const noexcept; // au moins 1 occupant et encore une place
[[nodiscard]] bool estOccupeePar(std::string_view matricule) const noexcept;
[[nodiscard]] bool peutAccueillir() const noexcept; // disponible et au moins une place
void ajouterOccupant(std::string_view matricule);
void retirerOccupant(std::string_view matricule);
void mettreEnMaintenance();
void remettreEnService() noexcept;
// lance ErreurResidence si impossible
// lance ErreurResidence si absent
// refusé s'il reste des occupants
private:
std::string numero_;
TypeChambre type_;
EtatChambre etat_{EtatChambre::Disponible};
std::vector<std::string> occupants_;
std::size_t anonymes_{0};  // places occupées sans matricule connu
};
}
// namespace uin::residences
