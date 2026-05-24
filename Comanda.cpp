#include "Comanda.h"
#include <algorithm>

int Comanda::contorComenzi = 0;

Comanda::Comanda(Client* client, Curier* curier, Restaurant* restaurant) : client(client), curier(curier), restaurant(restaurant), pretTotal(0.0) {
    contorComenzi++;
    idComanda = contorComenzi;
    status = "In curs de procesare";
}

Comanda::~Comanda() {
    cosCumparaturi.clear();
}

void Comanda::adaugaInCos(std::shared_ptr<Produs> p) {
    cosCumparaturi.push_back(p);
    pretTotal += p->getPret();
}

void Comanda::calculeazaTotal() {
   pretTotal = 0.0;
    for(const auto& p : cosCumparaturi) {
        double pretCurent = p->getPret();
        pretTotal = pretTotal + pretCurent;
    }
}

void Comanda::afisare() const {
    std::cout << "COMANDA #" << idComanda << "\n";

    std::cout << "\nCLIENT:\n";
    if (client) client->afisare();

    std::cout << "\nCURIER:\n";
    if (curier) curier->afisare();

    std::cout << "\nRESTAURANT:\n";
    if (restaurant) restaurant->afisare();

    std::cout << "\nCOS DE CUMPARATURI:\n";
    if (cosCumparaturi.empty()) {
        std::cout << " ( cosul este gol)\n";
    }
    else {
        for(const auto& p : cosCumparaturi) {
            std::cout << "  - " << p->getNume() << " (" << p->getPret() << " RON)\n";
        }
    } 

std::cout << "TOTAL DE PLATA: " << pretTotal << " RON\n";
}

void Comanda::adaugaObserver(IObserver* obs) {
    if (obs != nullptr) {
        observeri.push_back(obs);
    }
}

void Comanda::notificaObserveri(const std::string& mesaj) const {
    for (IObserver* obs : observeri) {
        obs->update(mesaj);
    }
}

void Comanda::setStatus(const std::string& noulStatus) {
    status = noulStatus;
    // cand schimbam statusul - trimitem mesaj tuturor
    std::string mesajNotificare = "Statusul comenzii #" + std::to_string(idComanda) + " s-a schimbat in: " + status;
    notificaObserveri(mesajNotificare);
}

void Comanda::aplicaDiscount(const IDiscountStrategy* strategie) {
    if(strategie == nullptr) {
        return;
    }   
   
    std::for_each(cosCumparaturi.begin(), cosCumparaturi.end(), [strategie](std::shared_ptr<Produs>& p) {
        double pretNou = strategie->calculeazaPretNou(p->getPret());
        p->setPret(pretNou);
    });

    calculeazaTotal();
}
