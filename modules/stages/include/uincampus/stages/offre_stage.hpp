#pragma once
#include <ostream>
#include <string>

namespace uin::stages {

/**
* @brief Représente une offre de stage publiée par un organisme.
* Invariants : intitulé, description et date limite non vides.
*/
class OffreStage {
private:
    int identifiant_;
    std::string intitule_;
    std::string description_;
    std::string conditions_;
    std::string date_limite_;
    int id_organisme_;

public:
    OffreStage() = default;
    OffreStage(int identifiant, std::string intitule, std::string description, std::string conditions, std::string date_limite, int id_organisme);

    int identifiant() const noexcept;
    const std::string& intitule() const noexcept;
    const std::string& description() const noexcept;
    const std::string& conditions() const noexcept;
    const std::string& dateLimite() const noexcept;
    int idOrganisme() const noexcept;

    void modifierOffre(std::string intitule, std::string description, std::string conditions, std::string date_limite);

    bool operator==(const OffreStage& autre) const;
    friend std::ostream& operator<<(std::ostream& os, const OffreStage& o);
};

} // namespace uin::stages