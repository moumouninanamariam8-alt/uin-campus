#include "uincampus/uincampus.hpp"
#include <cstdlib>
#include <exception>
#include <format>
#include <print>
#include <span>
#include <string>
#include <memory>
#include <vector>
#include <string_view>
namespace {
enum class Suite { Continuer, Terminer, Erreur };


// afficherAide et traiterOptions : inchangées (chapitre 6)
Suite
traiterOptions(std::span<char*> args) {

return Suite::Continuer;
}
[[nodiscard]] uin::EtatCivil saisirEtatCivil()
{
return {
.nom = uin::lireTexteNonVide(" Nom : "),
.prenom = uin::lireTexteNonVide(" Prénom : "),
};
}
[[nodiscard]] uin::Grade saisirGrade()
{
std::println(" 1. Assistant 2. Maître-assistant 3. Maître de conférences 4.Professeur");
return static_cast<uin::Grade>(uin::lireEntier(" Grade (1 à 4) : ", 1, 4) - 1);
}
/// Affiche le rôle et le nom d'un signataire, quel que soit son type de personne.
void afficherSignataire(std::string_view role, const uin::Personne& personne)
{
std::println("{:<26} {}", role,personne.nomComplet(), personne.statut() );
// attention : type statique : Personne
}
void afficherReleve(const uin::Etudiant& etudiant,
                    const uin::Enseignant& responsable,
                    const uin::Administratif& agent)
{
std::println("\n{:=<72}", "");
std::println("Relevé de notes — {} ({})", etudiant.nomComplet(), etudiant.matricule());
std::println("{:=<72}", "");
std::println("{:<8} {:<30} {:>5} {:>8} {:>6} {}","Code", "Intitulé", "Coef", "Crédits", "Note", "Statut");
std::println("{:-<72}", "");

for (const auto& [ue, note] : etudiant.resultats()) {
std::println("{:<8} {:<30} {:>5} {:>8} {:>6.2f} {}",ue.code(), ue.intitule(), ue.coefficient(), ue.credits(),note.valeur(), note.estValidante() ? "Validée" : "Non validée");
}
std::println("{:-<72}", "");
if (etudiant.aDesResultats()) {
std::println("Moyenne : {:.2f} Crédits : {} / {} Mention : {}",uin::arrondir(etudiant.moyenne()),etudiant.creditsObtenus(), etudiant.creditsInscrits(),uin::libelle(etudiant.mention()));
}
std::println("{:-<72}", "");
afficherSignataire("Visa du responsable :", responsable);
afficherSignataire("Établi par :", agent);
}
[[nodiscard]] uin::UE saisirUE(int numero)
{
std::println("\nUE {}", numero);
std::string code = uin::lireTexteNonVide(" Code : ");
std::string intitule = uin::lireTexteNonVide(" Intitulé : ");
const int credits = uin::lireEntier(" Crédits (1 à 30) : ", 1, 30);
const int coefficient =uin::lireEntier(" Coefficient (1 à 10, 0 = égal aux crédits) : ", 0, 10);
if (coefficient == 0) {
return uin::UE{std::move(code), std::move(intitule), credits};
}
return uin::UE{std::move(code), std::move(intitule), credits,static_cast<double>(coefficient)};
}
struct UEPlanifiee {
uin::UE ue;
std::unique_ptr<uin::ModeEvaluation> evaluation;
};
// possède un mode de type
[[nodiscard]] std::unique_ptr<uin::ModeEvaluation> saisirModeEvaluation()
{
std::println(" Mode d'evaluation : 1. Examen seul 2. Controle continu + examen 3. Moyenne de devoirs");
switch (uin::lireEntier(" Choix (1 à 3) : ", 1, 3)) {
case 1:
return std::make_unique<uin::ExamenSeul>();
case 2: {
const int pourcentage = uin::lireEntier(" Poids du contrôle continu en % (10 à 90) : ", 10, 90);
return std::make_unique<uin::ControleContinuEtExamen>(pourcentage / 100.0);
}
default: {
const int nombre = uin::lireEntier(" Nombre de devoirs (2 à 10) : ", 2, 10);
return std::make_unique<uin::MoyenneDesDevoirs>(nombre);
}
}
}
[[nodiscard]] uin::Note saisirNoteFinale(const UEPlanifiee& planifiee)
{
const auto& [ue, evaluation] = planifiee;
std::vector<uin::Note> epreuves;
epreuves.reserve(evaluation->nombreEpreuves());
for (std::size_t k{0}; k < evaluation->nombreEpreuves(); ++k) {
epreuves.emplace_back(uin::lireNote(
std::format(" {} — {} : ", ue.code(), evaluation->libelleEpreuve(k))));
}
return evaluation->noteFinale(epreuves);
}
// liaison dynamique : le calcul du bon mode
void afficherAnnuaire(std::span<const uin::Personne* const> personnes)
{
std::println("\n{:=<64}", "");
std::println("Annuaire ({} personnes)", personnes.size());
std::println("{:=<64}", "");
for (const uin::Personne* p : personnes) {
std::println("{:<26}{}", p->statut(), p->nomComplet());
// liaison dynamique
}
}
} // namespace
int main(int argc, char* argv[])
{
switch (traiterOptions(std::span{argv, static_cast<std::size_t>(argc)})) {
case Suite::Terminer: return EXIT_SUCCESS;
case Suite::Erreur:
return EXIT_FAILURE;
case Suite::Continuer: break;
}
try {
std::println("UIN-Campus {} — Relevé d'un étudiant\n", uin::version());
std::println("\nResponsable pédagogique");
uin::EtatCivil etatCivilResponsable = saisirEtatCivil();
const uin::Grade grade = saisirGrade();
const uin::Enseignant responsable{
std::move(etatCivilResponsable), grade, uin::lireTexteNonVide("Spécialité :")};
std::println("\nAgent de scolarité");
const uin::Administratif agent{
saisirEtatCivil(), "Scolarité", uin::lireTexteNonVide("Fonction : ")};
// 1. Programme du semestre : UE et modes d'évaluation
const int nbUE = uin::lireEntier("Nombre d'UE du semestre (1 à 30) : ", 1, 30);
std::vector<UEPlanifiee> programme;
programme.reserve(static_cast<std::size_t>(nbUE));
for (int i{1}; i <= nbUE; ++i) {
programme.push_back(UEPlanifiee{saisirUE(i), saisirModeEvaluation()});
}
std::println("\nProgramme du semestre :");
for (const auto& [ue, evaluation] : programme) {
std::println(" {:<8} {:<30} {}", ue.code(), ue.intitule(), evaluation->description());
}
const int nbEtudiants = uin::lireEntier("Nombre d'etudiants (1 a 100) : ", 1,100);
// 2. Étudiants : saisie des notes d'épreuves, calcul de la note finale de chaque UE
std::vector<uin::Etudiant> etudiants;
etudiants.reserve(static_cast<std::size_t> (nbEtudiants));
for (int i{1}; i <= nbEtudiants; ++i) {
uin::Etudiant etudiant{{
.matricule = uin::lireTexteNonVide("Matricule : "),
.nom = uin::lireTexteNonVide("Nom : "),
.prenom = uin::lireTexteNonVide("Prénom : "),
}};
for (const UEPlanifiee& planifiee : programme) {
etudiant.enregistrerResultat(planifiee.ue, saisirNoteFinale(planifiee));
}
etudiants.push_back(std::move(etudiant));
// ... inscription : inchangée
}
// 3. Relevés, classement, puis annuaire
for (const uin::Etudiant& e : etudiants) {
afficherReleve(e, responsable, agent);
}
// ... relevés et classement : inchangés
std::vector<const uin::Personne*> annuaire{&responsable, &agent};
for (const uin::Etudiant& e : etudiants) {
annuaire.push_back(&e);
}
afficherAnnuaire(annuaire);
} catch (const std::exception& e) {
std::println(stderr, "Erreur : {}", e.what());
return EXIT_FAILURE;
}
 return EXIT_SUCCESS;
}
