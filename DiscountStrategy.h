#pragma once

class IDiscountStrategy {
public:
    virtual ~IDiscountStrategy() = default;

    // functie pur virtuala pe care o vor implementa derivatele
    virtual double calculeazaPretNou(double pretVechi) const = 0;
};

// strategia 1 - reducere procentuala (ex. 10%)
class DiscountProcentual : public IDiscountStrategy {
private:
    double procent;
public:
    DiscountProcentual(double procent) : procent(procent) {}

    double calculeazaPretNou(double pretVechi) const override {
        return pretVechi - (pretVechi * (procent / 100.0));
    }
};

// strategia 2 - reducere suma fixa (ex. - 10 RON)
class DiscountFidelitate : public IDiscountStrategy {
private:
    double sumaFixa;
public:
    DiscountFidelitate(double sumaFixa) : sumaFixa(sumaFixa) {}

    double calculeazaPretNou(double pretVechi) const override {
        if(pretVechi > sumaFixa) {
            return pretVechi - sumaFixa;
        }
        return 1.0; // ne asiguram ca pretul nu scade la 0 sau pe minus
    }
};