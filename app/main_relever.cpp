#include "uincampus/uincampus.hpp"
#include <cstdlib>
#include <exception>
#include <format>
#include <print>
#include <span>
#include <string>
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
std::println("{:<26}{}", role,
personne.nomComplet());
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
const int coefficient = uin::lireEntier(" Coefficient (1 à 10, 0 = égal aux crédits) : ", 0, 10);
if (coefficient == 0) {
return uin::UE{std::move(code), std::move(intitule), credits};
}
return uin::UE{std::move(code), std::move(intitule), credits,static_cast<double>(coefficient)};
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
// Dans une liste entre accolades, les initialiseurs sont évalués dans l'ordre :
// les questions sont posées de haut en bas.
uin::Etudiant etudiant{{
.matricule = uin::lireTexteNonVide("Matricule : "),
.nom = uin::lireTexteNonVide("Nom : "),
.prenom = uin::lireTexteNonVide("Prénom : "),
}};
const int nbUE = uin::lireEntier("Nombre d'UE (1 à 30) : ", 1, 30);
for (int i{1}; i <= nbUE; ++i) {
const uin::UE ue = saisirUE(i);
etudiant.enregistrerResultat(ue, uin::Note{uin::lireNote(" Note : ")});
}
afficherReleve(etudiant, responsable, agent);
} catch (const std::exception& e) {
std::println(stderr, "Erreur : {}", e.what());
return EXIT_FAILURE;
}
 return EXIT_SUCCESS;
}
