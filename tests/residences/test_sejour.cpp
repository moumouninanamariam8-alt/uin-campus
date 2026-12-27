#include "uincampus/residences/GestionResidence.hpp"
#include "uincampus/residences/Persistence.hpp"
#include "uincampus/residences/Rapports.hpp"
#include "verif.hpp"

#include <filesystem>
#include <fstream>
#include <sstream>

using namespace uin::residences;
using verif::exiger;
using verif::exigerErreur;

namespace {

GestionResidence installation() {
    GestionResidence g;
    g.ajouterResidence(Residence{"R1", "Residence Centrale", "Niamey"});
    g.ajouterBatiment("R1", Batiment{"B1", "Bloc A"});
    g.ajouterChambre("B1", Chambre{"101", TypeChambre::Simple});
    return g;
}

// Un etudiant logé (demande, attribution, entree) : renvoie l'id du sejour.
std::string loger(GestionResidence& g, const std::string& idDemande, const std::string& matricule) {
    g.ajouterDemande(DemandeLogement{idDemande, matricule, 100.0, SituationSociale::Difficile, 13.0});
    const auto attributions = g.attribuer(*creerPolitique("equilibree"), dateDepuisTexte("2026-10-01"));
    exiger(!attributions.empty(), "attribution attendue");
    return g.enregistrerEntree(attributions.front().id(), dateDepuisTexte("2026-10-02"), EtatGeneral::Bon, "RAS").id();
}

std::filesystem::path fichierTemporaire(const std::string& nom) {
    return std::filesystem::temp_directory_path() / ("uin_residences_" + nom);
}

}  // namespace

