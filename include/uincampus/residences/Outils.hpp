#pragma once
// Fonctions communes attendues par les fichiers de gestion (ajout).
#include <array>
#include <compare>
#include <cstddef>
#include <string>
#include <string_view>
#include <utility>
#include "uincampus/residences/ErreurResidence.hpp"

namespace uin::residences {

template <typename E, std::size_t N>
[[nodiscard]] std::string enumVersTexte(
    const std::array<std::pair<E, std::string_view>, N>& noms, E valeur) {
    for (const auto& [v, nom] : noms) {
        if (v == valeur) return std::string(nom);
    }
    throw ErreurResidence("valeur d'enumeration inconnue");
}

template <typename E, std::size_t N>
[[nodiscard]] E enumDepuisTexte(const std::array<std::pair<E, std::string_view>, N>& noms,
                                std::string_view quoi, std::string_view texte) {
    for (const auto& [v, nom] : noms) {
        if (nom == texte) return v;
    }
    throw ErreurResidence(std::string(quoi) + " inconnu : '" + std::string(texte) + "'");
}

// Texte obligatoire, sans ';' ni saut de ligne (fichiers CSV).
inline void validerTexte(std::string_view quoi, std::string_view texte) {
    if (texte.find_first_not_of(" \t") == std::string_view::npos ||
        texte.find_first_of(";\r\n") != std::string_view::npos) {
        throw ErreurResidence(std::string(quoi) + " invalide");
    }
}

}  // namespace uin::residences
