#include "uincampus/residences/Rapports.hpp"

#include <algorithm>
#include <charconv>
#include <fstream>
#include <iomanip>
#include <ostream>
#include <sstream>

namespace uin::residences {

namespace {

std::string enTexte(const Montant& m) {
    std::ostringstream os;
    os << m;
    return os.str();
}

// 66.666 -> "66,7" (virgule decimale pour un tableur en francais)
std::string decimalFrancais(double v) {
    char tampon[64];
    const auto [p, ec] = std::to_chars(tampon, tampon + sizeof tampon, v, std::chars_format::fixed, 1);
    std::string texte(tampon, p);
    std::ranges::replace(texte, '.', ',');
    return texte;
}

std::ofstream ouvrirCSV(const std::filesystem::path& chemin) {
    std::ofstream sortie(chemin, std::ios::trunc);
    if (!sortie) throw ErreurResidence(chemin.string() + " : ecriture impossible");
    sortie << "\xEF\xBB\xBF";  // BOM UTF-8
    return sortie;
}

void verifierEcriture(std::ofstream& sortie, const std::filesystem::path& chemin) {
    sortie.flush();
    if (!sortie) throw ErreurResidence(chemin.string() + " : echec d'ecriture");
}

}  // namespace

std::vector<StatOccupation> Rapports::occupation(const GestionResidence& gestion) {
    std::vector<StatOccupation> lignes;
    for (const Residence& r : gestion.residences()) {
        lignes.push_back({r.id(), r.nom(), static_cast<int>(r.nombreChambres()), r.places(), r.occupees()});
    }
    return lignes;
}

std::vector<LigneImpaye> Rapports::impayes(const GestionResidence& gestion) {
    std::vector<LigneImpaye> lignes;
    for (const Loyer* l : gestion.impayes()) {
        const Sejour* s = gestion.trouverSejour(l->sejourId());
        lignes.push_back({l->id(), s != nullptr ? s->matricule() : "?", l->mois(), l->annee(), l->du(),
                          l->paye(), l->resteDu()});
    }
    return lignes;
}

void Rapports::afficherOccupation(std::ostream& os, const GestionResidence& gestion) {
    os << "=== Occupation des residences ===\n";
    const auto lignes = occupation(gestion);
    if (lignes.empty()) os << "(aucune residence)\n";
    for (const StatOccupation& l : lignes) {
        os << std::left << std::setw(8) << l.residenceId << std::setw(24) << l.nom << std::right
           << std::setw(4) << l.chambres << " chambres " << std::setw(4) << l.occupees << '/' << l.places
           << " places  " << decimalFrancais(l.taux()) << " %\n";
    }
}

void Rapports::afficherImpayes(std::ostream& os, const GestionResidence& gestion) {
    os << "=== Loyers impayes ===\n";
    const auto lignes = impayes(gestion);
    if (lignes.empty()) os << "(aucun impaye)\n";
    for (const LigneImpaye& l : lignes) {
        os << std::left << std::setw(6) << l.loyerId << std::setw(14) << l.matricule << std::right
           << std::setw(2) << l.mois << '/' << l.annee << "  du " << std::setw(14) << enTexte(l.du)
           << "  reste " << enTexte(l.reste) << '\n';
    }
}

void Rapports::exporterOccupationCSV(const std::filesystem::path& chemin, const GestionResidence& gestion) {
    auto sortie = ouvrirCSV(chemin);
    sortie << "Residence;Nom;Chambres;Places;Occupees;Taux (%)\n";
    for (const StatOccupation& l : occupation(gestion)) {
        sortie << l.residenceId << ';' << l.nom << ';' << l.chambres << ';' << l.places << ';' << l.occupees
               << ';' << decimalFrancais(l.taux()) << '\n';
    }
    verifierEcriture(sortie, chemin);
}

void Rapports::exporterImpayesCSV(const std::filesystem::path& chemin, const GestionResidence& gestion) {
    auto sortie = ouvrirCSV(chemin);
    sortie << "Loyer;Matricule;Mois;Annee;Du (FCFA);Paye (FCFA);Reste (FCFA)\n";
    for (const LigneImpaye& l : impayes(gestion)) {
        sortie << l.loyerId << ';' << l.matricule << ';' << l.mois << ';' << l.annee << ';' << l.du.valeur()
               << ';' << l.paye.valeur() << ';' << l.reste.valeur() << '\n';
    }
    verifierEcriture(sortie, chemin);
}

}  // namespace uin::residences
