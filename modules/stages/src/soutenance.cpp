#include "uincampus/stages/soutenance.hpp"
#include <cmath>
#include <regex>
#include <stdexcept>
#include <utility>

namespace uin::stages {

Soutenance::Soutenance(std::string sujet, std::string date, std::string heure, std::string salle, Jury jury)
    : sujet_(std::move(sujet)),
      date_(std::move(date)),
      heure_(std::move(heure)),
      salle_(std::move(salle)),
      jury_(std::move(jury)),
      note_(-1.0) {

    if (sujet_.empty() || date_.empty() ||
        heure_.empty() || salle_.empty()) {
        throw std::invalid_argument("Les informations de soutenance sont obligatoires.");
    }
    std::regex formatHeure(R"(^([01]\d|2[0-3]):[0-5]\d$)");
    if (!std::regex_match(heure_, formatHeure)){
        throw std::invalid_argument("Heure invalide. Utilisez le format HH:MM");
    }
}

const std::string& Soutenance::sujet() const {return sujet_;}
const std::string& Soutenance::date() const {return date_;}
const std::string& Soutenance::heure() const {return heure_;}
const std::string& Soutenance::salle() const {return salle_;}
const Jury& Soutenance::jury() const {return jury_;}

double Soutenance::note() const {
    return note_;
}

void Soutenance::enregistrerNote(double note) {
    if (!std::isfinite(note) || note < 0.0 || note > 20.0) {
        throw std::invalid_argument("La note doit être comprise entre 0 et 20.");
    }

    note_ = note;
}

} // namespace uin::stages
