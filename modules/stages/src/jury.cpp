#include "uincampus/stages/jury.hpp"
#include <cmath>
#include <ostream>
#include <stdexcept>
#include <utility>

namespace uin::stages {

namespace {

bool estVide(const std::string& texte) {
    return texte.find_first_not_of(" \t\n\r") == std::string::npos;
    }

} 

Jury::Jury(std::string president, double grade_president, std::string rapporteur, std::string encadrant, double grade_minimum)
    : president_(std::move(president)),
      rapporteur_(std::move(rapporteur)),
      encadrant_(std::move(encadrant)),
      grade_president_(grade_president),
      grade_minimum_(grade_minimum) {

    if (estVide(president_) || estVide(rapporteur_) || estVide(encadrant_)) {
        throw std::invalid_argument("Les membres du jury ne peuvent pas être vides.");
    }

    if (president_ == rapporteur_ ||
        president_ == encadrant_ ||
        rapporteur_ == encadrant_) {
        throw std::invalid_argument("Les membres du jury doivent être différents.");
    }

    if (!std::isfinite(grade_president_) || !std::isfinite(grade_minimum_)) {
        throw std::invalid_argument("Les grades doivent être des nombres valides.");
    }

    if (grade_president_ < grade_minimum_) {
        throw std::invalid_argument("Le grade du président est insuffisant.");
    }
}

    const std::string& Jury::president() const {return president_;}
    const std::string& Jury::rapporteur() const {return rapporteur_;}
    const std::string& Jury::encadrant() const {return encadrant_;}
    double Jury::gradePresident() const {return grade_president_;}
    double Jury::gradeMinimum() const {return grade_minimum_;}

bool Jury::operator==(const Jury& autre) const {
    return president_ == autre.president_
        && rapporteur_ == autre.rapporteur_
        && encadrant_ == autre.encadrant_
        && grade_president_ == autre.grade_president_
        && grade_minimum_ == autre.grade_minimum_;
}

bool Jury::verifierContraintes() const {
    return !estVide(president_) && !estVide(rapporteur_) && !estVide(encadrant_)
        && president_ != encadrant_
        && rapporteur_ != president_ && rapporteur_ != encadrant_;
}

bool Jury::verifierConditionsDesignationPresident() const {
    return grade_president_ >= grade_minimum_;
}
std::ostream& operator<<(std::ostream& os, const Jury& jury) {
    os << "Jury :\n"  << "Président : " << jury.president_ << '\n' << "Rapporteur : " << jury.rapporteur_ << '\n' << "Encadreur : " << jury.encadrant_ << '\n' << "Grade du président : " << jury.grade_president_;
    return os;
}

} // namespace uin::stages
