// Application console uin-residences : menu interactif du module Residences universitaires.
// Codes de retour (conventions du socle) : 0 succes, 1 erreur, 2 saisie interrompue.
#include "uincampus/residences/GestionResidence.hpp"
#include "uincampus/residences/Persistence.hpp"
#include "uincampus/residences/Rapports.hpp"

#include <algorithm>
#include <charconv>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <optional>
#include <string>
#include <unordered_set>

using namespace uin::residences;

namespace {

constexpr std::string_view kVersion = "uin-residences 1.0.0";

/// Fin de l'entree (Ctrl+D) pendant une saisie.
struct SaisieInterrompue {};

std::string lireLigne(const std::string& invite) {
    std::cout << invite << " : " << std::flush;
    std::string ligne;
    if (!std::getline(std::cin, ligne)) throw SaisieInterrompue{};
    if (!ligne.empty() && ligne.back() == '\r') ligne.pop_back();
    return ligne;
}

std::string lireTexte(const std::string& invite) {
    while (true) {
        std::string t = lireLigne(invite);
        try {
            validerTexte(invite, t);
            return t;
        } catch (const ErreurResidence& e) {
            std::cout << "  Saisie invalide : " << e.what() << '\n';
        }
    }
}

template <typename T>
T lireNombre(const std::string& invite, T min, T max) {
    while (true) {
        const std::string t = lireLigne(invite);
        std::string normalise = t;
        std::ranges::replace(normalise, ',', '.');
        T valeur{};
        const auto [p, ec] = std::from_chars(normalise.data(), normalise.data() + normalise.size(), valeur);
        if (!normalise.empty() && ec == std::errc{} && p == normalise.data() + normalise.size() &&
            valeur >= min && valeur <= max) {
            return valeur;
        }
        std::cout << "  Saisie invalide : un nombre entre " << min << " et " << max << " est attendu.\n";
    }
}

Date lireDate(const std::string& invite) {
    while (true) {
        const std::string t = lireLigne(invite + " (AAAA-MM-JJ, vide = aujourd'hui)");
        if (t.empty()) return aujourdhui();
        try {
            return dateDepuisTexte(t);
        } catch (const ErreurResidence& e) {
            std::cout << "  Saisie invalide : " << e.what() << '\n';
        }
    }
}

template <typename E, std::size_t N>
E lireEnum(const std::string& invite, const std::array<std::pair<E, std::string_view>, N>& table) {
    std::string choix;
    for (const auto& [valeur, nom] : table) choix += std::string(choix.empty() ? "" : "/") + std::string(nom);
    while (true) {
        try {
            return enumDepuisTexte(table, invite, lireLigne(invite + " (" + choix + ")"));
        } catch (const ErreurResidence& e) {
            std::cout << "  Saisie invalide : " << e.what() << '\n';
        }
    }
}

void afficherAide() {
    std::cout << "Usage : uin-residences [options]\n"
                 "  --campus FICHIER   liste des matricules du socle (CSV, matricule en premiere colonne)\n"
                 "  --donnees FICHIER  donnees du module (CSV), chargees au demarrage et sauvegardees\n"
                 "  --aide             affiche cette aide\n"
                 "  --version          affiche la version\n"
                 "Codes de retour : 0 succes, 1 erreur, 2 saisie interrompue.\n";
}

std::unordered_set<std::string> chargerCampus(const std::filesystem::path& chemin) {
    std::ifstream in(chemin);
    if (!in) throw ErreurResidence(chemin.string() + " : fichier campus illisible");
    std::unordered_set<std::string> matricules;
    std::string ligne;
    bool premiere = true;
    while (std::getline(in, ligne)) {
        if (premiere && ligne.starts_with("\xEF\xBB\xBF")) ligne.erase(0, 3);
        if (!ligne.empty() && ligne.back() == '\r') ligne.pop_back();
        const std::string matricule = ligne.substr(0, ligne.find(';'));
        const bool entete = premiere && matricule == "matricule";
        premiere = false;
        if (!matricule.empty() && !entete) matricules.insert(matricule);
    }
    return matricules;
}

void afficherMenu() {
    std::cout << "\n===== UIN-Campus : Residences universitaires =====\n"
                 " 1. Ajouter une residence        2. Ajouter un batiment      3. Ajouter une chambre\n"
                 " 4. Enregistrer une demande      5. Importer des demandes (CSV)\n"
                 " 6. Classer les demandes         7. Attribuer les chambres   8. Annuler une demande\n"
                 " 9. Enregistrer une entree      10. Enregistrer une sortie\n"
                 "11. Creer un loyer              12. Payer un loyer          13. Signaler un incident\n"
                 "14. Faire avancer un incident\n"
                 "15. Rapport d'occupation        16. Rapport des impayes     17. Exporter les rapports (CSV)\n"
                 "18. Sauvegarder                  0. Quitter\n";
}

void classer(const GestionResidence& g) {
    const auto politique = creerPolitique(lireLigne("Politique (sociale/equilibree/merite/merite_strict)"));
    const auto classees = g.classer(*politique);
    if (classees.empty()) std::cout << "Aucune demande ouverte.\n";
    int rang = 1;
    for (const DemandeLogement* d : classees) {
        std::cout << rang++ << ". " << d->id() << "  " << d->matricule() << "  score " << politique->score(*d) << '\n';
    }
}

void executer(GestionResidence& g, int choix, const std::optional<std::filesystem::path>& donnees) {
    switch (choix) {
        case 1: {
            const auto id = lireTexte("Identifiant");
            const auto nom = lireTexte("Nom");
            g.ajouterResidence(Residence{id, nom, lireTexte("Adresse")});
            break;
        }
        case 2: {
            const auto residence = lireTexte("Identifiant de la residence");
            const auto id = lireTexte("Identifiant du batiment");
            g.ajouterBatiment(residence, Batiment{id, lireTexte("Nom du batiment")});
            break;
        }
        case 3: {
            const auto batiment = lireTexte("Identifiant du batiment");
            const auto numero = lireTexte("Numero de chambre");
            g.ajouterChambre(batiment, Chambre{numero, lireEnum<TypeChambre>("Type", kNomsTypeChambre)});
            break;
        }
        case 4: {
            const auto id = lireTexte("Identifiant de la demande");
            const auto matricule = lireTexte("Matricule de l'etudiant");
            const double distance = lireNombre<double>("Distance du domicile (km)", 0.0, 20000.0);
            const auto situation = lireEnum<SituationSociale>("Situation sociale", kNomsSituation);
            g.ajouterDemande(DemandeLogement{id, matricule, distance, situation,
                                             lireNombre<double>("Moyenne (0-20)", 0.0, 20.0)});
            break;
        }
        case 5: {
            const auto rapport = Persistence::importerDemandes(lireLigne("Fichier CSV a importer"), g);
            if (!rapport.ok()) {
                std::cout << "Import refuse (aucune demande importee) :\n";
                for (const ErreurLigne& e : rapport.erreurs) std::cout << "  ligne " << e.ligne << " : " << e.cause << '\n';
            } else {
                const auto n = rapport.demandes.size();
                g.ajouterDemandes(rapport.demandes);
                std::cout << n << " demande(s) importee(s).\n";
            }
            break;
        }
        case 6: classer(g); break;
        case 7: {
            const auto politique = creerPolitique(lireLigne("Politique (sociale/equilibree/merite/merite_strict)"));
            const auto nouvelles = g.attribuer(*politique, lireDate("Date d'attribution"));
            for (const Attribution& a : nouvelles) {
                std::cout << "  " << a.id() << " : " << a.matricule() << " -> " << a.batimentId() << '/' << a.numeroChambre() << '\n';
            }
            std::cout << nouvelles.size() << " attribution(s) ; " << g.listeAttente().taille() << " demande(s) en attente.\n";
            break;
        }
        case 8: g.annulerDemande(lireTexte("Identifiant de la demande")); break;
        case 9: {
            const auto attribution = lireTexte("Identifiant de l'attribution");
            const auto date = lireDate("Date d'entree");
            const auto etat = lireEnum<EtatGeneral>("Etat des lieux", kNomsEtatGeneral);
            const auto& s = g.enregistrerEntree(attribution, date, etat, lireLigne("Observations (peut etre vide)"));
            std::cout << "Sejour " << s.id() << " cree.\n";
            break;
        }
        case 10: {
            const auto matricule = lireTexte("Matricule");
            const auto date = lireDate("Date de sortie");
            const auto etat = lireEnum<EtatGeneral>("Etat des lieux", kNomsEtatGeneral);
            g.enregistrerSortie(matricule, date, etat, lireLigne("Observations (peut etre vide)"));
            break;
        }
        case 11: {
            const auto sejour = lireTexte("Identifiant du sejour");
            const int mois = lireNombre<int>("Mois (1-12)", 1, 12);
            const int annee = lireNombre<int>("Annee", 2000, 2100);
            const auto& l = g.creerLoyer(sejour, mois, annee, Montant{lireNombre<long long>("Montant (FCFA)", 1, 100000000)});
            std::cout << "Loyer " << l.id() << " cree (" << l.du() << ").\n";
            break;
        }
        case 12: {
            const auto id = lireTexte("Identifiant du loyer");
            g.payerLoyer(id, Montant{lireNombre<long long>("Montant paye (FCFA)", 1, 100000000)});
            std::cout << "Reste du : " << g.trouverLoyer(id)->resteDu() << '\n';
            break;
        }
        case 13: {
            const auto sejour = lireTexte("Identifiant du sejour");
            const auto description = lireTexte("Description");
            std::cout << "Incident " << g.signalerIncident(sejour, description, lireDate("Date")).id() << " signale.\n";
            break;
        }
        case 14: g.avancerIncident(lireTexte("Identifiant de l'incident")); break;
        case 15: Rapports::afficherOccupation(std::cout, g); break;
        case 16: Rapports::afficherImpayes(std::cout, g); break;
        case 17: {
            const std::filesystem::path dossier = lireLigne("Dossier d'export (vide = dossier courant)");
            const auto base = dossier.empty() ? std::filesystem::path{"."} : dossier;
            Rapports::exporterOccupationCSV(base / "rapport_occupation.csv", g);
            Rapports::exporterImpayesCSV(base / "rapport_impayes.csv", g);
            std::cout << "Rapports exportes dans " << base.string() << '\n';
            break;
        }
        case 18:
            if (!donnees) {
                std::cout << "Aucun fichier de donnees : relancer avec --donnees FICHIER.\n";
            } else {
                Persistence::sauvegarder(g, *donnees);
                std::cout << "Donnees sauvegardees dans " << donnees->string() << '\n';
            }
            break;
        default: std::cout << "Choix inconnu.\n";
    }
}

}  // namespace

