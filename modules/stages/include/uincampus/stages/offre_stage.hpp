#pragma once
#include <ostream>
#include <string>
#include "uincampus/stages/organisme_accueil.hpp"

namespace uin::stages {

/**
* @brief Représente une offre de stage publiée par un organisme d'accueil.
* Invariant : le titre et la description ne peuvent pas être vides.
*/
class OffreStage {
private:
    std::string titre_;
    std::string description_;
    OrganismeAccueil organisme_;

public:
    OffreStage()=default;
    OffreStage(std::string titre, std::string description,
               OrganismeAccueil organisme);

    const std::string& titre() const noexcept;
    const std::string& description() const noexcept;
    const OrganismeAccueil& organisme() const noexcept;

    bool operator==(const OffreStage& autre) const;

    friend std::ostream& operator<<(std::ostream& os, const OffreStage& o);
};

}
