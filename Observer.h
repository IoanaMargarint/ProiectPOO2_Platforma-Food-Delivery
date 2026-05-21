#pragma once
#include <iostream>
#include <string>

class IObserver {
public:
    virtual void update(const std::string& mesaj) = 0;
    virtual ~IObserver() = default;
};