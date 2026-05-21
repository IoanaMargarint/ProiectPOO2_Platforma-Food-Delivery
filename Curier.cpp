#include "Curier.h"

Curier::Curier(const std::string& nume, const std::string& telefon, const std::string& vehicul) : Utilizator(nume, telefon), vehicul(vehicul) {}

Curier::~Curier() {}

void Curier::afisare() const {
    std::cout << "Curier ";
    Utilizator::afisare();

    std::cout << " -> vehicul: " << vehicul << "\n";
}

nlohmann::json Curier::toJson() const {
    return nlohmann::json{
        {"tip", "curier"},
        {"nume", nume},
        {"telefon", telefon},
        {"vehicul", vehicul}
    };
}

void Curier::update(const std::string& mesaj) {
    std::cout << "[Notificare aplicatie sofer - Curier " << nume << "]: " << mesaj << "\n";
}
