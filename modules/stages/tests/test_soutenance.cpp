#include "uincampus/stages/soutenance.hpp"
#include <cassert>
#include <stdexcept>
#include <iostream>


using namespace uin::stages;

int main() {
    Jury jury("Professeur A", 15.0, "Professeur B", "Professeur C", 12.0);

    Soutenance soutenance(
        "Gestion des stages",
        "2026-12-20",
        "09:00",
        "Salle 1",
        jury
    );

    assert(soutenance.sujet() == "Gestion des stages");
    assert(soutenance.salle() == "Salle 1");
    assert(soutenance.note() == -1.0);

    soutenance.enregistrerNote(16.0);
    assert(soutenance.note() == 16.0);

    try {
        soutenance.enregistrerNote(25.0);
        assert(false);
    } catch (const std::invalid_argument&) {}
    std::cout << "Tous les tests Soutenance sont reussis.\n";
    return 0;
}
