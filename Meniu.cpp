#include <fstream>
#include "json.hpp"
#include "Meniu.h"
#include "Client.h"
#include "Curier.h"
#include "EvaluareAplicatie.h"
#include "EvaluareRestaurant.h"
#include "EvaluareCurier.h"
#include "EvaluarePreparat.h"
#include "EvaluareComandaCompleta.h"

Meniu* Meniu::instance = nullptr;

Meniu::Meniu() {}

Meniu* Meniu::getInstance() {
    if (!instance) {
        instance = new Meniu();
    }
    return instance;
}

Meniu::~Meniu() {}

void Meniu::adaugaUtilizator(std::shared_ptr<Utilizator> u) { repoUtilizatori.adauga(u); }
void Meniu::adaugaRestaurant(std::shared_ptr<Restaurant> r) { repoRestaurante.adauga(r); }
void Meniu::adaugaComanda(std::shared_ptr<Comanda> c) { repoComenzi.adauga(c); }
void Meniu::adaugaRecenzie(std::shared_ptr<Evaluare> e) { repoRecenzii.adauga(e); }


// meniu principal
void Meniu::startMeniu() {
    incarcaDate();

    int optiune = 0;
    do {
        std::cout << "\nMENIU PRINCIPAL\n";
        std::cout << "1. adauga\n";
        std::cout << "2. modifica\n";
        std::cout << "3. sterge\n";
        std::cout << "4. afiseaza\n";
        std::cout << "0. iesire\n";
        std::cout << "alege o optiune: ";

        std::cin >> optiune;

        std::cout<< "\n";
        switch (optiune) {
            case 1: meniuAdauga(); break;
            case 2: meniuModifica(); break;
            case 3: meniuSterge();   break;
            case 4: meniuAfiseaza(); break;
            case 0: 
                salveazaDate(); 
                std::cout << "va multumim ca ati folosit platforma noastra!\n"; 
                break;
            default: std::cout << "optiune invalida!\n";
        }
    } while (optiune != 0);
}

// adauga
void Meniu::meniuAdauga() {
    std::cout << "ce doriti sa adaugati?\n";
    std::cout << "1. client\n";
    std::cout << "2. curier\n";
    std::cout << "3. restaurant\n";
    std::cout << "alege: ";

    int opt;
    std::cin >> opt;
    std::cout << "\n";

    if (opt == 1) {
        std::string nume, telefon, adresa;
        std::cin.ignore();
        std::cout << "nume: ";
        std::getline(std::cin, nume);
        std::cout << "telefon: ";
        std::getline(std::cin, telefon);
        std::cout << "adresa livrare: "; 
        std::getline(std::cin, adresa);
        repoUtilizatori.adauga(std::make_shared<Client>(nume, telefon, adresa));
        std::cout << "client adaugat!\n";
    }
    else if (opt == 2) {
        std::string nume, telefon, vehicul;
        std::cin.ignore();
        std::cout << "nume: ";    
        std::getline(std::cin, nume);
        std::cout << "telefon: "; 
        std::getline(std::cin, telefon);
        std::cout << "vehicul: "; 
        std::getline(std::cin, vehicul);
        repoUtilizatori.adauga(std::make_shared<Curier>(nume, telefon, vehicul));
        std::cout << "curier adaugat!\n";
    }
    else if (opt == 3) {
        std::string nume, adresa;
        std::cin.ignore();
        std::cout << "nume restaurant: "; 
        std::getline(std::cin, nume);
        std::cout << "adresa: ";          
        std::getline(std::cin, adresa);
        repoRestaurante.adauga(std::make_shared<Restaurant>(nume, adresa));
        std::cout << "restaurant adaugat!\n";
    }
    else {
        std::cout << "optiune invalida!\n";
    }
}

