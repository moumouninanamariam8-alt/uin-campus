#pragma once

#include "uincampus/residences/Chambre.hpp"
#include "uincampus/residences/Date.hpp"

#include <string>

namespace uin::residences {

/// Attribution d'une chambre à un étudiant, à la suite d'une demande de logement.
/// Les liens se font par identifiants (demande, matricule, bâtiment, numéro de chambre).
/// Invariants : tous les identifiants sont non vides, sans ';' ni saut de ligne ;
/// une attribution terminée ne redevient jamais active.
class Attribution {
public:
    /// @throws ErreurResidence si un identifiant est invalide.
    Attribution(std::string id, std::string demandeId, std::string matricule,
                std::string batimentId, std::string numeroChambre, Date date, bool active = true);

    [[nodiscard]] const std::string& id() const noexcept { return id_; }
    [[nodiscard]] const std::string& demandeId() const noexcept { return demandeId_; }
    [[nodiscard]] const std::string& matricule() const noexcept { return matricule_; }
    [[nodiscard]] const std::string& batimentId() const noexcept { return batimentId_; }
    [[nodiscard]] const std::string& numeroChambre() const noexcept { return numeroChambre_; }
    [[nodiscard]] const Date& date() const noexcept { return date_; }
    [[nodiscard]] bool active() const noexcept { return active_; }

    /// Termine l'attribution (départ de l'étudiant). Sans effet si elle est déjà terminée.
    void terminer() noexcept { active_ = false; }

private:
    std::string id_;
    std::string demandeId_;
    std::string matricule_;
    std::string batimentId_;
    std::string numeroChambre_;
    Date date_;
    bool active_;
};

}  // namespace uin::residences
