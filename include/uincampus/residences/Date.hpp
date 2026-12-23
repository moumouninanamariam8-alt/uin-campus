#pragma once
#include <chrono>
#include <optional>
#include <string>
#include <string_view>
namespace uin::residences {
// Une date du calendrier (année, mois, jour), fournie par la bibliothèque standard C++20.
using Date = std::chrono::year_month_day;
// Crée une date valide (années 1 à 9999). Lance ErreurResidence si elle n'existe pas.
[[nodiscard]] Date creerDate(int annee, unsigned mois, unsigned jour);
// Lit un texte « AAAA-MM-JJ ». Répond « rien » si le texte est mal écrit ou si la date n'existe pas.
[[nodiscard]] std::optional<Date> texteVersDate(std::string_view texte);
// Écrit une date au format « AAAA-MM-JJ ».
[[nodiscard]] std::string dateVersTexte(const Date& date);
// Nombre de jours de `debut` à `fin` (négatif si `fin` est avant `debut`). Dates valides exigées.
[[nodiscard]] long joursEntre(const Date& debut, const Date& fin) noexcept;
// Comme texteVersDate, mais lance ErreurResidence si le texte est invalide.
[[nodiscard]] Date dateDepuisTexte(std::string_view texte);
// Date du jour (heure UTC).
[[nodiscard]] Date aujourdhui();
}  // namespace uin::residences
