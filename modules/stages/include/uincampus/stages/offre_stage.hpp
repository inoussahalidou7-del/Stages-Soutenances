#pragma once

#include <string>
#include "uincampus/stages/organisme.hpp"

namespace uin::stages {

class OffreStage {
private:
    std::string titre_;
    std::string description_;
    Organisme organisme_;

public:
    OffreStage(std::string titre, std::string description,
               Organisme organisme);

    const std::string& titre() const noexcept;
    const std::string& description() const noexcept;
    const Organisme& organisme() const noexcept;
};

}
