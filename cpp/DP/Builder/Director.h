#pragma once
#include <iostream>
#include <string>
#include <memory>
#include "House.h"
#include "Builder.h"

class Director {
public:
    Director(HouseBuilder* builder) : builder(builder) {}

    void changeBuilder(HouseBuilder* builder) {
        this->builder = builder;
    }

    void make(std::string type) {
        builder->reset();
        if (type == "simple") {
            builder->buildHouse(type);
        }
        else if (type == "garden")
        {
            builder->buildHouse(type);
            builder->buildGarden();
        }
        else if (type == "pool")
        {
            builder->buildHouse(type);
            builder->buildPool();
        }
        else if (type == "garage")
        {
            builder->buildHouse(type);
            builder->buildGarage();
        }
        else {
            std::cerr << "no such house type\n";
        }
    }
private:
    HouseBuilder* builder;
};
