#include "uincampus/stages/stage.hpp"
#include <stdexcept>
#include <utility>

namespace uin::stages {

    Stage::Stage(int identifiant, int id_convention, EtatStage etat, std::string date_debut, std::string date_fin) // NOLINT
        : identifiant_(identifiant), id_convention_(id_convention), etat_(etat),
          date_debut_(std::move(date_debut)), date_fin_(std::move(date_fin)) {
       
        if (date_debut_ > date_fin_) {
            throw std::invalid_argument("La date de debut doit etre avant la date de fin.");
        }
    }

} // namespace uin::stages
