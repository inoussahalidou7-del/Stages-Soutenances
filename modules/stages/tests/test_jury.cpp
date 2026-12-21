#include "uincampus/stages/jury.hpp"
#include <cassert>
#include <sstream>
#include <iostream>
#include <stdexcept>
#include <string>

using namespace uin::stages;

int main() {
    Jury jury("Professeur A", 15.0, "Professeur B", "Professeur C", 12.0);
    assert(jury.president() == "Professeur A");

    try {
        Jury mauvais("Professeur A", 9.0, "Professeur B", "Professeur C", 12.0);
        assert(false);
    } catch (const std::invalid_argument&) {}

    try {
        Jury mauvais("Professeur A", 15.0, "Professeur B", "Professeur A", 12.0);
        assert(false);
    } catch (const std::invalid_argument&) {}

    try {
        Jury mauvais("Professeur A", 15.0, "Professeur A", "Professeur C", 12.0);
        assert(false);
    } catch (const std::invalid_argument&) {}

    std::ostringstream sortie;
    sortie << jury;
    assert(sortie.str().find("Professeur A") != std::string::npos);
    std::cout << "Tous les tests Jury sont reussis.\n";


    return 0;
}
