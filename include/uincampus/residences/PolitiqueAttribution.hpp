#pragma once
#include "uincampus/residences/DemandeLogement.hpp"

#include <memory>
#include <string>
#include <string_view>

namespace uin::residences {

/// Politique d'attribution (patron Strategie) : classe de base abstraite, destructeur virtuel.
/// Interface publique non virtuelle (NVI) : score() controle le resultat de calculerScore().
/// Invariant : un score est toujours dans [0 ; 100]. Deux demandes de meme score sont
/// departagees par l'identifiant de demande (ordre deterministe).
class PolitiqueAttribution {
public:
    virtual ~PolitiqueAttribution() = default;

    [[nodiscard]] double score(const DemandeLogement& demande) const;
    [[nodiscard]] std::string nom() const { return nomImpl(); }
    /// vrai si a doit etre servie avant b
    [[nodiscard]] bool prioritaire(const DemandeLogement& a, const DemandeLogement& b) const;

protected:
    PolitiqueAttribution() = default;
    PolitiqueAttribution(const PolitiqueAttribution&) = default;  // protege : pas de decoupage
    PolitiqueAttribution& operator=(const PolitiqueAttribution&) = default;

private:
    [[nodiscard]] virtual double calculerScore(const DemandeLogement& demande) const = 0;
    [[nodiscard]] virtual std::string nomImpl() const = 0;
};

/// Somme ponderee de la distance, de la situation sociale et de la moyenne.
/// Invariant : poids >= 0, finis, de somme > 0.
class PolitiquePonderee final : public PolitiqueAttribution {
public:
    PolitiquePonderee(std::string nom, double poidsDistance, double poidsSocial,
                      double poidsAcademique);

private:
    [[nodiscard]] double calculerScore(const DemandeLogement& demande) const override;
    [[nodiscard]] std::string nomImpl() const override { return nom_; }

    std::string nom_;
    double poidsDistance_;
    double poidsSocial_;
    double poidsAcademique_;
};

/// Seul le merite compte : score = 5 x moyenne.
class PolitiqueMeriteStricte final : public PolitiqueAttribution {
private:
    [[nodiscard]] double calculerScore(const DemandeLogement& demande) const override;
    [[nodiscard]] std::string nomImpl() const override { return "merite_strict"; }
};

/// Fabrique : "sociale", "equilibree", "merite" ou "merite_strict".
/// @throws ErreurResidence si le nom est inconnu
[[nodiscard]] std::unique_ptr<PolitiqueAttribution> creerPolitique(std::string_view nom);

}  // namespace uin::residences
