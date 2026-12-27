#include "uincampus/residences/Date.hpp"
#include <algorithm>
#include <cctype>
#include <charconv>
#include <iomanip>
#include <sstream>
#include <system_error>
#include "uincampus/residences/ErreurResidence.hpp"
namespace uin::residences {
namespace {
// Lit un nombre écrit uniquement avec des chiffres. Faux si le morceau est vide ou mal écrit.
bool lireEntier(std::string_view morceau, int& valeur) noexcept {
const bool tousChiffres = !morceau.empty()
&& std::ranges::all_of(morceau, [](unsigned char c) { return std::isdigit(c) != 0; });
if (!tousChiffres) {
return false;
}
const char* fin = morceau.data() + morceau.size();
const auto resultat = std::from_chars(morceau.data(), fin, valeur);
return resultat.ec == std::errc{} && resultat.ptr == fin;
}
}// namespace
Date creerDate(int annee, unsigned mois, unsigned jour) {
const bool dansLesLimites = annee >= 1 && annee <= 9999 && mois >= 1 && mois <= 12
&& jour >= 1 && jour <= 31;
const Date date = dansLesLimites
? Date{std::chrono::year{annee}, std::chrono::month{mois}, std::chrono::day{jour}}
: Date{};
if (!dansLesLimites || !date.ok()) {
throw ErreurResidence{"Date invalide : " + std::to_string(annee) + "-"
+ std::to_string(mois) + "-" + std::to_string(jour) + "."};
}
return date;
}
std::optional<Date> texteVersDate(std::string_view texte) {
if (texte.size() != 10 || texte[4] != '-' || texte[7] != '-') {
return std::nullopt;
}
int annee = 0;
int mois = 0;
int jour = 0;
if (!lireEntier(texte.substr(0, 4), annee) || !lireEntier(texte.substr(5, 2), mois)
|| !lireEntier(texte.substr(8, 2), jour)) {
return std::nullopt;
}
if (annee < 1 || mois < 1 || mois > 12 || jour < 1 || jour > 31) {
return std::nullopt;
}
const Date date{std::chrono::year{annee}, std::chrono::month{static_cast<unsigned>(mois)},
std::chrono::day{static_cast<unsigned>(jour)}};
if (!date.ok()) {
return std::nullopt;
}
return date;
}
std::string dateVersTexte(const Date& date) {
std::ostringstream flux;
flux << std::setfill('0') << std::setw(4) << static_cast<int>(date.year()) << '-'
<< std::setw(2) << static_cast<unsigned>(date.month()) << '-'
<< std::setw(2) << static_cast<unsigned>(date.day());
return flux.str();
}
long joursEntre(const Date& debut, const Date& fin) noexcept {
const auto ecart = std::chrono::sys_days{fin} - std::chrono::sys_days{debut};
return static_cast<long>(ecart.count());
}
Date aujourdhui() {
    return Date{std::chrono::floor<std::chrono::days>(std::chrono::system_clock::now())};
}

Date dateDepuisTexte(std::string_view texte) {
const auto date = texteVersDate(texte);
if (!date) {
throw ErreurResidence{"Date invalide : " + std::string{texte}};
}
return *date;
}
}// namespace uin::residences
