#include "uincampus/stages/convention.hpp"
#include <stdexcept>
#include <utility>

namespace uin::stages {

    Convention::Convention(Stage stage, std::string tuteur_entreprise, std::string encadrant_academique)
        : stage_(std::move(stage)),
          tuteur_entreprise_(std::move(tuteur_entreprise)),
          encadrant_academique_(std::move(encadrant_academique)) {
       
        // Invariants
        if (tuteur_entreprise_.empty()) {
            throw std::invalid_argument("Le tuteur en entreprise est obligatoire.");
        }
        if (encadrant_academique_.empty()) {
            throw std::invalid_argument("L'encadrant academique est obligatoire.");
        }
    }

    const Stage& Convention::stage() const { return stage_; }
    const std::string& Convention::tuteurEntreprise() const { return tuteur_entreprise_; }
    const std::string& Convention::encadrantAcademique() const { return encadrant_academique_; }

} // namespace uin::stages