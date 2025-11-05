#include <iostream>
#include "BorderDecorator.h"

int main()
{
    Component* cmp = new TextView("Hello, World!");

    BorderDecorator borderedText = BorderDecorator(*cmp, 1.4);

    borderedText.draw();
    
}