int main(int argc, char** argv) {
    std::optional<std::filesystem::path> campus;
    std::optional<std::filesystem::path> donnees;
    for (int i = 1; i < argc; ++i) {
        const std::string option = argv[i];
        if (option == "--aide") { afficherAide(); return 0; }
        if (option == "--version") { std::cout << kVersion << '\n'; return 0; }
        if ((option == "--campus" || option == "--donnees") && i + 1 < argc) {
            (option == "--campus" ? campus : donnees) = std::filesystem::path{argv[++i]};
        } else {
            std::cerr << "Option inconnue ou incomplete : " << option << "\n";
            afficherAide();
            return 1;
        }
    }

    try {
        VerificateurMatricule verificateur;
        if (campus) {
            verificateur = [matricules = chargerCampus(*campus)](const std::string& m) { return matricules.contains(m); };
        }
        GestionResidence gestion = (donnees && std::filesystem::exists(*donnees))
                                       ? Persistence::charger(*donnees, verificateur)
                                       : GestionResidence{verificateur};
        if (donnees && std::filesystem::exists(*donnees)) std::cout << "Donnees chargees depuis " << donnees->string() << '\n';

        while (true) {
            afficherMenu();
            const int choix = lireNombre<int>("Votre choix", 0, 18);
            if (choix == 0) break;
            try {
                executer(gestion, choix, donnees);
            } catch (const ErreurResidence& e) {
                std::cout << "Erreur : " << e.what() << '\n';
            }
        }
        if (donnees) {
            Persistence::sauvegarder(gestion, *donnees);
            std::cout << "Donnees sauvegardees dans " << donnees->string() << '\n';
        }
        return 0;
    } catch (const SaisieInterrompue&) {
        std::cerr << "\nSaisie interrompue : les modifications non sauvegardees sont perdues.\n";
        return 2;
    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << '\n';
        return 1;
    }
}
