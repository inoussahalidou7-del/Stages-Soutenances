#pragma once
#include <string>
#include "uincampus/stages/jury.hpp"

namespace uin::stages {

/**
* @brief Représente une séance de soutenance (date, heure, salle, jury, note).
* Invariant : la note enregistrée doit être comprise entre 0 et 20.
*/
class Soutenance {
private:
    std::string sujet_;
    std::string date_;
    std::string heure_;
    std::string salle_;
    Jury jury_;
    double note_;

public:
    Soutenance()=default;
    Soutenance(std::string sujet,
               std::string date,
               std::string heure,
               std::string salle,
               Jury jury);

    const std::string& sujet() const;
    const std::string& date() const;
    const std::string& heure() const;
    const std::string& salle() const;
    const Jury& jury() const;

    double note() const;
    void enregistrerNote(double note);
};

} // namespace uin::stages
