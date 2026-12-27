#include "uincampus/residences/GestionResidence.hpp"

#include <algorithm>

namespace uin::residences {

namespace {

template <typename Conteneur, typename Projection>
auto* chercherParId(Conteneur& conteneur, std::string_view id, Projection projection) noexcept {
    const auto it = std::ranges::find(conteneur, id, projection);
    return it == conteneur.end() ? nullptr : &*it;
}

}  // namespace

GestionResidence::GestionResidence(VerificateurMatricule verificateur)
    : verificateur_(std::move(verificateur)) {}

std::string GestionResidence::prochainId(char prefixe, std::size_t dejaCrees) const {
    return std::string(1, prefixe) + std::to_string(dejaCrees + 1);
}

// --- Recherches ---------------------------------------------------------------------------

const Residence* GestionResidence::trouverResidence(std::string_view id) const noexcept {
    return chercherParId(residences_, id, &Residence::id);
}

const Batiment* GestionResidence::trouverBatiment(std::string_view id) const noexcept {
    for (const Residence& r : residences_) {
        if (const Batiment* b = r.trouverBatiment(id)) return b;
    }
    return nullptr;
}

const Chambre* GestionResidence::trouverChambre(std::string_view batimentId,
                                                std::string_view numero) const noexcept {
    const Batiment* b = trouverBatiment(batimentId);
    return b == nullptr ? nullptr : b->trouverChambre(numero);
}

const DemandeLogement* GestionResidence::trouverDemande(std::string_view id) const noexcept {
    return chercherParId(demandes_, id, &DemandeLogement::id);
}

const Attribution* GestionResidence::trouverAttribution(std::string_view id) const noexcept {
    return chercherParId(attributions_, id, &Attribution::id);
}

const Sejour* GestionResidence::trouverSejour(std::string_view id) const noexcept {
    return chercherParId(sejours_, id, &Sejour::id);
}

const Loyer* GestionResidence::trouverLoyer(std::string_view id) const noexcept {
    return chercherParId(loyers_, id, &Loyer::id);
}

Batiment* GestionResidence::chercherBatiment(std::string_view id) noexcept {
    for (Residence& r : residences_) {
        if (Batiment* b = r.trouverBatiment(id)) return b;
    }
    return nullptr;
}

Chambre* GestionResidence::chercherChambre(std::string_view batimentId, std::string_view numero) noexcept {
    Batiment* b = chercherBatiment(batimentId);
    return b == nullptr ? nullptr : b->trouverChambre(numero);
}

DemandeLogement* GestionResidence::chercherDemande(std::string_view id) noexcept {
    return chercherParId(demandes_, id, &DemandeLogement::id);
}

Attribution* GestionResidence::chercherAttribution(std::string_view id) noexcept {
    return chercherParId(attributions_, id, &Attribution::id);
}

Sejour* GestionResidence::chercherSejour(std::string_view id) noexcept {
    return chercherParId(sejours_, id, &Sejour::id);
}

Loyer* GestionResidence::chercherLoyer(std::string_view id) noexcept {
    return chercherParId(loyers_, id, &Loyer::id);
}

Incident* GestionResidence::chercherIncident(std::string_view id) noexcept {
    return chercherParId(incidents_, id, &Incident::id);
}

// --- Structure ----------------------------------------------------------------------------

void GestionResidence::ajouterResidence(Residence residence) {
    if (trouverResidence(residence.id()) != nullptr) {
        throw ErreurResidence("residence " + residence.id() + " deja presente");
    }
    residences_.push_back(std::move(residence));
}

void GestionResidence::ajouterBatiment(std::string_view residenceId, Batiment batiment) {
    const auto it = std::ranges::find(residences_, residenceId, &Residence::id);
    if (it == residences_.end()) {
        throw ErreurResidence("residence inconnue : " + std::string(residenceId));
    }
    if (trouverBatiment(batiment.id()) != nullptr) {
        throw ErreurResidence("identifiant de batiment deja utilise : " + batiment.id());
    }
    it->ajouterBatiment(std::move(batiment));
}

void GestionResidence::ajouterChambre(std::string_view batimentId, Chambre chambre) {
    Batiment* b = chercherBatiment(batimentId);
    if (b == nullptr) throw ErreurResidence("batiment inconnu : " + std::string(batimentId));
    b->ajouterChambre(std::move(chambre));
}

// --- Demandes -----------------------------------------------------------------------------

std::optional<std::string> GestionResidence::refusDemande(const DemandeLogement& demande) const {
    if (verificateur_ && !verificateur_(demande.matricule())) {
        return "matricule inconnu : " + demande.matricule();
    }
    if (trouverDemande(demande.id()) != nullptr) {
        return "identifiant de demande deja utilise : " + demande.id();
    }
    const bool demandeEnCours = std::ranges::any_of(demandes_, [&](const DemandeLogement& d) {
        return d.matricule() == demande.matricule() && d.estOuverte();
    });
    const bool logeActuellement = std::ranges::any_of(attributions_, [&](const Attribution& a) {
        return a.matricule() == demande.matricule() && a.active();
    });
    if (demande.estOuverte() && (demandeEnCours || logeActuellement)) {
        return "l'etudiant " + demande.matricule() + " a deja une demande ou une chambre en cours";
    }
    return std::nullopt;
}

void GestionResidence::ajouterDemande(DemandeLogement demande) {
    if (const auto refus = refusDemande(demande)) throw ErreurResidence(*refus);
    demandes_.push_back(std::move(demande));
}

void GestionResidence::ajouterDemandes(std::vector<DemandeLogement> demandes) {
    for (std::size_t i = 0; i < demandes.size(); ++i) {
        if (const auto refus = refusDemande(demandes[i])) {
            throw ErreurResidence("demande " + demandes[i].id() + " : " + *refus);
        }
        for (std::size_t j = 0; j < i; ++j) {
            if (demandes[j].id() == demandes[i].id() || demandes[j].matricule() == demandes[i].matricule()) {
                throw ErreurResidence("demande " + demandes[i].id() + " : doublon dans le lot");
            }
        }
    }
    demandes_.reserve(demandes_.size() + demandes.size());  // plus aucune exception possible ensuite
    for (DemandeLogement& d : demandes) demandes_.push_back(std::move(d));
}

void GestionResidence::annulerDemande(std::string_view demandeId) {
    DemandeLogement* d = chercherDemande(demandeId);
    if (d == nullptr) throw ErreurResidence("demande inconnue : " + std::string(demandeId));
    if (d->statut() == StatutDemande::Annulee) throw ErreurResidence("deja annulee");
    d->changerStatut(StatutDemande::Annulee);
    attente_.retirer(d->id());
}

std::vector<const DemandeLogement*> GestionResidence::classer(const PolitiqueAttribution& politique) const {
    std::vector<const DemandeLogement*> ouvertes;
    for (const DemandeLogement& d : demandes_) {
        if (d.estOuverte()) ouvertes.push_back(&d);
    }
    std::ranges::sort(ouvertes, [&](const DemandeLogement* a, const DemandeLogement* b) {
        return politique.prioritaire(*a, *b);
    });
    return ouvertes;
}

std::vector<Attribution> GestionResidence::attribuer(const PolitiqueAttribution& politique, const Date& date) {
    const auto classees = classer(politique);  // peut lever : rien n'est encore modifie

    // Travail sur des copies, validees d'un bloc a la fin (garantie forte).
    auto residences = residences_;
    auto demandes = demandes_;
    auto attributions = attributions_;
    ListeAttente attente;
    std::vector<Attribution> nouvelles;

    for (const DemandeLogement* d : classees) {
        auto* copie = chercherParId(demandes, d->id(), &DemandeLogement::id);
        std::optional<std::pair<std::string, std::string>> place;
        for (Residence& r : residences) {
            place = r.occuperPremierePlace();
            if (place) break;
        }
        if (place) {
            Attribution a{prochainId('A', attributions.size()), d->id(), d->matricule(),
                          place->first, place->second, date};
            copie->changerStatut(StatutDemande::Attribuee);
            attributions.push_back(a);
            nouvelles.push_back(std::move(a));
        } else {
            copie->changerStatut(StatutDemande::ListeAttente);
            attente.ajouter(d->id());
        }
    }

    residences_ = std::move(residences);
    demandes_ = std::move(demandes);
    attributions_ = std::move(attributions);
    attente_ = std::move(attente);
    return nouvelles;
}

// --- Entrees et sorties -------------------------------------------------------------------

const Sejour& GestionResidence::enregistrerEntree(std::string_view attributionId, const Date& date,
                                                  EtatGeneral etat, const std::string& observations) {
    const Attribution* a = trouverAttribution(attributionId);
    if (a == nullptr) throw ErreurResidence("attribution inconnue : " + std::string(attributionId));
    if (!a->active()) throw ErreurResidence("attribution " + a->id() + " terminee");
    if (date < a->date()) throw ErreurResidence("entree anterieure a la date d'attribution");
    if (std::ranges::any_of(sejours_, [&](const Sejour& s) { return s.attributionId() == a->id(); })) {
        throw ErreurResidence("entree deja enregistree pour l'attribution " + a->id());
    }

    Sejour sejour{prochainId('S', sejours_.size()), a->id(), a->matricule(), a->batimentId(),
                  a->numeroChambre(), date};
    EtatDesLieux edl{prochainId('E', etats_.size()), sejour.id(), TypeEtat::Entree, date, etat, observations};

    sejours_.reserve(sejours_.size() + 1);  // apres cela, les ajouts ne peuvent plus echouer
    etats_.reserve(etats_.size() + 1);
    etats_.push_back(std::move(edl));
    return sejours_.emplace_back(std::move(sejour));
}

void GestionResidence::enregistrerSortie(std::string_view matricule, const Date& date, EtatGeneral etat,
                                         const std::string& observations) {
    const auto it = std::ranges::find_if(
        sejours_, [&](const Sejour& s) { return s.matricule() == matricule && s.actif(); });
    if (it == sejours_.end()) {
        throw ErreurResidence("aucun sejour actif pour " + std::string(matricule));
    }
    if (date < it->entree()) throw ErreurResidence("sortie anterieure a l'entree");

    Attribution* a = chercherAttribution(it->attributionId());
    Chambre* c = chercherChambre(it->batimentId(), it->numeroChambre());
    if (a == nullptr || c == nullptr || !a->active() || c->nombreOccupants() == 0) {
        throw ErreurResidence("donnees incoherentes pour le sejour " + it->id());
    }
    EtatDesLieux edl{prochainId('E', etats_.size()), it->id(), TypeEtat::Sortie, date, etat, observations};
    etats_.reserve(etats_.size() + 1);

    c->liberer();  // toutes les verifications sont faites : les trois operations suivantes ne levent pas
    a->terminer();
    it->terminer(date);
    etats_.push_back(std::move(edl));
}

// --- Loyers -------------------------------------------------------------------------------

const Loyer& GestionResidence::creerLoyer(std::string_view sejourId, int mois, int annee, Montant montant) {
    if (trouverSejour(sejourId) == nullptr) throw ErreurResidence("sejour inconnu : " + std::string(sejourId));
    if (std::ranges::any_of(loyers_, [&](const Loyer& l) {
            return l.sejourId() == sejourId && l.mois() == mois && l.annee() == annee;
        })) {
        throw ErreurResidence("loyer deja cree pour ce sejour et cette periode");
    }
    Loyer loyer{prochainId('L', loyers_.size()), std::string(sejourId), mois, annee, montant};
    return loyers_.emplace_back(std::move(loyer));
}

void GestionResidence::payerLoyer(std::string_view loyerId, Montant montant) {
    Loyer* l = chercherLoyer(loyerId);
    if (l == nullptr) throw ErreurResidence("loyer inconnu : " + std::string(loyerId));
    l->payer(montant);
}

std::vector<const Loyer*> GestionResidence::impayes() const {
    std::vector<const Loyer*> resultat;
    for (const Loyer& l : loyers_) {
        if (!l.estSolde()) resultat.push_back(&l);
    }
    return resultat;
}

// --- Incidents ----------------------------------------------------------------------------

const Incident& GestionResidence::signalerIncident(std::string_view sejourId, const std::string& description,
                                                   const Date& date) {
    if (trouverSejour(sejourId) == nullptr) throw ErreurResidence("sejour inconnu : " + std::string(sejourId));
    Incident incident{prochainId('I', incidents_.size()), std::string(sejourId), description, date};
    return incidents_.emplace_back(std::move(incident));
}

void GestionResidence::avancerIncident(std::string_view incidentId) {
    Incident* i = chercherIncident(incidentId);
    if (i == nullptr) throw ErreurResidence("incident inconnu : " + std::string(incidentId));
    i->avancer();
}

// --- Restauration -------------------------------------------------------------------------

void GestionResidence::ajouterAttribution(Attribution attribution) {
    if (trouverAttribution(attribution.id()) != nullptr) throw ErreurResidence("attribution en double : " + attribution.id());
    if (trouverDemande(attribution.demandeId()) == nullptr) throw ErreurResidence("demande inconnue : " + attribution.demandeId());
    if (trouverChambre(attribution.batimentId(), attribution.numeroChambre()) == nullptr) {
        throw ErreurResidence("chambre inconnue : " + attribution.batimentId() + "/" + attribution.numeroChambre());
    }
    attributions_.push_back(std::move(attribution));
}

void GestionResidence::ajouterSejour(Sejour sejour) {
    if (trouverSejour(sejour.id()) != nullptr) throw ErreurResidence("sejour en double : " + sejour.id());
    if (trouverAttribution(sejour.attributionId()) == nullptr) throw ErreurResidence("attribution inconnue : " + sejour.attributionId());
    sejours_.push_back(std::move(sejour));
}

void GestionResidence::ajouterEtatDesLieux(EtatDesLieux etat) {
    if (std::ranges::any_of(etats_, [&](const EtatDesLieux& e) { return e.id() == etat.id(); })) {
        throw ErreurResidence("etat des lieux en double : " + etat.id());
    }
    if (trouverSejour(etat.sejourId()) == nullptr) throw ErreurResidence("sejour inconnu : " + etat.sejourId());
    etats_.push_back(std::move(etat));
}

void GestionResidence::ajouterLoyer(Loyer loyer) {
    if (trouverLoyer(loyer.id()) != nullptr) throw ErreurResidence("loyer en double : " + loyer.id());
    if (trouverSejour(loyer.sejourId()) == nullptr) throw ErreurResidence("sejour inconnu : " + loyer.sejourId());
    if (std::ranges::any_of(loyers_, [&](const Loyer& l) {
            return l.sejourId() == loyer.sejourId() && l.mois() == loyer.mois() && l.annee() == loyer.annee();
        })) {
        throw ErreurResidence("loyer en double pour la periode " + std::to_string(loyer.mois()) + "/" + std::to_string(loyer.annee()));
    }
    loyers_.push_back(std::move(loyer));
}

void GestionResidence::ajouterIncident(Incident incident) {
    if (chercherIncident(incident.id()) != nullptr) throw ErreurResidence("incident en double : " + incident.id());
    if (trouverSejour(incident.sejourId()) == nullptr) throw ErreurResidence("sejour inconnu : " + incident.sejourId());
    incidents_.push_back(std::move(incident));
}

void GestionResidence::definirListeAttente(ListeAttente liste) {
    for (const std::string& id : liste.ids()) {
        const DemandeLogement* d = trouverDemande(id);
        if (d == nullptr) throw ErreurResidence("liste d'attente : demande inconnue " + id);
    }
    attente_ = std::move(liste);
}

void GestionResidence::verifierCoherence() const {
    for (const Residence& r : residences_) {
        for (const Batiment& b : r.batiments()) {
            for (const Chambre& c : b.chambres()) {
                const auto actives = std::ranges::count_if(attributions_, [&](const Attribution& a) {
                    return a.active() && a.batimentId() == b.id() && a.numeroChambre() == c.numero();
                });
                if (actives != static_cast<std::ptrdiff_t>(c.nombreOccupants())) {
                    throw ErreurResidence("chambre " + b.id() + "/" + c.numero() + " : " +
                                          std::to_string(c.nombreOccupants()) + " occupant(s) declare(s) mais " +
                                          std::to_string(actives) + " attribution(s) active(s)");
                }
            }
        }
    }
    for (const Attribution& a : attributions_) {
        if (a.active() && trouverDemande(a.demandeId())->statut() != StatutDemande::Attribuee) {
            throw ErreurResidence("attribution " + a.id() + " active mais demande non attribuee");
        }
    }
    for (const Sejour& s : sejours_) {
        if (s.actif() && !trouverAttribution(s.attributionId())->active()) {
            throw ErreurResidence("sejour " + s.id() + " actif mais attribution terminee");
        }
    }
    for (const DemandeLogement& d : demandes_) {
        if ((d.statut() == StatutDemande::ListeAttente) != attente_.contient(d.id())) {
            throw ErreurResidence("demande " + d.id() + " : statut et liste d'attente incoherents");
        }
    }
}

}  // namespace uin::residences
