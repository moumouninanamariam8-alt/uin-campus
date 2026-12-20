#include "uincampus/residences/PolitiqueAttribution.hpp"

#include <algorithm>
#include <cmath>

namespace uin::residences {

namespace {

// Composantes normalisees dans [0 ; 1] : 1 = demande la plus prioritaire.
double composanteDistance(const DemandeLogement& d) { return std::min(d.distanceKm(), 500.0) / 500.0; }

double composanteSociale(const DemandeLogement& d) {
    switch (d.situation()) {
        case SituationSociale::TresDifficile: return 1.0;
        case SituationSociale::Difficile: return 2.0 / 3.0;
        case SituationSociale::Moyenne: return 1.0 / 3.0;
        case SituationSociale::Favorable: return 0.0;
    }
    return 0.0;
}

double composanteAcademique(const DemandeLogement& d) { return d.moyenne() / 20.0; }

bool poidsValide(double p) { return std::isfinite(p) && p >= 0.0; }

}  // namespace

double PolitiqueAttribution::score(const DemandeLogement& demande) const {
    const double s = calculerScore(demande);
    if (!std::isfinite(s) || s < 0.0 || s > 100.0) {
        throw ErreurResidence("politique " + nom() + " : score hors de [0 ; 100]");
    }
    return std::round(s * 1e6) / 1e6;  // evite les egalites « presque » vraies
}

bool PolitiqueAttribution::prioritaire(const DemandeLogement& a, const DemandeLogement& b) const {
    const double sa = score(a);
    const double sb = score(b);
    if (sa != sb) return sa > sb;
    return a.id() < b.id();  // departage deterministe
}

PolitiquePonderee::PolitiquePonderee(std::string nom, double poidsDistance, double poidsSocial,
                                     double poidsAcademique)
    : nom_(std::move(nom)),
      poidsDistance_(poidsDistance),
      poidsSocial_(poidsSocial),
      poidsAcademique_(poidsAcademique) {
    validerTexte("nom de politique", nom_);
    if (!poidsValide(poidsDistance_) || !poidsValide(poidsSocial_) || !poidsValide(poidsAcademique_) ||
        poidsDistance_ + poidsSocial_ + poidsAcademique_ <= 0.0) {
        throw ErreurResidence("politique " + nom_ + " : poids invalides");
    }
}

double PolitiquePonderee::calculerScore(const DemandeLogement& d) const {
    const double somme = poidsDistance_ + poidsSocial_ + poidsAcademique_;
    return 100.0 *
           (poidsDistance_ * composanteDistance(d) + poidsSocial_ * composanteSociale(d) +
            poidsAcademique_ * composanteAcademique(d)) /
           somme;
}

double PolitiqueMeriteStricte::calculerScore(const DemandeLogement& d) const {
    return 5.0 * d.moyenne();
}

std::unique_ptr<PolitiqueAttribution> creerPolitique(std::string_view nom) {
    if (nom == "sociale") return std::make_unique<PolitiquePonderee>("sociale", 0.30, 0.60, 0.10);
    if (nom == "equilibree") return std::make_unique<PolitiquePonderee>("equilibree", 0.35, 0.40, 0.25);
    if (nom == "merite") return std::make_unique<PolitiquePonderee>("merite", 0.15, 0.15, 0.70);
    if (nom == "merite_strict") return std::make_unique<PolitiqueMeriteStricte>();
    throw ErreurResidence("politique inconnue : '" + std::string(nom) + "'");
}

}  // namespace uin::residences