int main() {
    verif::Verification v;

    v.cas("entree puis sortie : etats des lieux et chambre liberee", [] {
        auto g = installation();
        loger(g, "D1", "M1");
        exiger(g.trouverChambre("B1", "101")->nombreOccupants() ==1, "chambre occupee");
        g.enregistrerSortie("M1", dateDepuisTexte("2027-06-30"), EtatGeneral::Moyen, "traces");
        exiger(g.trouverChambre("B1", "101")->nombreOccupants() ==0, "chambre liberee");
        exiger(g.etatsDesLieux().size() == 2, "un etat a l'entree, un a la sortie");
        exiger(!g.sejours().front().actif(), "sejour termine");
    });

    v.cas("sortie puis reattribution : la chambre liberee sert la liste d'attente", [] {
        auto g = installation();
        loger(g, "D1", "M1");
        g.ajouterDemande(DemandeLogement{"D2", "M2", 50.0, SituationSociale::Moyenne, 11.0});
        const auto politique = creerPolitique("equilibree");
        exiger(g.attribuer(*politique, dateDepuisTexte("2026-10-03")).empty(), "plus de place");
        exiger(g.listeAttente().contient("D2"), "D2 attend");
        g.enregistrerSortie("M1", dateDepuisTexte("2027-06-30"), EtatGeneral::Bon, "RAS");
        const auto attributions = g.attribuer(*politique, dateDepuisTexte("2027-07-01"));
        exiger(attributions.size() == 1 && attributions[0].matricule() == "M2", "M2 obtient la chambre");
        exiger(g.listeAttente().vide(), "liste d'attente videe");
    });

    v.cas("ERREUR : sortie sans sejour actif refusee", [] {
        auto g = installation();
        exigerErreur<ErreurResidence>(
            [&] { g.enregistrerSortie("M1", dateDepuisTexte("2027-01-01"), EtatGeneral::Bon, "RAS"); }, "aucun sejour");
    });

    v.cas("ERREUR : sortie anterieure a l'entree refusee, rien ne change", [] {
        auto g = installation();
        loger(g, "D1", "M1");
        exigerErreur<ErreurResidence>(
            [&] { g.enregistrerSortie("M1", dateDepuisTexte("2026-09-01"), EtatGeneral::Bon, "RAS"); }, "date");
        exiger(g.trouverChambre("B1", "101")->nombreOccupants() ==1 && g.sejours().front().actif(), "etat inchange");
    });

    v.cas("loyer : payer exactement le du solde le loyer (limite)", [] {
        auto g = installation();
        const auto sejour = loger(g, "D1", "M1");
        const auto id = g.creerLoyer(sejour, 10, 2026, Montant{15000}).id();
        g.payerLoyer(id, Montant{10000});
        exiger(g.impayes().size() == 1 && g.trouverLoyer(id)->resteDu() == Montant{5000}, "reste 5 000");
        g.payerLoyer(id, Montant{5000});
        exiger(g.impayes().empty() && g.trouverLoyer(id)->estSolde(), "solde");
    });

    v.cas("ERREUR : paiement superieur au reste, montant negatif, loyer en double", [] {
        auto g = installation();
        const auto sejour = loger(g, "D1", "M1");
        const auto id = g.creerLoyer(sejour, 10, 2026, Montant{15000}).id();
        exigerErreur<ErreurResidence>([&] { g.payerLoyer(id, Montant{15001}); }, "trop paye");
        exigerErreur<ErreurResidence>([] { Montant m{-5}; }, "montant negatif");
        exigerErreur<ErreurResidence>([&] { g.creerLoyer(sejour, 10, 2026, Montant{15000}); }, "doublon de periode");
        exiger(g.trouverLoyer(id)->paye() == Montant{}, "rien paye");
    });

    v.cas("montant : operateurs et affichage 12 500 FCFA", [] {
        std::ostringstream os;
        os << (Montant{10000} + Montant{2500});
        exiger(os.str() == "12 500 FCFA", "affichage : " + os.str());
        exiger(Montant{3} < Montant{4}, "comparaison");
    });

    v.cas("ALLER-RETOUR fichier : sauvegarde puis rechargement identiques", [] {
        auto g = installation();
        const auto sejour = loger(g, "D1", "M1");
        g.creerLoyer(sejour, 10, 2026, Montant{15000});
        g.signalerIncident(sejour, "fuite d'eau", dateDepuisTexte("2026-11-02"));
        g.ajouterDemande(DemandeLogement{"D2", "M2", 12.5, SituationSociale::Favorable, 17.25});
        g.attribuer(*creerPolitique("sociale"), dateDepuisTexte("2026-11-03"));  // D2 -> liste d'attente

        const auto f1 = fichierTemporaire("a.csv");
        const auto f2 = fichierTemporaire("b.csv");
        Persistence::sauvegarder(g, f1);
        const auto relu = Persistence::charger(f1);
        Persistence::sauvegarder(relu, f2);

        std::ifstream a(f1), b(f2);
        std::stringstream sa, sb;
        sa << a.rdbuf();
        sb << b.rdbuf();
        exiger(!sa.str().empty() && sa.str() == sb.str(), "les deux fichiers different");
        exiger(relu.listeAttente().contient("D2") && relu.loyers().size() == 1, "contenu restaure");
        std::filesystem::remove(f1);
        std::filesystem::remove(f2);
    });

    v.cas("ERREUR : fichier corrompu refuse avec fichier:ligne:cause", [] {
        const auto f = fichierTemporaire("corrompu.csv");
        { std::ofstream(f) << "#UIN-RESIDENCES;1\nR;R1;Centrale;Niamey\nC;B9;101;simple;disponible;0\n"; }
        try {
            [[maybe_unused]] auto g = Persistence::charger(f);
            throw std::runtime_error("chargement accepte a tort");
        } catch (const ErreurResidence& e) {
            const std::string m = e.what();
            exiger(m.find(":3:") != std::string::npos && m.find("B9") != std::string::npos, "message : " + m);
        }
        std::filesystem::remove(f);
    });

    v.cas("ERREUR : occupants incoherents avec les attributions refuses au chargement", [] {
        const auto f = fichierTemporaire("incoherent.csv");
        {
            std::ofstream(f) << "#UIN-RESIDENCES;1\nR;R1;Centrale;Niamey\nB;R1;B1;Bloc A\nC;B1;101;simple;disponible;1\n";
        }
        exigerErreur<ErreurResidence>([&] { [[maybe_unused]] auto g = Persistence::charger(f); }, "incoherence");
        std::filesystem::remove(f);
    });

    v.cas("import de demandes : erreurs par ligne, rien d'importe si une ligne est invalide", [] {
        GestionResidence g{[](const std::string& m) { return m != "XXX"; }};
        const auto f = fichierTemporaire("import.csv");
        {
            std::ofstream(f) << "id;matricule;distanceKm;situation;moyenne\n"
                                "D1;M1;120,5;difficile;14,5\n"
                                "D2;XXX;10;moyenne;12\n"
                                "D3;M3;10;inconnue;12\n";
        }
        const auto rapport = Persistence::importerDemandes(f, g);
        exiger(!rapport.ok() && rapport.erreurs.size() == 2, "deux lignes en erreur");
        exiger(rapport.erreurs[0].ligne == 3 && rapport.erreurs[1].ligne == 4, "numeros de ligne");
        exiger(rapport.demandes.size() == 1 && rapport.demandes[0].distanceKm() == 120.5, "virgule decimale lue");
        std::filesystem::remove(f);
    });

    v.cas("export CSV : BOM, point-virgule, virgule decimale", [] {
        auto g = installation();
        loger(g, "D1", "M1");
        const auto f = fichierTemporaire("occupation.csv");
        Rapports::exporterOccupationCSV(f, g);
        std::ifstream in(f, std::ios::binary);
        std::stringstream s;
        s << in.rdbuf();
        const std::string t = s.str();
        exiger(t.starts_with("\xEF\xBB\xBF"), "BOM absent");
        exiger(t.find("R1;Residence Centrale;1;1;1;100,0") != std::string::npos, "ligne attendue absente : " + t);
        std::filesystem::remove(f);
    });

    return v.bilan();
}
