#include "uincampus/residences/Incident.hpp"

namespace uin::residences {

Incident::Incident(std::string id, std::string sejourId, std::string description, Date date,
                   StatutIncident statut)
    : id_(std::move(id)),
      sejourId_(std::move(sejourId)),
      description_(std::move(description)),
      date_(date),
      statut_(statut) {
    validerTexte("identifiant d'incident", id_);
    validerTexte("identifiant de sejour", sejourId_);
    validerTexte("description d'incident", description_);
    if (!date_.ok()) throw ErreurResidence("incident " + id_ + " : date invalide");
}

void Incident::avancer() {
    switch (statut_) {
        case StatutIncident::Signale: statut_ = StatutIncident::EnCours; return;
        case StatutIncident::EnCours: statut_ = StatutIncident::Resolu; return;
        case StatutIncident::Resolu: throw ErreurResidence("incident " + id_ + " deja resolu");
    }
}

}  // namespace uin::residences
