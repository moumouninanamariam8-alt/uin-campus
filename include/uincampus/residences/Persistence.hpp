#pragma once
#include "uincampus/residences/GestionResidence.hpp"

#include <cstddef>
#include <filesystem>
#include <string>
#include <vector>

namespace uin::residences {

/// Erreur d'une ligne d'un fichier a importer.
struct ErreurLigne {
    std::size_t ligne;
    std::string cause;
};

/// Resultat d'un import de demandes : rien n'est a importer si `erreurs` n'est pas vide.
struct RapportImport {
    std::vector<DemandeLogement> demandes;
    std::vector<ErreurLigne> erreurs;
    [[nodiscard]] bool ok() const noexcept { return erreurs.empty(); }
};

/// Lecture et ecriture des donnees du module en CSV (separateur ';', une ligne par objet,
/// premiere lettre = type d'objet). Classe utilitaire : pas d'etat, pas d'instance.
/// Invariant : un fichier n'est jamais charge partiellement ; une sauvegarde qui echoue ne
/// detruit jamais le fichier precedent (ecriture dans un fichier temporaire puis renommage).
class Persistence {
public:
    Persistence() = delete;

    /// @throws ErreurResidence si le fichier ne peut pas etre ecrit
    static void sauvegarder(const GestionResidence& gestion, const std::filesystem::path& chemin);

    /// @throws ErreurResidence « fichier:ligne: cause » a la premiere donnee invalide
    [[nodiscard]] static GestionResidence charger(const std::filesystem::path& chemin,
                                                  VerificateurMatricule verificateur = {});

    /// Lit un CSV id;matricule;distanceKm;situation;moyenne et signale chaque ligne invalide.
    /// @throws ErreurResidence si le fichier est illisible
    [[nodiscard]] static RapportImport importerDemandes(const std::filesystem::path& chemin,
                                                        const GestionResidence& gestion);
};

}  // namespace uin::residences
