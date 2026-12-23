#pragma once

#include <vector>
#include "uincampus/stages/soutenance.hpp"

namespace uin::stages {

class ServicePlanning {
private:
    struct Creneau {Soutenance soutenance; int debut; int fin;};
    std::vector<Creneau> planning_;

public:
    void programmer(const Soutenance& soutenance, int duree_minutes);

    const std::vector<Creneau>& planning() const;
    bool planifier(const Soutenance& s, const std::vector<Soutenance>& toutes) const;
    bool verifierConflit(const Soutenance& s, const std::vector<Soutenance>& toutes) const;

};

} // namespace uin::stages
