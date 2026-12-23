#pragma once
#include <algorithm>
#include <cctype>
#include <string_view>
namespace uin::residences {
// Vrai si le texte est vide ou ne contient que des espaces.
[[nodiscard]] inline bool estVideOuBlanc(std::string_view valeur) noexcept {
return std::ranges::all_of(
valeur, [](unsigned char c) { return std::isspace(c) != 0; });
}
}
// namespace uin::residences
