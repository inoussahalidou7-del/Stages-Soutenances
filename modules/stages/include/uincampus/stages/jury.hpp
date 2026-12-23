#pragma once
#include <string>
#include <iosfwd>

namespace uin::stages {

/**
* @brief Représente le jury chargé d'évaluer une soutenance.
* Invariant : le président doit avoir un grade suffisant, et l'encadrant
* ne peut pas être président du jury.
*/
class Jury {
private:
    std::string president_;
    std::string rapporteur_;
    std::string encadrant_;
    double grade_president_;
    double grade_minimum_;

public:
    Jury()=default;
    Jury(std::string president, double grade_president, std::string rapporteur, std::string encadrant, double grade_minimum);

    const std::string& president() const;
    const std::string& rapporteur() const;
    const std::string& encadrant() const;

    double gradePresident() const;
    double gradeMinimum() const;

    bool operator==(const Jury& autre) const;
    bool verifierContraintes() const;
    bool verifierConditionsDesignationPresident() const;

    friend std::ostream& operator<<(std::ostream& os, const Jury& jury);
};

} // namespace uin::stages
