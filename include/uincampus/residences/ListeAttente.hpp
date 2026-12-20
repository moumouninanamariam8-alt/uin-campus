#pragma once

#include "uincampus/residences/Chambre.hpp"

#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

namespace uin::residences {

/// Liste d'attente des demandes qui n'ont pas obtenu de chambre, dans l'ordre d'arrivée.
/// Elle ne garde que les identifiants de demandes (pas les demandes elles-mêmes).
/// Invariant : chaque identifiant est valide (non vide, sans ';' ni saut de ligne) et n'apparaît qu'une fois.
class ListeAttente {
public:
    /// Ajoute une demande à la fin de la liste.
    /// @throws ErreurResidence si l'identifiant est invalide ou déjà présent (garantie forte).
    void ajouter(std::string id);

    /// Retire une demande de la liste. Renvoie vrai si elle y était.
    bool retirer(std::string_view id);

    [[nodiscard]] bool contient(std::string_view id) const noexcept;

    /// Identifiants dans l'ordre d'arrivée.
    [[nodiscard]] const std::vector<std::string>& ids() const noexcept { return ids_; }

    [[nodiscard]] std::size_t taille() const noexcept { return ids_.size(); }
    [[nodiscard]] bool vide() const noexcept { return ids_.empty(); }

private:
    std::vector<std::string> ids_;
};

}  // namespace uin::residences
