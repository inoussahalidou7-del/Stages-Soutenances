#include "uincampus/stages/offre_stage.hpp"
#include <stdexcept>
#include <utility>

namespace uin::stages {

    OffreStage::OffreStage(int identifiant, std::string intitule, std::string description, std::string conditions, std::string date_limite, int id_organisme)
        : identifiant_(identifiant),
          intitule_(std::move(intitule)),
          description_(std::move(description)),
          conditions_(std::move(conditions)),
          date_limite_(std::move(date_limite)),
          id_organisme_(id_organisme) {
        if (intitule_.empty()) {
            throw std::invalid_argument("L'intitule de l'offre ne peut pas etre vide.");
        }
        if (description_.empty()) {
            throw std::invalid_argument("La description de l'offre ne peut pas etre vide.");
        }
        if (date_limite_.empty()) {
            throw std::invalid_argument("La date limite de l'offre est obligatoire.");
        }
    }

    int OffreStage::identifiant() const noexcept { return identifiant_; }
    const std::string& OffreStage::intitule() const noexcept { return intitule_; }
    const std::string& OffreStage::description() const noexcept { return description_; }
    const std::string& OffreStage::conditions() const noexcept { return conditions_; }
    const std::string& OffreStage::dateLimite() const noexcept { return date_limite_; }
    int OffreStage::idOrganisme() const noexcept { return id_organisme_; }

    void OffreStage::modifierOffre(std::string intitule, std::string description, std::string conditions, std::string date_limite) {
        if (intitule.empty()) {
            throw std::invalid_argument("L'intitule de l'offre ne peut pas etre vide.");
        }
        if (description.empty()) {
            throw std::invalid_argument("La description de l'offre ne peut pas etre vide.");
        }
        if (date_limite.empty()) {
            throw std::invalid_argument("La date limite de l'offre est obligatoire.");
        }
        intitule_ = std::move(intitule);
        description_ = std::move(description);
        conditions_ = std::move(conditions);
        date_limite_ = std::move(date_limite);
    }

    bool OffreStage::operator==(const OffreStage& autre) const {
        return identifiant_ == autre.identifiant_
            && intitule_ == autre.intitule_
            && description_ == autre.description_
            && conditions_ == autre.conditions_
            && date_limite_ == autre.date_limite_
            && id_organisme_ == autre.id_organisme_;
    }

    std::ostream& operator<<(std::ostream& os, const OffreStage& o) {
        os << "OffreStage[" << o.identifiant_ << " : " << o.intitule_ << " (organisme " << o.id_organisme_ << ", date limite " << o.date_limite_ << ")]";
        return os;
    }

} // namespace uin::stages