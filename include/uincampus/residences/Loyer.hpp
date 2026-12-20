#pragma once
#include "uincampus/residences/Chambre.hpp"

#include <iosfwd>
#include <string>

namespace uin::residences {

/// Montant en francs CFA entiers (jamais un double). Objet valeur.
/// Invariant : montant >= 0. Operateurs : <=>, ==, +, - (la soustraction refuse un resultat < 0), <<.
class Montant {
public:
    Montant() noexcept = default;
    explicit Montant(long long cfa);

    [[nodiscard]] long long valeur() const noexcept { return cfa_; }

    [[nodiscard]] auto operator<=>(const Montant&) const noexcept = default;
    [[nodiscard]] Montant operator+(const Montant& autre) const;
    [[nodiscard]] Montant operator-(const Montant& autre) const;

private:
    long long cfa_{0};
};

/// Affiche par exemple « 12 500 FCFA ».
std::ostream& operator<<(std::ostream& os, const Montant& montant);

/// Loyer mensuel d'un sejour.
/// Invariants : mois dans [1 ; 12] ; annee dans [2000 ; 2100] ; du > 0 ; paye <= du.
class Loyer {
public:
    Loyer(std::string id, std::string sejourId, int mois, int annee, Montant du,
          Montant paye = Montant{});

    [[nodiscard]] const std::string& id() const noexcept { return id_; }
    [[nodiscard]] const std::string& sejourId() const noexcept { return sejourId_; }
    [[nodiscard]] int mois() const noexcept { return mois_; }
    [[nodiscard]] int annee() const noexcept { return annee_; }
    [[nodiscard]] Montant du() const noexcept { return du_; }
    [[nodiscard]] Montant paye() const noexcept { return paye_; }
    [[nodiscard]] Montant resteDu() const { return du_ - paye_; }
    [[nodiscard]] bool estSolde() const noexcept { return paye_ == du_; }

    /// @throws ErreurResidence si le montant est nul ou depasse le reste du (garantie forte)
    void payer(Montant montant);

private:
    std::string id_;
    std::string sejourId_;
    int mois_;
    int annee_;
    Montant du_;
    Montant paye_;
};

}  // namespace uin::residences
