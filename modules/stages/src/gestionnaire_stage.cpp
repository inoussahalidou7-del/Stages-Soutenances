#include "uincampus/stages/gestionnaire_stage.hpp"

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

    const std::vector<OrganismeAccueil>& GestionnaireStage::organismes() const {
        return organismes_;
    }

    const std::vector<ConventionStage>& GestionnaireStage::conventions() const {
        return conventions_;
    }

    const std::vector<Stage>& GestionnaireStage::stages() const {
        return stages_;
    }

} // namespace uin::stages