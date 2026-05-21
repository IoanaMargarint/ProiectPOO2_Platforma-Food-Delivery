#pragma once
#include <iostream>
#include <vector>
#include <memory>

template <typename T>
class Repository {
private:
    std::vector<std::shared_ptr<T>> elemente;

public:
    // adaugare
    void adauga(std::shared_ptr<T> element) {
        elemente.push_back(element);
    }

    // afisare
    void afiseazaToate() const {
        if(elemente.empty()) {
            std::cout << " (lista este goala)\n";
            return;
        }

        for (size_t i = 0; i < elemente.size(); i++) {
            std::cout << i << ". ";
            elemente[i]->afisare();
        }
    }

    // stergere
    bool sterge(int index) {
        if(index >= 0 && static_cast<size_t>(index) < elemente.size()) {
            elemente.erase(elemente.begin() + index);
            return true;
        }
        return false;
    }

    // accesare element (pt modificari)
    std::shared_ptr<T> get(int index) const {
        if(index >= 0 && static_cast<size_t>(index) < elemente.size()) {
            return elemente[index];
        }
        return nullptr;
    }

    // obtinerea tuturor elementelor
    const std::vector<std::shared_ptr<T>>& getElemente() const {
        return elemente;
    }
};