#include "uincampus/stages/gestionnaire_stage.hpp"
#include "uincampus/stages/soutenance.hpp"
#include <string>

namespace uin::stages {

    void GestionnaireStage::ajouterOrganisme(const OrganismeAccueil& orga) {
        organismes_.push_back(orga);
    }

    void GestionnaireStage::ajouterConvention(const ConventionStage& conv) {
        conventions_.push_back(conv);
    }

    void GestionnaireStage::ajouterStage(const Stage& stage) {
        stages_.push_back(stage);
    }

    const std::vector<OrganismeAccueil>& GestionnaireStage::organismes() const {return organismes_;}
    const std::vector<ConventionStage>& GestionnaireStage::conventions() const {return conventions_;}
    const std::vector<Stage>& GestionnaireStage::stages() const {return stages_;}
    
    std::optional<OrganismeAccueil>
    GestionnaireStage::trouverOrganisme(int identifiant) const {
        for (const auto& o : organismes_) {
            if (o.identifiant() == identifiant) {
               return o;
            }
        }
        return std::nullopt;
    }

    std::optional<Stage>
    GestionnaireStage::trouverStage(int identifiant) const {
        for (const auto& s : stages_) {
            if (s.identifiant() == identifiant) {
               return s;
            }
        }
        return std::nullopt;
    }

    void GestionnaireStage::modifierOrganisme(int id, std::string nom, std::string adresse, std::string telephone, std::string email) {
        for (auto& o : organismes_) {
            if (o.identifiant() == id) {
                o.modifierInformations(nom, adresse, telephone, email);
                return;
            }
        }
        throw std::runtime_error("Organisme introuvable.");
    }

    void GestionnaireStage::modifierOffre(int id, std::string intitule, std::string description, std::string conditions, std::string date_limite) {
        for (auto& o : offres_) {
            if (o.identifiant() == id) {
                o.modifierOffre(intitule, description, conditions, date_limite);
                return;
            }
        }
        throw std::runtime_error("Offre introuvable.");
    }

    void GestionnaireStage::modifierConvention(int id, std::string sujet, std::string date_debut, std::string date_fin) {
        for (auto& c : conventions_) {
            if (c.identifiant() == id) {
                c.modifierConvention(sujet, date_debut, date_fin);
                return;
            }
        }
        throw std::runtime_error("Convention introuvable.");
    }

    void GestionnaireStage::changerEtatStage(int id, EtatStage nouvelEtat) {
        for (auto& s : stages_) {
            if (s.identifiant() == id) {
                s.changerEtat(nouvelEtat);
                return;
            }
        }
        throw std::runtime_error("Stage introuvable.");
    }

    std::optional<ConventionStage>
    GestionnaireStage::trouverConvention(int id) const {
        for (const auto& c : conventions_) {
            if (c.identifiant() == id) return c;
        }
        return std::nullopt;
    }

    std::optional<OffreStage>
    GestionnaireStage::trouverOffre(int id) const {
        for (const auto& o : offres_) {
            if (o.identifiant() == id) return o;
        }
        return std::nullopt;
    }

    Soutenance& GestionnaireStage::soutenance(std::size_t index){
        return soutenances_.at(index);
    }
    const Soutenance& GestionnaireStage::soutenance(std::size_t index) const {
        return soutenances_.at(index);
    }

    void GestionnaireStage::journaliser(const std::string& message) const {
        journal_ << message << "\n";
        journal_.flush();
    }

} // namespace uin::stages