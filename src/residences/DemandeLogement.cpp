#include "uincampus/residences/DemandeLogement.hpp"

#include <cmath>
#include <utility>

namespace uin::residences {

namespace {

bool identifiantValide(std::string_view texte) {
    return !texte.empty() && texte.find_first_of(";\r\n") == std::string_view::npos;
}

}  // namespace

DemandeLogement::DemandeLogement(std::string id, std::string matricule, double distanceKm,
                                 SituationSociale situation, double moyenne, StatutDemande statut)
    : id_{std::move(id)},
      matricule_{std::move(matricule)},
      distanceKm_{distanceKm},
      situation_{situation},
      moyenne_{moyenne},
      statut_{statut} {
    if (!identifiantValide(id_)) {
        throw ErreurResidence("demande : identifiant invalide");
    }
    if (!identifiantValide(matricule_)) {
        throw ErreurResidence("demande " + id_ + " : matricule invalide");
    }
    if (!std::isfinite(distanceKm_) || distanceKm_ < 0.0) {
        throw ErreurResidence("demande " + id_ + " : la distance doit etre positive ou nulle");
    }
    if (!(moyenne_ >= 0.0 && moyenne_ <= 20.0)) {
        throw ErreurResidence("demande " + id_ + " : la moyenne doit etre comprise entre 0 et 20");
    }
}

void DemandeLogement::changerStatut(StatutDemande nouveau) {
    if (nouveau == statut_) {
        return;
    }
    if (statut_ == StatutDemande::Annulee) {
        throw ErreurResidence("demande " + id_ + " : une demande annulee ne peut plus changer de statut");
    }
    if (statut_ == StatutDemande::Attribuee && nouveau != StatutDemande::Annulee) {
        throw ErreurResidence("demande " + id_ + " : une demande attribuee ne peut qu'etre annulee");
    }
    statut_ = nouveau;
}

}  // namespace uin::residences
