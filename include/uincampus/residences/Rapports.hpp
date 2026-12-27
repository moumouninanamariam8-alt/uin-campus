#pragma once
#include "uincampus/residences/GestionResidence.hpp"

#include <filesystem>
#include <iosfwd>
#include <string>
#include <vector>

namespace uin::residences {

/// Occupation d'une residence.
struct StatOccupation {
    std::string residenceId;
    std::string nom;
    int chambres;
    int places;
    int occupees;
    [[nodiscard]] double taux() const noexcept {
        return places == 0 ? 0.0 : 100.0 * occupees / places;
    }
};

/// Un loyer partiellement ou totalement impaye.
struct LigneImpaye {
    std::string loyerId;
    std::string matricule;
    int mois;
    int annee;
    Montant du;
    Montant paye;
    Montant reste;
};

/// Rapports du module : calcul, affichage a l'ecran, export CSV pour tableur francais
/// (BOM UTF-8, separateur ';', virgule decimale). Classe utilitaire sans etat.
class Rapports {
public:
    Rapports() = delete;

    [[nodiscard]] static std::vector<StatOccupation> occupation(const GestionResidence& gestion);
    [[nodiscard]] static std::vector<LigneImpaye> impayes(const GestionResidence& gestion);

    static void afficherOccupation(std::ostream& os, const GestionResidence& gestion);
    static void afficherImpayes(std::ostream& os, const GestionResidence& gestion);

    /// @throws ErreurResidence si le fichier ne peut pas etre ecrit
    static void exporterOccupationCSV(const std::filesystem::path& chemin, const GestionResidence& gestion);
    static void exporterImpayesCSV(const std::filesystem::path& chemin, const GestionResidence& gestion);
};

}  // namespace uin::residences
