#include "uincampus/residences/Loyer.hpp"

#include <ostream>

namespace uin::residences {

Montant::Montant(long long cfa) : cfa_(cfa) {
    if (cfa_ < 0) throw ErreurResidence("montant negatif refuse");
}

Montant Montant::operator+(const Montant& autre) const { return Montant{cfa_ + autre.cfa_}; }

Montant Montant::operator-(const Montant& autre) const { return Montant{cfa_ - autre.cfa_}; }

std::ostream& operator<<(std::ostream& os, const Montant& montant) {
    const std::string chiffres = std::to_string(montant.valeur());
    std::string groupe;
    for (std::size_t i = 0; i < chiffres.size(); ++i) {
        if (i != 0 && (chiffres.size() - i) % 3 == 0) groupe += ' ';
        groupe += chiffres[i];
    }
    return os << groupe << " FCFA";
}

Loyer::Loyer(std::string id, std::string sejourId, int mois, int annee, Montant du, Montant paye)
    : id_(std::move(id)), sejourId_(std::move(sejourId)), mois_(mois), annee_(annee), du_(du), paye_(paye) {
    validerTexte("identifiant de loyer", id_);
    validerTexte("identifiant de sejour", sejourId_);
    if (mois_ < 1 || mois_ > 12) throw ErreurResidence("loyer " + id_ + " : mois hors de [1 ; 12]");
    if (annee_ < 2000 || annee_ > 2100) throw ErreurResidence("loyer " + id_ + " : annee hors de [2000 ; 2100]");
    if (du_.valeur() == 0) throw ErreurResidence("loyer " + id_ + " : montant du nul");
    if (paye_ > du_) throw ErreurResidence("loyer " + id_ + " : montant paye superieur au du");
}

void Loyer::payer(Montant montant) {
    if (montant.valeur() == 0) throw ErreurResidence("loyer " + id_ + " : paiement nul");
    if (montant > resteDu()) throw ErreurResidence("loyer " + id_ + " : paiement superieur au reste du");
    paye_ = paye_ + montant;
}

}  // namespace uin::residences
