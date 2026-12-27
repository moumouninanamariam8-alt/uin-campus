#include "uincampus/residences/ListeAttente.hpp"

#include <algorithm>
#include <utility>

namespace uin::residences {

void ListeAttente::ajouter(std::string id) {
    if (id.empty() || id.find_first_of(";\r\n") != std::string::npos) {
        throw ErreurResidence("liste d'attente : identifiant invalide");
    }
    if (contient(id)) {
        throw ErreurResidence("liste d'attente : demande deja presente " + id);
    }
    ids_.push_back(std::move(id));
}

bool ListeAttente::retirer(std::string_view id) {
    const auto it = std::ranges::find(ids_, id);
    if (it == ids_.end()) {
        return false;
    }
    ids_.erase(it);
    return true;
}

bool ListeAttente::contient(std::string_view id) const noexcept {
    return std::ranges::find(ids_, id) != ids_.end();
}

}  // namespace uin::residences
