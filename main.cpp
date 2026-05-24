#include <iostream>
#include <memory>
#include "Meniu.h"
#include "Client.h"
#include "Curier.h"
#include "Restaurant.h"
#include "Produs.h"
#include "Comanda.h"
#include "EvaluareAplicatie.h"
#include "EvaluareComandaCompleta.h"
#include "DiscountStrategy.h"

int main() {
    Meniu* aplicatie = Meniu::getInstance();

    auto c1 = std::make_shared<Client>("Ana", "0711000000", "Bulevardul Unirii");
    auto c2 = std::make_shared<Client>("Mihai", "0723456789", "Bulevardul Aviatorilor");

    auto cr1 = std::make_shared<Curier>("Andrei", "0722123456", "bicicleta");
    auto cr2 = std::make_shared<Curier>("Bogdan", "0733987654", "masina");

    auto r1 = std::make_shared<Restaurant>("Centrale Pizza", "Calea Victoriei");
    r1->adaugaProdus(std::make_shared<Produs>("pizza Margherita", 46));
    r1->adaugaProdus(std::make_shared<Produs>("pizza Diavola", 53));

    // aplicatie->adaugaUtilizator(c1);
    // aplicatie->adaugaUtilizator(c2);
    // aplicatie->adaugaUtilizator(cr1);
    // aplicatie->adaugaUtilizator(cr2);
    // aplicatie->adaugaRestaurant(r1);

    auto comanda1 = std::make_shared<Comanda>(c1.get(), cr1.get(), r1.get());
    comanda1->adaugaInCos(std::make_shared<Produs>("pizza Margherita", 46));
    comanda1->calculeazaTotal();

    // reducere
    std::cout << "total inainte de reducere: " << comanda1->getPretTotal() << " RON\n";
    DiscountProcentual reducere10(10.0);
    comanda1->aplicaDiscount(&reducere10);
    std::cout << "total dupa reducere 10%: " << comanda1->getPretTotal() << " RON\n";

    DiscountFidelitate reducereFixa(15.0);
    comanda1->aplicaDiscount(&reducereFixa);
    std::cout << "total dupa reducere de fideliatte (15 RON): " << comanda1->getPretTotal() << " RON\n";
    
    // observer
    comanda1->adaugaObserver(c1.get());
    comanda1->adaugaObserver(cr1.get());

    comanda1->setStatus("Gata de preluare de la restaurant!");

    aplicatie->adaugaComanda(comanda1);

    // exceptii
    try {
        auto eval1 = std::make_shared<EvaluareAplicatie>(5, "aplicatia merge bine!", false);
        aplicatie->adaugaRecenzie(eval1);

        // recenzie completa
        auto eval2 = std::make_shared<EvaluareComandaCompleta>(4, "a intarziat mancarea, dar pizza a fost buna", "Centrale Pizza", true, "Andrei", 45, comanda1->getId());
        aplicatie->adaugaRecenzie(eval2);

        // eroare
        auto evalGresit = std::make_shared<EvaluareAplicatie>(10, "aplicatia merge bine", true);
        aplicatie->adaugaRecenzie(evalGresit);

    } catch (const ExceptieNotaInvalida& e) {
        std::cout << e.what() << "\n\n";
    } catch (const std::exception& e) {
        std::cout << "eroare: " << e.what() << "\n\n";
    }

    aplicatie->startMeniu();

    delete aplicatie;

    return 0;
}
