#include <iostream>
#include "Composite.h"

void yuniq(std::unique_ptr<GraphicObject> obj) {
    obj->draw();
}

int main()
{
    Circle c1, c2;
    Rectangle r1, r2, r3;
    Group  group("Group1");
    group.objects.push_back(std::make_unique<Circle>(c1));
    group.objects.push_back(std::make_unique<Circle>(c2));
    group.objects.push_back(std::make_unique<Rectangle>(r1));
    group.objects.push_back(std::make_unique<Rectangle>(r3));
    group.objects.push_back(std::make_unique<Rectangle>(r3));


    yuniq(std::make_unique<Rectangle>(r1));
    group.draw();
}
