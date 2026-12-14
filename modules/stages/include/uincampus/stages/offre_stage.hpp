#pragma once
#include <string>
#include "uincampus/stages/organisme_accueil.hpp"

namespace uin::stages {

class OffreStage {
private:
    std::string titre_;
    std::string description_;
    OrganismeAccueil organisme_;

public:
    OffreStage(std::string titre, std::string description,
               OrganismeAccueil organisme);

    const std::string& titre() const noexcept;
    const std::string& description() const noexcept;
    const OrganismeAccueil& organisme() const noexcept;
};

}
