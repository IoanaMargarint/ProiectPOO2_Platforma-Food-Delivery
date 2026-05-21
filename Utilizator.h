#pragma once
#include <iostream>
#include <string>
#include "Observer.h"
#include "json.hpp"

class Utilizator : public IObserver {
protected:
    static int contorID;
    int id;
    std::string nume;
    std::string telefon;

public:
    // constructor
    Utilizator(const std::string& nume,const std::string& telefon);

    // destructor virtual
    virtual ~Utilizator();

    virtual void afisare() const;

    friend std::ostream& operator<<(std::ostream& out, const Utilizator& u) {
        u.afisare();
        return out;
    }

    // getter pt ID
    int getId() const { return id; }

    // functie virtuala pura
    virtual nlohmann::json toJson() const = 0;

    virtual void update(const std::string& mesaj) override = 0;
};