// modifica
void Meniu::meniuModifica() {
    std::cout << "ce doriti sa modificati?\n";
    std::cout << "1. adresa client\n";
    std::cout << "alege: ";
 
    int opt; 
    std::cin >> opt;
    std::cout << "\n";
 
    if (opt == 1) {
        auto utilizatori = repoUtilizatori.getElemente();
        if(utilizatori.empty()) {
            std::cout << "nu exista clienti!\n"; return;
        }

        for (size_t i = 0; i < utilizatori.size(); i++) {
            if(std::dynamic_pointer_cast<Client>(utilizatori[i])) {
                std::cout << " " << i << ". "; utilizatori[i]->afisare();
            }
        }
 
        int idx; 
        std::cout << "selecteaza client (index): "; 
        std::cin >> idx;
        if (idx < 0 || idx >= (int)utilizatori.size()) { 
            std::cout << "index invalid!\n"; return; 
        }

        auto c = std::dynamic_pointer_cast<Client>(utilizatori[idx]);
        if(c) {
            std::cout << "adresa curenta: " << c->getAdresaLivrare() << "\n";
            std::string adresaNoua;
            std::cin.ignore();
            std::cout << "adresa noua: "; 
            std::getline(std::cin, adresaNoua);
            c->setAdresaLivrare(adresaNoua);
            std::cout << "adresa actualizata!\n";
        } else {
            std::cout << "utilizatorul selectat nu este un client!\n";
        }
    }
    else {
        std::cout << "optiune invalida!\n";
    }
}

// sterge
void Meniu::meniuSterge() {
    std::cout << "ce doriti sa stergeti?\n";
    std::cout << "1. utilizator\n";
    std::cout << "2. restaurant\n";
    std::cout << "alege: ";
 
    int opt; 
    std::cin >> opt;
    std::cout << "\n";
 
    if (opt == 1) {
        if (repoUtilizatori.getElemente().empty()) { 
            std::cout << "nu exista utilizatori!\n"; 
            return; 
        }
 
        repoUtilizatori.afiseazaToate();
 
        int idx; 
        std::cout << "selecteaza utilizatorul de sters (index): "; 
        std::cin >> idx;

        if (repoUtilizatori.sterge(idx)) { 
            std::cout << "utilizator sters!\n";
        } else {
            std::cout << "index invalid!\n";
        } 
    }
    else if (opt == 2) {
        if (repoRestaurante.getElemente().empty()) { 
            std::cout << "nu exista restaurante!\n"; 
            return; 
        }

        repoRestaurante.afiseazaToate();
 
        int idx; 
        std::cout << "selecteaza restaurantul de sters (index): "; 
        std::cin >> idx;

        if (repoRestaurante.sterge(idx)) { 
            std::cout << "restaurant sters!\n";
        } else {
            std::cout << "index invalid!\n";
        } 
    }
    else {
        std::cout << "optiune invalida!\n";
    }
}

// afisare
void Meniu::meniuAfiseaza() {
    std::cout << "ce doriti sa afisati?\n";
    std::cout << "1. utilizatori\n";
    std::cout << "2. restaurante\n";
    std::cout << "3. comenzi\n";
    std::cout << "4. recenzii\n";
    std::cout << "alege: ";
 
    int opt; 
    std::cin >> opt;
    std::cout << "\n";
 
    if (opt == 1) {
        std::cout << "UTILIZATORI:\n"; 
        repoUtilizatori.afiseazaToate(); 
    }
    else if (opt == 2) {
        std::cout << "RESTAURANTE:\n";
        repoRestaurante.afiseazaToate();
    }
    else if (opt == 3) {
        std::cout << "COMENZI:\n";
        repoComenzi.afiseazaToate();
    }
    else if (opt == 4) {
        std::cout << "RECENZII:\n";
        repoRecenzii.afiseazaToate();
    }
    else {
        std::cout << "optiune invalida!\n";
    }
}

void Meniu::salveazaDate() {
    nlohmann::json j;

    // salvam toti utilizatorii
    j["utilizatori"] = nlohmann::json::array();
    for(auto& u : repoUtilizatori.getElemente()) {
        j["utilizatori"].push_back(u->toJson());
    }

    // scriem in fisier
    std::ofstream file("baza_de_date.json");
    file << j.dump(4); // 4 spatii
    std::cout << "\n DATELE au fost salvate cu succes!\n";
}

void Meniu::incarcaDate() {
    std::ifstream file("baza_de_date.json");
    if(!file.is_open()) {
        std::cout << "\nBaza de date este goala. Se porneste de la zero.\n";
        return;
    }

    nlohmann::json j;
    file >> j;

    // citim utilizatorii
    if(j.contains("utilizatori")) {
        for(auto& item : j["utilizatori"]) {
            if(item["tip"] == "client") {
                repoUtilizatori.adauga(std::make_shared<Client>(item["nume"], item["telefon"], item["adresa"]));
            } else if(item["tip"] == "curier") {
                repoUtilizatori.adauga(std::make_shared<Curier>(item["nume"], item["telefon"], item["vehicul"]));
            }
        }
    }
    std::cout << "\nDatele au fost incarcate cu succes!\n";
}
