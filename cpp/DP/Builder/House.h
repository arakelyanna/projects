#pragma once

class House
{
public:
    House() :house("simple"), pool(false), garage(false), garden(false) {}
    virtual void setHouse(const std::string&) = 0;
    virtual void setPool() = 0;
    virtual void setGarden() = 0;
    virtual void setGarage() = 0;
    virtual void show() = 0;
protected:
    std::string house;
    bool garage;
    bool garden;
    bool pool;
};

class WoodHouse : public House {
public:
    WoodHouse() : House() {}
    void setHouse(const std::string& HouseType) {
        house = HouseType;
    }

    void setPool() {
        pool = true;
    }
    void setGarden() {
        garden = true;
    }
    void setGarage() {
        garage = true;
    }
    void show() override {
        std::cout << "wood house: " << house <<
            "\ngarage: " << garage <<
            "\ngarden: " << garden <<
            "\npool: " << pool << std::endl;
    }

};


class StoneHouse : public House {
public:
    StoneHouse() : House() {}
    void setHouse(const std::string& HouseType) {
        house = HouseType;
    }

    void setPool() {
        pool = true;

    }
    void setGarden() {
        garden = true;
    }
    void setGarage() {
        garage = true;
    }
    void show() override {
        std::cout << "stone house: " << house <<
            "\ngarage: " << garage <<
            "\ngarden: " << garden <<
            "\npool: " << pool << std::endl;
    }

};
