#pragma once
#include <string>

namespace uin::stages {

/**
* @brief Représente un organisme d'accueil (une entreprise, une institution).
* Invariant : le nom de l'organisme ne peut jamais être vide.
*/
class Organisme {
private:
    std::string nom_;
    std::string adresse_;
    std::string secteur_;

public:
    Organisme()=default; 
    Organisme(std::string nom, std::string adresse, std::string secteur);

    const std::string& nom() const;
    const std::string& adresse() const;
    const std::string& secteur() const;
};

} // namespace uin::stages