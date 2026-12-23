#pragma once
#include <cstddef>
#include <optional>
#include <string>
#include <string_view>
#include <vector>
#include "uincampus/residences/Date.h"
#include "uincampus/residences/Residence.h"
#include "uincampus/residences/Sejour.h"
namespace uin::residences {
enum class TypeEtatDesLieux { Entree, Sortie };
// Du meilleur au pire : l'ordre des valeurs compte (Bon < Usage < Degrade).
enum class EtatElement { Bon, Usage, Degrade };
// Donnent le texte à afficher.
[[nodiscard]] std::string_view texte(TypeEtatDesLieux type) noexcept;
[[nodiscard]] std::string_view texte(EtatElement etat) noexcept;
// Rôle : le constat de l'état d'un élément de la chambre (lit, fenêtre, porte...).
// Invariant : aucun par lui-même. C'est EtatDesLieux qui vérifie que le nom de l'élément
// n'est pas vide et n'apparaît pas deux fois. La remarque peut rester vide ("").
struct Observation {
std::string element;
EtatElement etat{EtatElement::Bon};
std::string remarque;
};
// Rôle : la fiche d'état des lieux d'une chambre, à l'entrée ou à la sortie d'un étudiant.
// Elle retient l'étudiant (matricule) et la chambre (emplacement) par identifiants.
// Invariants :
// - le matricule, le code du bâtiment et le numéro de chambre ne sont jamais vides ;
// - la date est une date valide ;
// - chaque observation a un nom d'élément non vide, et deux observations n'ont jamais
// le même nom d'élément (la comparaison tient compte des majuscules).
class EtatDesLieux {
public:
EtatDesLieux(std::string matricule, EmplacementChambre emplacement, TypeEtatDesLieux type,
Date date); // lance ErreurResidence si invalide
[[nodiscard]] const std::string& matricule() const noexcept { return matricule_; }
[[nodiscard]] const EmplacementChambre& emplacement() const noexcept { return emplacement_; }
[[nodiscard]] TypeEtatDesLieux type() const noexcept { return type_; }
[[nodiscard]] const Date& date() const noexcept { return date_; }
[[nodiscard]] const std::vector<Observation>& observations() const noexcept {
return observations_;
}
// Lance ErreurResidence si le nom de l'élément est vide ou déjà constaté.
// En cas d'erreur, la fiche n'est pas modifiée.
void ajouterObservation(Observation observation);
// État constaté pour un élément (ou rien s'il n'a pas été constaté).
[[nodiscard]] std::optional<EtatElement> etatDe(std::string_view element) const noexcept;
// Noms des éléments constatés « Degrade », dans l'ordre de la fiche.
[[nodiscard]] std::vector<std::string> elementsDegrades() const;
[[nodiscard]] std::size_t nombreElementsDegrades() const noexcept;
private:
std::string matricule_;
EmplacementChambre emplacement_;
TypeEtatDesLieux type_;
Date date_;
std::vector<Observation> observations_;
};
// Fiche d'entrée d'un séjour : mêmes étudiant, chambre, et date d'entrée que le séjour.
[[nodiscard]] EtatDesLieux etatDesLieuxEntree(const Sejour& sejour);
// Fiche de sortie d'un séjour : date de sortie du séjour.
// Lance ErreurResidence si le séjour est encore en cours.
[[nodiscard]] EtatDesLieux etatDesLieuxSortie(const Sejour& sejour);
// Compare une fiche d'entrée et une fiche de sortie : donne les noms des éléments dont l'état
// est PIRE à la sortie qu'à l'entrée. Seuls les éléments constatés aux deux dates comptent.
// Lance ErreurResidence si les deux fiches ne se correspondent pas (types, étudiant, chambre,
// ou sortie avant l'entrée).
[[nodiscard]] std::vector<std::string> elementsDeteriores(const EtatDesLieux& entree,
const EtatDesLieux& sortie);
}
// namespace uin::residences
