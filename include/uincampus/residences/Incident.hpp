#pragma once
#include "uincampus/residences/Chambre.hpp"
#include "uincampus/residences/Date.hpp"

#include <string>

namespace uin::residences {

enum class StatutIncident { Signale, EnCours, Resolu };

inline constexpr std::array<std::pair<StatutIncident, std::string_view>, 3> kNomsStatutIncident{
    {{StatutIncident::Signale, "signale"},
     {StatutIncident::EnCours, "en_cours"},
     {StatutIncident::Resolu, "resolu"}}};

[[nodiscard]] inline std::string versTexte(StatutIncident s) {
    return enumVersTexte(kNomsStatutIncident, s);
}

/// Incident signale par un occupant (panne, degat...) et suivi jusqu'a sa resolution.
/// Invariants : identifiants et description valides ; le statut avance seulement dans l'ordre
/// Signale -> EnCours -> Resolu.
class Incident {
public:
    Incident(std::string id, std::string sejourId, std::string description, Date date,
             StatutIncident statut = StatutIncident::Signale);

    [[nodiscard]] const std::string& id() const noexcept { return id_; }
    [[nodiscard]] const std::string& sejourId() const noexcept { return sejourId_; }
    [[nodiscard]] const std::string& description() const noexcept { return description_; }
    [[nodiscard]] const Date& date() const noexcept { return date_; }
    [[nodiscard]] StatutIncident statut() const noexcept { return statut_; }

    /// @throws ErreurResidence si l'incident est deja resolu
    void avancer();

private:
    std::string id_;
    std::string sejourId_;
    std::string description_;
    Date date_;
    StatutIncident statut_;
};

}  // namespace uin::residences
