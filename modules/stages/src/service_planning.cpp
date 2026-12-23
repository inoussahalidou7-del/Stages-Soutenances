#include "uincampus/stages/service_planning.hpp"
#include <stdexcept>
#include <string>

namespace uin::stages {

namespace {

int convertirHeure(const std::string& heure) {
    if (heure.size() != 5 || heure[2] != ':') {
        throw std::invalid_argument("Format d'heure invalide. Utilisez HH:MM.");
    }

    if (heure[0] < '0' || heure[0] > '9' ||
        heure[1] < '0' || heure[1] > '9' ||
        heure[3] < '0' || heure[3] > '9' ||
        heure[4] < '0' || heure[4] > '9') {
        throw std::invalid_argument("Format d'heure invalide.");
    }

    int heures = std::stoi(heure.substr(0, 2));
    int minutes = std::stoi(heure.substr(3, 2));

    if (heures > 23 || minutes > 59) {
        throw std::invalid_argument("Heure invalide.");
    }

    return heures * 60 + minutes;
}

bool chevauche(int debut1, int fin1, int debut2, int fin2) {
    return debut1 < fin2 && debut2 < fin1;
}

bool memeJury(const Jury& a, const Jury& b) {
    return a.president() == b.president()
        || a.president() == b.rapporteur()
        || a.president() == b.encadrant()
        || a.rapporteur() == b.president()
        || a.rapporteur() == b.rapporteur()
        || a.rapporteur() == b.encadrant()
        || a.encadrant() == b.president()
        || a.encadrant() == b.rapporteur()
        || a.encadrant() == b.encadrant();
}

} // namespace

void ServicePlanning::programmer(
    const Soutenance& soutenance,
    int duree_minutes) {

    if (duree_minutes <= 0) {
        throw std::invalid_argument("La durée doit être positive.");
    }

    int debut = convertirHeure(soutenance.heure());
    int fin = debut + duree_minutes;

    if (fin > 24 * 60) {
        throw std::invalid_argument("La soutenance dépasse la journée.");
    }

    for (const auto& creneau : planning_) {
        if (creneau.soutenance.date() != soutenance.date()) {
            continue;
        }

        if (!chevauche(debut, fin, creneau.debut, creneau.fin)) {
            continue;
        }

        if (creneau.soutenance.salle() == soutenance.salle()) {
            throw std::runtime_error("Conflit : salle déjà réservée.");
        }

        if (memeJury(creneau.soutenance.jury(), soutenance.jury())) {
            throw std::runtime_error("Conflit : un membre du jury est déjà occupé.");
        }
    }

    planning_.push_back({soutenance, debut, fin});
}

const std::vector<ServicePlanning::Creneau>&
ServicePlanning::planning() const {
    return planning_;
}

bool ServicePlanning::verifierConflit(
    const Soutenance& soutenance,
    const std::vector<Soutenance>& toutes) const {

    const int debut = convertirHeure(soutenance.heure());
    const int fin = debut + 60; // durée par défaut : 1 heure

    for (const auto& autre : toutes) {
        if (&autre == &soutenance) continue;
        if (autre.date() != soutenance.date()) continue;

        const int debut2 = convertirHeure(autre.heure());
        const int fin2 = debut2 + 60;

        if (!chevauche(debut, fin, debut2, fin2)) continue;

        if (autre.salle() == soutenance.salle()) return true;
        if (memeJury(autre.jury(), soutenance.jury())) return true;
    }

    return false;
}

bool ServicePlanning::planifier(
    const Soutenance& soutenance,
    const std::vector<Soutenance>& toutes) const {
    return !verifierConflit(soutenance, toutes);
}


} // namespace uin::stages
