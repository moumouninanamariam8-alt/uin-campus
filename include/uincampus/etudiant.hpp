#pragma once
#include "uincampus/note.hpp"
#include "uincampus/regles.hpp"
#include "uincampus/ue.hpp"
#include "uincampus/personne.hpp"
#include <initializer_list>
#include <string>
#include <vector>


namespace uin {
/// Identité civile d'un étudiant (agrégat : à initialiser avec des initialiseurs désignés).
struct Identite {
std::string matricule;
std::string nom;
std::string prenom;
};
struct ResultatUE {
UE ue;
Note note;
};
class Etudiant : public Personne {
public:
/// @throws std::invalid_argument si le nom ou le prénom est vide
explicit Etudiant(Identite identite);
Etudiant(Identite identite, std::initializer_list<ResultatUE> resultats);
[[nodiscard]] const std::string& matricule() const { return matricule_; }
[[nodiscard]] std::string_view statut() const override { return "Étudiant"; }
void enregistrerResultat(const UE& ue, Note note);
[[nodiscard]] const std::vector<ResultatUE>& resultats() const { return resultats_; }
[[nodiscard]] bool aDesResultats() const {return !resultats_.empty(); }
[[nodiscard]] double moyenne() const;
[[nodiscard]] int creditsObtenus() const;
[[nodiscard]] int creditsInscrits() const;
[[nodiscard]] Mention mention() const;
private:
std::string matricule_;
std::vector<ResultatUE> resultats_;
};
} // namespace uin
