#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include "Produs.h"
#include "Utilizator.h"

class Restaurant {
private:
    std::string nume;
    std::string adresa;
    std::vector<std::shared_ptr<Produs>> meniu;

public:
    // constructor
    Restaurant(const std::string& nume, const std::string& adresa);

    // destructor
    ~Restaurant();

    // constructor de copiere
    Restaurant(const Restaurant& altul);

    // operator de atribuire
    Restaurant& operator=(const Restaurant& altul);

    void adaugaProdus(std::shared_ptr<Produs> p);
    void afisare() const;

    // getter pt plasarea comenzii
    const std::vector<std::shared_ptr<Produs>>& getProduse() const { return meniu; }
    std::string getNume() const { return nume; }
};
