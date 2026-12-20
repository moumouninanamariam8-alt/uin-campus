#include "uincampus/residences/Attribution.hpp"

#include <string_view>
#include <utility>

namespace uin::residences {

namespace {

bool identifiantValide(std::string_view texte) {
    return !texte.empty() && texte.find_first_of(";\r\n") == std::string_view::npos;
}

}  // namespace

Attribution::Attribution(std::string id, std::string demandeId, std::string matricule,
                         std::string batimentId, std::string numeroChambre, Date date, bool active)
    : id_{std::move(id)},
      demandeId_{std::move(demandeId)},
      matricule_{std::move(matricule)},
      batimentId_{std::move(batimentId)},
      numeroChambre_{std::move(numeroChambre)},
      date_{std::move(date)},
      active_{active} {
    if (!identifiantValide(id_) || !identifiantValide(demandeId_) || !identifiantValide(matricule_) ||
        !identifiantValide(batimentId_) || !identifiantValide(numeroChambre_)) {
        throw ErreurResidence("attribution : un identifiant est invalide");
    }
}

}  // namespace uin::residences
