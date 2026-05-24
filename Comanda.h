#pragma once
#include <iostream>
#include <vector>
#include <memory>
#include "Produs.h"
#include "Client.h"
#include "Curier.h"
#include "Restaurant.h"
#include "Observer.h"
#include "DiscountStrategy.h"

class Comanda {
private:
    static int contorComenzi;
    int idComanda;
    
    Client* client;
    Curier* curier;
    Restaurant* restaurant;

    std::vector<std::shared_ptr<Produs>> cosCumparaturi;
    double pretTotal;

    std::string status;
    std::vector<IObserver*> observeri;

public:
    // constructor
    Comanda(Client* client, Curier* curier, Restaurant* restaurant);

    // destructor
    ~Comanda();

   void adaugaInCos(std::shared_ptr<Produs> p);
   void calculeazaTotal();

   // reducere
   void aplicaDiscount(const IDiscountStrategy* strategie);

   void afisare() const;

   // getter pt id
   int getId() const { return idComanda; }

   double getPretTotal() const { return pretTotal; }

   // functii observer
   void adaugaObserver(IObserver* obs);
   void setStatus(const std::string& noulStatus);
   void notificaObserveri(const std::string& mesaj) const;
};