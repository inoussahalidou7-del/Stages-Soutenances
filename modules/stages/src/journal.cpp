#include "uincampus/stages/journal.hpp"

namespace uin::stages {

    Journal::Journal(const std::string& chemin)
        : fichier_(chemin, std::ios::app) {}

    void Journal::info(const std::string& message) {
        fichier_ << "[INFO] " << message << "\n";
        fichier_.flush();
    }

    void Journal::erreur(const std::string& message) {
        fichier_ << "[ERREUR] " << message << "\n";
        fichier_.flush();
    }

} // namespace uin::stages