#pragma once
#include <optional>
#include <string>
#include "uincampus/residences/Date.h"
#include "uincampus/residences/Residence.h"
namespace uin::residences {
// Rôle : le séjour d'un étudiant dans une chambre, de sa date d'entrée à sa date de sortie.
// Il retient l'étudiant par son matricule et la chambre par son emplacement (identifiants).
// Invariants :
// - le matricule, le code du bâtiment et le numéro de chambre ne sont jamais vides ;
// - la date d'entrée est une date valide ;
// - si la date de sortie existe, elle est valide et n'est pas avant la date d'entrée.
class Sejour {
public:
Sejour(std::string matricule, EmplacementChambre emplacement, Date dateEntree);
[[nodiscard]] const std::string& matricule() const noexcept { return matricule_; }
[[nodiscard]] const EmplacementChambre& emplacement() const noexcept { return emplacement_; }
[[nodiscard]] const Date& dateEntree() const noexcept { return dateEntree_; }
[[nodiscard]] const std::optional<Date>& dateSortie() const noexcept { return dateSortie_; }
[[nodiscard]] bool estEnCours() const noexcept { return !dateSortie_.has_value(); }
// Vrai si l'étudiant habite la chambre ce jour-là (jours d'entrée et de sortie compris).
[[nodiscard]] bool estActifLe(const Date& jour) const noexcept;
// Durée en jours. Si le séjour est en cours, on compte jusqu'à `aujourdhui`.
// Lance ErreurResidence si la date de fin calculée est invalide ou avant l'entrée.
[[nodiscard]] long dureeEnJours(const Date& aujourdhui) const;
// Termine le séjour. Lance ErreurResidence s'il est déjà terminé ou si la date est
// invalide ou avant l'entrée. En cas d'erreur, le séjour n'est pas modifié.
void terminer(const Date& dateSortie);
private:
std::string matricule_;
EmplacementChambre emplacement_;
Date dateEntree_;
std::optional<Date> dateSortie_;
};
// Enregistre l'entrée d'un étudiant : le loge dans la chambre et crée son séjour.
// Lance ErreurResidence si le séjour est invalide, si l'étudiant est déjà logé dans la
// résidence, ou si la chambre n'existe pas ou ne peut pas l'accueillir.
// Garantie forte : en cas d'erreur, rien n'est modifié.
[[nodiscard]] Sejour enregistrerEntree(Residence& residence, std::string matricule,
const EmplacementChambre& emplacement,
const Date& dateEntree);
// Enregistre la sortie : termine le séjour et libère la place dans la chambre.
// Lance ErreurResidence si le séjour est déjà terminé, si la date est invalide ou avant
// l'entrée, ou si l'étudiant n'est plus dans la chambre.
// Garantie forte : en cas d'erreur, ni le séjour ni la chambre ne sont modifiés.
void enregistrerSortie(Residence& residence, Sejour& sejour, const Date& dateSortie);
}
// namespace uin::residences
