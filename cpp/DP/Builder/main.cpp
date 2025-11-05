#include "Director.h"

int main() {
    WoodHouseBuilder builder;
    Director director(&builder);

    director.make("pool");
    House* house = builder.getResult();
    house->show();
    return 0;
}
