#pragma once
// Mini-utilitaire de verification (sans bibliotheque externe) : chaque cas affiche son resultat.
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>

namespace verif {

inline void exiger(bool condition, std::string_view message) {
    if (!condition) throw std::runtime_error(std::string(message));
}

/// Verifie que f() leve une exception de type E.
template <typename E, typename F>
void exigerErreur(F&& f, std::string_view message) {
    try {
        f();
    } catch (const E&) {
        return;
    }
    throw std::runtime_error("exception attendue : " + std::string(message));
}

/// Execute les cas et compte les echecs (pas d'etat global : une instance par programme).
class Verification {
public:
    template <typename F>
    void cas(std::string_view nom, F&& f) {
        ++total_;
        try {
            f();
            std::cout << "[OK]     " << nom << '\n';
        } catch (const std::exception& e) {
            ++echecs_;
            std::cout << "[ECHEC]  " << nom << " -> " << e.what() << '\n';
        }
    }

    [[nodiscard]] int bilan() const {
        std::cout << (total_ - echecs_) << '/' << total_ << " cas reussis\n";
        return echecs_ == 0 ? 0 : 1;
    }

private:
    int total_{0};
    int echecs_{0};
};

}  // namespace verif
