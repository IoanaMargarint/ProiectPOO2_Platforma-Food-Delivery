#pragma once
#include <iostream>
#include <vector>
#include <memory>
#include "Repository.h"
#include "Utilizator.h"
#include "Restaurant.h"
#include "Comanda.h"
#include "Evaluare.h"

// modelul singleton
class Meniu {
private:
    static Meniu* instance;

    Repository<Utilizator> repoUtilizatori;
    Repository<Restaurant> repoRestaurante;
    Repository<Comanda> repoComenzi;
    Repository<Evaluare> repoRecenzii;

    Meniu(); // constructor privat

    void meniuAdauga();
    void meniuModifica();
    void meniuSterge();
    void meniuAfiseaza();

public:

    static Meniu* getInstance();

    ~Meniu();

    void adaugaUtilizator(std::shared_ptr<Utilizator> u);
    void adaugaRestaurant(std::shared_ptr<Restaurant> r);
    void adaugaComanda(std::shared_ptr<Comanda> c);
    void adaugaRecenzie(std::shared_ptr<Evaluare> e);

    void startMeniu();

    void salveazaDate();
    void incarcaDate();
};