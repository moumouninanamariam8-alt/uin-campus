#include "uincampus/etudiant.hpp"
#include <cassert>
#include <format>
#include <stdexcept>
#include <utility>
namespace uin {
Etudiant::Etudiant(Identite identite): Personne{EtatCivil{.nom = std::move(identite.nom), .prenom =
std::move(identite.prenom)}},
matricule_{std::move(identite.matricule)}
{
// la validation du nom et du prénom est faite par Personne
}
Etudiant::Etudiant(Identite identite, std::initializer_list<ResultatUE> resultats)
: Etudiant(std::move(identite))      // délégation : vérification de l'identité
{
for (const auto& [ue, note] : resultats) {
enregistrerResultat(ue, note);     // préserve l'invariant « un résultat par UE »
}
}
void Etudiant::enregistrerResultat(const UE& ue,Note note)
{
for (auto& resultat : resultats_) {
if (resultat.ue.code() == ue.code()) {
resultat.note = note;
return;
}
}
resultats_.push_back(ResultatUE{.ue = ue, .note = note});
}
// moyenne, creditsObtenus, creditsInscrits, mention : inchangées
double Etudiant::moyenne() const
{
assert(aDesResultats() && "Etudiant::moyenne() : aucun résultat");
double sommePonderee{0.0};
double sommeCoefficients{0.0};
for (const auto& [ue, note] : resultats_) {
sommePonderee += note.valeur() * ue.coefficient();
sommeCoefficients += ue.coefficient();
}
return sommePonderee / sommeCoefficients;
}
int Etudiant::creditsObtenus() const
{
int total{0};
for (const auto& [ue, note] : resultats_) {
if (note.estValidante()) {
total += ue.credits();
}
}
return total;
}
int Etudiant::creditsInscrits() const
{
int total{0};
for (const auto& resultat : resultats_) {
total += resultat.ue.credits();
}
return total;
}
Mention Etudiant::mention() const
{
return mentionPour(moyenne());
}
} // namespace uin
