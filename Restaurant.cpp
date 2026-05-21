#include "Restaurant.h"

// constructor
Restaurant::Restaurant(const std::string& nume, const std::string& adresa) : nume(nume), adresa(adresa) {}

// destructor
Restaurant::~Restaurant() {
    meniu.clear();
}

// constructor de copiere
Restaurant::Restaurant(const Restaurant& altul) : nume(altul.nume), adresa(altul.adresa) {
    for (const auto& p : altul.meniu) {
        meniu.push_back(std::make_shared<Produs>(*p));
    }
}

// operatorul = 
Restaurant& Restaurant::operator=(const Restaurant& altul) {
    if (this != &altul) {
        meniu.clear();

        // copiem datele noi
        nume = altul.nume;
        adresa = altul.adresa;
        for (const auto& p : altul.meniu) {
            meniu.push_back(std::make_shared<Produs>(*p));
        }
    }

    // obiectul curent
    return *this;
}

// adaugam produsul in meniul restaurantului
void Restaurant::adaugaProdus(std::shared_ptr<Produs> p) {
    meniu.push_back(p);
}

void Restaurant::afisare() const {
    std::cout << "Restaurant:  " << nume << "    " << "\n";
    std::cout << "Adresa: " << adresa << "\n";
    std::cout << "Meniu:\n";

    if(meniu.empty()) {
        std::cout << " (meniul este momentan gol)\n";
    } 
    else {
        for(const auto& p : meniu) {
            std::cout << "  - " << p->getNume() << " (" << p->getPret() << " RON)\n";
        }
    }
    std::cout << "\n";
}
