#pragma once
#include <string>
#include "uincampus/stages/stage.hpp"

namespace uin::stages {

/**
* @brief Représente la convention de stage liant l'étudiant, l'organisme et l'UIN.
* Invariants : Le tuteur et l'encadrant ne peuvent pas être vides.
*/
class Convention {
private:
    Stage stage_;
    std::string tuteur_entreprise_;
    std::string encadrant_academique_;

public:
    Convention(Stage stage, std::string tuteur_entreprise, std::string encadrant_academique);

    const Stage& stage() const;
    const std::string& tuteurEntreprise() const;
    const std::string& encadrantAcademique() const;
};

} // namespace uin::stages