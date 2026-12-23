#include "uincampus/residences/Persistence.hpp"

#include <algorithm>
#include <charconv>
#include <fstream>
#include <unordered_set>

namespace uin::residences {

namespace {

namespace fs = std::filesystem;

constexpr std::string_view kEntete = "#UIN-RESIDENCES;1";

std::vector<std::string> decouper(std::string_view ligne) {
    std::vector<std::string> champs;
    std::size_t debut = 0;
    while (true) {
        const std::size_t fin = ligne.find(';', debut);
        if (fin == std::string_view::npos) {
            champs.emplace_back(ligne.substr(debut));
            return champs;
        }
        champs.emplace_back(ligne.substr(debut, fin - debut));
        debut = fin + 1;
    }
}

void exigerChamps(const std::vector<std::string>& f, std::size_t n) {
    if (f.size() != n) {
        throw ErreurResidence("ligne '" + f[0] + "' : " + std::to_string(n) + " champs attendus, " +
                              std::to_string(f.size()) + " trouves");
    }
}

template <typename T>
T lireNombre(std::string_view champ, const std::string& texte) {
    T valeur{};
    const auto [p, ec] = std::from_chars(texte.data(), texte.data() + texte.size(), valeur);
    if (texte.empty() || ec != std::errc{} || p != texte.data() + texte.size()) {
        throw ErreurResidence(std::string(champ) + " invalide : '" + texte + "'");
    }
    return valeur;
}

std::string ecrireReel(double v) {
    char tampon[64];
    const auto [p, ec] = std::to_chars(tampon, tampon + sizeof tampon, v);
    return std::string(tampon, p);
}

bool lireBooleen(const std::string& texte) {
    if (texte == "1") return true;
    if (texte == "0") return false;
    throw ErreurResidence("booleen invalide (0 ou 1 attendu) : '" + texte + "'");
}

void ecrire(std::ostream& os, const GestionResidence& g) {
    os << kEntete << '\n';
    for (const Residence& r : g.residences()) {
        os << "R;" << r.id() << ';' << r.nom() << ';' << r.adresse() << '\n';
        for (const Batiment& b : r.batiments()) {
            os << "B;" << r.id() << ';' << b.id() << ';' << b.nom() << '\n';
            for (const Chambre& c : b.chambres()) {
                os << "C;" << b.id() << ';' << c.numero() << ';' << versTexte(c.type()) << ';'
                   << versTexte(c.etat()) << ';' << c.nombreOccupants() << '\n';
            }
        }
    }
    for (const DemandeLogement& d : g.demandes()) {
        os << "D;" << d.id() << ';' << d.matricule() << ';' << ecrireReel(d.distanceKm()) << ';'
           << versTexte(d.situation()) << ';' << ecrireReel(d.moyenne()) << ';' << versTexte(d.statut()) << '\n';
    }
    for (const Attribution& a : g.attributions()) {
        os << "A;" << a.id() << ';' << a.demandeId() << ';' << a.matricule() << ';' << a.batimentId() << ';'
           << a.numeroChambre() << ';' << dateVersTexte(a.date()) << ';' << (a.active() ? 1 : 0) << '\n';
    }
    for (const Sejour& s : g.sejours()) {
        os << "S;" << s.id() << ';' << s.attributionId() << ';' << s.matricule() << ';' << s.batimentId() << ';'
           << s.numeroChambre() << ';' << dateVersTexte(s.entree()) << ';'
           << (s.sortie() ? dateVersTexte(*s.sortie()) : std::string{}) << '\n';
    }
    for (const EtatDesLieux& e : g.etatsDesLieux()) {
        os << "E;" << e.id() << ';' << e.sejourId() << ';' << versTexte(e.type()) << ';' << dateVersTexte(e.date())
           << ';' << versTexte(e.etat()) << ';' << e.commentaire() << '\n';
    }
    for (const Loyer& l : g.loyers()) {
        os << "L;" << l.id() << ';' << l.sejourId() << ';' << l.mois() << ';' << l.annee() << ';'
           << l.du().valeur() << ';' << l.paye().valeur() << '\n';
    }
    for (const Incident& i : g.incidents()) {
        os << "I;" << i.id() << ';' << i.sejourId() << ';' << i.description() << ';' << dateVersTexte(i.date())
           << ';' << versTexte(i.statut()) << '\n';
    }
    for (const std::string& id : g.listeAttente().ids()) os << "W;" << id << '\n';
}

void traiterLigne(GestionResidence& g, ListeAttente& attente, const std::string& ligne) {
    const auto f = decouper(ligne);
    if (f[0].size() != 1) throw ErreurResidence("type de ligne inconnu : '" + f[0] + "'");
    switch (f[0][0]) {
        case 'R':
            exigerChamps(f, 4);
            g.ajouterResidence(Residence{f[1], f[2], f[3]});
            break;
        case 'B':
            exigerChamps(f, 4);
            g.ajouterBatiment(f[1], Batiment{f[2], f[3]});
            break;
        case 'C':
            exigerChamps(f, 6);
            g.ajouterChambre(f[1], Chambre{f[2], enumDepuisTexte(kNomsTypeChambre, "type de chambre", f[3]),
                                           enumDepuisTexte(kNomsEtatChambre, "etat de chambre", f[4]),
                                           lireNombre<int>("occupants", f[5])});
            break;
        case 'D':
            exigerChamps(f, 7);
            g.ajouterDemande(DemandeLogement{f[1], f[2], lireNombre<double>("distance", f[3]),
                                             enumDepuisTexte(kNomsSituation, "situation sociale", f[4]),
                                             lireNombre<double>("moyenne", f[5]),
                                             enumDepuisTexte(kNomsStatutDemande, "statut de demande", f[6])});
            break;
        case 'A':
            exigerChamps(f, 8);
            g.ajouterAttribution(Attribution{f[1], f[2], f[3], f[4], f[5], dateDepuisTexte(f[6]), lireBooleen(f[7])});
            break;
        case 'S':
            exigerChamps(f, 8);
            g.ajouterSejour(Sejour{f[1], f[2], f[3], f[4], f[5], dateDepuisTexte(f[6]),
                                   f[7].empty() ? std::nullopt : std::optional<Date>{dateDepuisTexte(f[7])}});
            break;
        case 'E':
            exigerChamps(f, 7);
            g.ajouterEtatDesLieux(EtatDesLieux{f[1], f[2], enumDepuisTexte(kNomsTypeEtat, "type d'etat", f[3]),
                                               dateDepuisTexte(f[4]),
                                               enumDepuisTexte(kNomsEtatGeneral, "etat general", f[5]), f[6]});
            break;
        case 'L':
            exigerChamps(f, 7);
            g.ajouterLoyer(Loyer{f[1], f[2], lireNombre<int>("mois", f[3]), lireNombre<int>("annee", f[4]),
                                 Montant{lireNombre<long long>("montant du", f[5])},
                                 Montant{lireNombre<long long>("montant paye", f[6])}});
            break;
        case 'I':
            exigerChamps(f, 6);
            g.ajouterIncident(Incident{f[1], f[2], f[3], dateDepuisTexte(f[4]),
                                       enumDepuisTexte(kNomsStatutIncident, "statut d'incident", f[5])});
            break;
        case 'W':
            exigerChamps(f, 2);
            attente.ajouter(f[1]);
            break;
        default:
            throw ErreurResidence("type de ligne inconnu : '" + f[0] + "'");
    }
}

void retirerRetourChariot(std::string& ligne) {
    if (!ligne.empty() && ligne.back() == '\r') ligne.pop_back();
}

}  // namespace

void Persistence::sauvegarder(const GestionResidence& gestion, const fs::path& chemin) {
    fs::path temporaire = chemin;
    temporaire += ".tmp";
    {
        std::ofstream sortie(temporaire, std::ios::trunc);
        if (!sortie) throw ErreurResidence(chemin.string() + " : ecriture impossible");
        ecrire(sortie, gestion);
        sortie.flush();
        if (!sortie) {
            sortie.close();
            std::error_code ignore;
            fs::remove(temporaire, ignore);
            throw ErreurResidence(chemin.string() + " : echec d'ecriture, ancien fichier conserve");
        }
    }
    std::error_code ec;
    fs::rename(temporaire, chemin, ec);
    if (ec) {
        std::error_code ignore;
        fs::remove(temporaire, ignore);
        throw ErreurResidence(chemin.string() + " : renommage impossible (" + ec.message() + ")");
    }
}

GestionResidence Persistence::charger(const fs::path& chemin, VerificateurMatricule verificateur) {
    std::ifstream entree(chemin);
    if (!entree) throw ErreurResidence(chemin.string() + " : fichier illisible ou inexistant");

    GestionResidence gestion(std::move(verificateur));
    ListeAttente attente;
    std::string ligne;
    std::size_t numero = 0;
    bool enteteLu = false;
    const auto echec = [&](std::size_t n, const std::string& cause) {
        return ErreurResidence(chemin.string() + ":" + std::to_string(n) + ": " + cause);
    };

    while (std::getline(entree, ligne)) {
        ++numero;
        retirerRetourChariot(ligne);
        if (ligne.empty()) continue;
        try {
            if (!enteteLu) {
                if (ligne != kEntete) throw ErreurResidence("en-tete absent ou version non geree");
                enteteLu = true;
            } else {
                traiterLigne(gestion, attente, ligne);
            }
        } catch (const ErreurResidence& e) {
            throw echec(numero, e.what());
        }
    }
    if (!enteteLu) throw echec(numero, "fichier vide");
    try {
        gestion.definirListeAttente(std::move(attente));
        gestion.verifierCoherence();
    } catch (const ErreurResidence& e) {
        throw echec(numero, e.what());
    }
    return gestion;
}

RapportImport Persistence::importerDemandes(const fs::path& chemin, const GestionResidence& gestion) {
    std::ifstream entree(chemin);
    if (!entree) throw ErreurResidence(chemin.string() + " : fichier illisible ou inexistant");

    RapportImport rapport;
    std::unordered_set<std::string> ids;
    std::unordered_set<std::string> matricules;
    std::string ligne;
    std::size_t numero = 0;
    bool premiereLigne = true;
    while (std::getline(entree, ligne)) {
        ++numero;
        retirerRetourChariot(ligne);
        if (numero == 1 && ligne.starts_with("\xEF\xBB\xBF")) ligne.erase(0, 3);  // BOM
        if (ligne.empty()) continue;
        const bool estEntete = premiereLigne && ligne.starts_with("id;");
        premiereLigne = false;
        if (estEntete) continue;
        try {
            auto f = decouper(ligne);
            if (f.size() != 5) {
                throw ErreurResidence("5 champs attendus (id;matricule;distanceKm;situation;moyenne), " +
                                      std::to_string(f.size()) + " trouves");
            }
            std::ranges::replace(f[2], ',', '.');  // virgule decimale acceptee
            std::ranges::replace(f[4], ',', '.');
            DemandeLogement d{f[0], f[1], lireNombre<double>("distance", f[2]),
                              enumDepuisTexte(kNomsSituation, "situation sociale", f[3]),
                              lireNombre<double>("moyenne", f[4])};
            if (const auto refus = gestion.refusDemande(d)) throw ErreurResidence(*refus);
            if (!ids.insert(d.id()).second) throw ErreurResidence("identifiant en double dans le fichier");
            if (!matricules.insert(d.matricule()).second) throw ErreurResidence("etudiant en double dans le fichier");
            rapport.demandes.push_back(std::move(d));
        } catch (const ErreurResidence& e) {
            rapport.erreurs.push_back({numero, e.what()});
        }
    }
    return rapport;
}

}  // namespace uin::residences
