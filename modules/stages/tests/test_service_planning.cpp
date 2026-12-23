#include "uincampus/stages/service_planning.hpp"
#include <iostream>
#include <cassert>
#include <stdexcept>

using namespace uin::stages;

int main() {
    Jury juryA("Prof A", 15, "Prof B", "Prof C", 12);
    Jury juryB("Prof D", 15, "Prof E", "Prof F", 12);

    Soutenance s1("Sujet 1", "2026-12-20", "09:00", "Salle 1", juryA);
    Soutenance s2("Sujet 2", "2026-12-20", "09:30", "Salle 2", juryB);
    Soutenance s3("Sujet 3", "2026-12-20", "09:15", "Salle 1", juryB);
    Soutenance s4("Sujet 4", "2026-12-20", "09:15", "Salle 3", juryA);
    Soutenance s5("Sujet 5", "2026-12-20", "10:00", "Salle 1", juryB);

    ServicePlanning planning;

    planning.programmer(s1, 30);
    assert(planning.planning().size() == 1);

    // Deux salles différentes : accepté
    planning.programmer(s2, 30);
    assert(planning.planning().size() == 2);

    // Même salle au même moment : refusé
    try {
        planning.programmer(s3, 30);
        assert(false);
    } catch (const std::runtime_error&) {}

    // Même membre du jury au même moment : refusé
    try {
        planning.programmer(s4, 30);
        assert(false);
    } catch (const std::runtime_error&) {}

    // Même salle, mais à une autre heure : accepté
    planning.programmer(s5, 30);
    assert(planning.planning().size() == 3);
    std::cout << "Tous les tests ServicePlanning sont reussis.\n";

    return 0;
}
