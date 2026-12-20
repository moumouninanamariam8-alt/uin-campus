#pragma once
#include "uincampus/residences/Attribution.hpp"
#include "uincampus/residences/DemandeLogement.hpp"
#include "uincampus/residences/EtatDesLieux.hpp"
#include "uincampus/residences/Incident.hpp"
#include "uincampus/residences/ListeAttente.hpp"
#include "uincampus/residences/Loyer.hpp"
#include "uincampus/residences/PolitiqueAttribution.hpp"
#include "uincampus/residences/Residence.hpp"
#include "uincampus/residences/Sejour.hpp"

#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace uin::residences {

/// Indique si un matricule existe dans le socle (injecte : le module ne depend pas du socle).
using VerificateurMatricule = std::function<bool(const std::string&)>;

/// Service central du module : possede toutes les donnees et applique les regles metier.
/// Invariants : identifiants uniques par type d'objet ; chaque reference (batiment, chambre,
/// demande, attribution, sejour) designe un objet existant ; le nombre d'occupants d'une chambre
/// egale le nombre d'attributions actives qui la visent ; un etudiant a au plus une demande
/// ouverte ou attribuee. Garantie des operations : forte (rien ne change en cas d'erreur),
/// sauf mention contraire.
class GestionResidence {
public:
    /// Sans verificateur, tout matricule valide est accepte.
    explicit GestionResidence(VerificateurMatricule verificateur = {});

    // --- Structure -------------------------------------------------------------------------
    void ajouterResidence(Residence residence);
    void ajouterBatiment(std::string_view residenceId, Batiment batiment);
    void ajouterChambre(std::string_view batimentId, Chambre chambre);

    // --- Demandes et attribution -----------------------------------------------------------
    /// Cause du refus eventuel d'une demande (matricule inconnu, doublon...), sinon rien.
    [[nodiscard]] std::optional<std::string> refusDemande(const DemandeLogement& demande) const;
    void ajouterDemande(DemandeLogement demande);
    /// Tout ou rien : si une demande est refusee, aucune n'est ajoutee.
    void ajouterDemandes(std::vector<DemandeLogement> demandes);
    void annulerDemande(std::string_view demandeId);

    /// Demandes ouvertes, de la plus prioritaire a la moins prioritaire.
    [[nodiscard]] std::vector<const DemandeLogement*> classer(
        const PolitiqueAttribution& politique) const;
    /// Attribue une place a chaque demande ouverte dans l'ordre de la politique ; les autres
    /// passent en liste d'attente. Renvoie les attributions creees (garantie forte).
    std::vector<Attribution> attribuer(const PolitiqueAttribution& politique, const Date& date);

    // --- Entrees, sorties, etats des lieux -------------------------------------------------
    const Sejour& enregistrerEntree(std::string_view attributionId, const Date& date,
                                    EtatGeneral etat, const std::string& observations);
    void enregistrerSortie(std::string_view matricule, const Date& date, EtatGeneral etat,
                           const std::string& observations);

    // --- Loyers ----------------------------------------------------------------------------
    const Loyer& creerLoyer(std::string_view sejourId, int mois, int annee, Montant montant);
    void payerLoyer(std::string_view loyerId, Montant montant);
    [[nodiscard]] std::vector<const Loyer*> impayes() const;

    // --- Incidents -------------------------------------------------------------------------
    const Incident& signalerIncident(std::string_view sejourId, const std::string& description,
                                     const Date& date);
    void avancerIncident(std::string_view incidentId);

    // --- Restauration (utilisee par Persistence) : verifient les references, ne modifient
    //     pas les compteurs d'occupants ; verifierCoherence() controle l'ensemble. ----------
    void ajouterAttribution(Attribution attribution);
    void ajouterSejour(Sejour sejour);
    void ajouterEtatDesLieux(EtatDesLieux etat);
    void ajouterLoyer(Loyer loyer);
    void ajouterIncident(Incident incident);
    void definirListeAttente(ListeAttente liste);
    /// @throws ErreurResidence a la premiere incoherence trouvee
    void verifierCoherence() const;

    // --- Consultation ----------------------------------------------------------------------
    [[nodiscard]] const std::vector<Residence>& residences() const noexcept { return residences_; }
    [[nodiscard]] const std::vector<DemandeLogement>& demandes() const noexcept { return demandes_; }
    [[nodiscard]] const std::vector<Attribution>& attributions() const noexcept { return attributions_; }
    [[nodiscard]] const std::vector<Sejour>& sejours() const noexcept { return sejours_; }
    [[nodiscard]] const std::vector<EtatDesLieux>& etatsDesLieux() const noexcept { return etats_; }
    [[nodiscard]] const std::vector<Loyer>& loyers() const noexcept { return loyers_; }
    [[nodiscard]] const std::vector<Incident>& incidents() const noexcept { return incidents_; }
    [[nodiscard]] const ListeAttente& listeAttente() const noexcept { return attente_; }

    [[nodiscard]] const Residence* trouverResidence(std::string_view id) const noexcept;
    [[nodiscard]] const Batiment* trouverBatiment(std::string_view id) const noexcept;
    [[nodiscard]] const Chambre* trouverChambre(std::string_view batimentId,
                                                std::string_view numero) const noexcept;
    [[nodiscard]] const DemandeLogement* trouverDemande(std::string_view id) const noexcept;
    [[nodiscard]] const Attribution* trouverAttribution(std::string_view id) const noexcept;
    [[nodiscard]] const Sejour* trouverSejour(std::string_view id) const noexcept;
    [[nodiscard]] const Loyer* trouverLoyer(std::string_view id) const noexcept;

private:
    [[nodiscard]] Batiment* chercherBatiment(std::string_view id) noexcept;
    [[nodiscard]] Chambre* chercherChambre(std::string_view batimentId, std::string_view numero) noexcept;
    [[nodiscard]] DemandeLogement* chercherDemande(std::string_view id) noexcept;
    [[nodiscard]] Attribution* chercherAttribution(std::string_view id) noexcept;
    [[nodiscard]] Sejour* chercherSejour(std::string_view id) noexcept;
    [[nodiscard]] Loyer* chercherLoyer(std::string_view id) noexcept;
    [[nodiscard]] Incident* chercherIncident(std::string_view id) noexcept;
    [[nodiscard]] std::string prochainId(char prefixe, std::size_t dejaCrees) const;

    VerificateurMatricule verificateur_;
    std::vector<Residence> residences_;
    std::vector<DemandeLogement> demandes_;
    std::vector<Attribution> attributions_;
    std::vector<Sejour> sejours_;
    std::vector<EtatDesLieux> etats_;
    std::vector<Loyer> loyers_;
    std::vector<Incident> incidents_;
    ListeAttente attente_;
};

}  // namespace uin::residences
