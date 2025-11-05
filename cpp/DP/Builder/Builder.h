#pragma once
#include <string>
#include "House.h"

class HouseBuilder {
public:
    virtual void reset() = 0;
    virtual void buildHouse(const std::string&) = 0;
    virtual void buildPool() = 0;
    virtual void buildGarden() = 0;
    virtual void buildGarage() = 0;
};


class WoodHouseBuilder : public HouseBuilder {
public:

    void reset() override {
        product = new WoodHouse;
    }

    void buildHouse(const std::string& type) override {
        product->setHouse(type);
    }
    void buildPool() override {
        product->setPool();

    }
    void buildGarden() override {
        product->setGarden();

    }
    void buildGarage() override {
        product->setGarage();

    }
    House* getResult() {
        return product;
    }
    ~WoodHouseBuilder() {
        delete product;
    }
private:
    House* product;

};

class StoneHouseBuilder : public HouseBuilder {
public:
    void reset() override {
        product = new StoneHouse;
    }
    void buildHouse(const std::string& type) override {
        product->setHouse(type);

    }
    void buildPool() override {
        product->setPool();

    }
    void buildGarden() override {
        product->setGarden();

    }
    void buildGarage() {
        product->setGarage();

    }
    House* getResult() {
        return product;
    }
    ~StoneHouseBuilder() {
        delete product;
    }
private:
    House* product;
};


