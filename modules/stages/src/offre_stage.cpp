#include "uincampus/stages/offre_stage.hpp"
#include "uincampus/stages/organisme_accueil.hpp"
#include <stdexcept>
#include <utility>

namespace uin::stages {

  OffreStage::OffreStage(std::string titre, std::string description,
                       OrganismeAccueil organisme)
    : titre_(std::move(titre)),
      description_(std::move(description)),
      organisme_(std::move(organisme))
    {
    if (titre_.empty()) {
        throw std::invalid_argument("Le titre de l'offre est obligatoire.");
    }

    if (description_.empty()) {
        throw std::invalid_argument("La description de l'offre est obligatoire.");
    }
  }

  const std::string& OffreStage::titre() const noexcept
  {
    return titre_;
  }

  const std::string& OffreStage::description() const noexcept
  {
    return description_;
  }

  const OrganismeAccueil& OffreStage::organisme() const noexcept
  {
    return organisme_;
  }
  bool OffreStage::operator==(const OffreStage& autre) const {
    return titre_ == autre.titre_
        && description_ == autre.description_
        && organisme_.identifiant() == autre.organisme_.identifiant()
        && organisme_.nom() == autre.organisme_.nom()
        && organisme_.adresse() == autre.organisme_.adresse()
        && organisme_.telephone() == autre.organisme_.telephone()
        && organisme_.email() == autre.organisme_.email();

  }

  std::ostream& operator<<(std::ostream& os, const OffreStage& o) {
    os << "OffreStage :\n"
       << "Titre : " << o.titre() << '\n'
       << "Description : " << o.description() << '\n'
       << "Organisme : " << o.organisme().nom();

    return os;
 }

}
