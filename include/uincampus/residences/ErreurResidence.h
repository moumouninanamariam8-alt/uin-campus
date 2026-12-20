#pragma once  // « inclure ce fichier une seule fois »
#include <stdexcept>

namespace uin::residences {

// Rôle : erreur métier du module Résidences.
// Invariant : porte toujours un message d'explication.
class ErreurResidence : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;  // reprend le constructeur du parent
};

}  // namespace uin::residences
