#pragma once
#include <fstream>
#include <string>

namespace uin::stages {

class Journal {
private:
    std::ofstream fichier_;

public:
    explicit Journal(const std::string& chemin);
    void info(const std::string& message);
    void erreur(const std::string& message);
};

} // namespace uin::stages