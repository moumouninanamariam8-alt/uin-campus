#pragma once

#include "uincampus/residences/Chambre.hpp"

#include <array>
#include <string>
#include <string_view>
#include <utility>

namespace uin::residences {

/// Situation sociale de l'étudiant (critère d'attribution).
enum class SituationSociale { TresDifficile, Difficile, Moyenne, Favorable };

inline constexpr std::array<std::pair<SituationSociale, std::string_view>, 4> kNomsSituation{
    {{SituationSociale::TresDifficile, "tres_difficile"},
     {SituationSociale::Difficile, "difficile"},
     {SituationSociale::Moyenne, "moyenne"},
     {SituationSociale::Favorable, "favorable"}}};

[[nodiscard]] inline std::string versTexte(SituationSociale s) {
    return enumVersTexte(kNomsSituation, s);
}

/// Statut d'une demande de logement.
enum class StatutDemande { EnAttente, ListeAttente, Attribuee, Annulee };

inline constexpr std::array<std::pair<StatutDemande, std::string_view>, 4> kNomsStatutDemande{
    {{StatutDemande::EnAttente, "en_attente"},
     {StatutDemande::ListeAttente, "liste_attente"},
     {StatutDemande::Attribuee, "attribuee"},
     {StatutDemande::Annulee, "annulee"}}};

[[nodiscard]] inline std::string versTexte(StatutDemande s) {
    return enumVersTexte(kNomsStatutDemande, s);
}

/// Demande de logement d'un étudiant en résidence.
/// L'étudiant est désigné par son matricule (identifiant), jamais par un pointeur.
/// Invariants : identifiant et matricule non vides, sans ';' ni saut de ligne (écriture CSV) ;
/// distance finie et positive ou nulle ; moyenne dans [0 ; 20] ; une demande annulée est définitive,
/// une demande attribuée ne peut plus qu'être annulée.
class DemandeLogement {
public:
    /// @throws ErreurResidence si un identifiant, la distance ou la moyenne est invalide.
    DemandeLogement(std::string id, std::string matricule, double distanceKm,
                    SituationSociale situation, double moyenne,
                    StatutDemande statut = StatutDemande::EnAttente);

    [[nodiscard]] const std::string& id() const noexcept { return id_; }
    [[nodiscard]] const std::string& matricule() const noexcept { return matricule_; }
    [[nodiscard]] double distanceKm() const noexcept { return distanceKm_; }
    [[nodiscard]] SituationSociale situation() const noexcept { return situation_; }
    [[nodiscard]] double moyenne() const noexcept { return moyenne_; }
    [[nodiscard]] StatutDemande statut() const noexcept { return statut_; }

    /// Vrai tant que la demande attend une chambre (en attente ou en liste d'attente).
    [[nodiscard]] bool estOuverte() const noexcept {
        return statut_ == StatutDemande::EnAttente || statut_ == StatutDemande::ListeAttente;
    }

    /// Change le statut. Demander le statut actuel est sans effet.
    /// @throws ErreurResidence si la transition est interdite (garantie forte : rien n'est modifié).
    void changerStatut(StatutDemande nouveau);

private:
    std::string id_;
    std::string matricule_;
    double distanceKm_;
    SituationSociale situation_;
    double moyenne_;
    StatutDemande statut_;
};

}  // namespace uin::residences
