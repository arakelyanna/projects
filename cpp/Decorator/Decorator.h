#pragma once
#include "TextView.h"

class Decorator : public Component {
public:
	Decorator(Component& cmp) : cmp(&cmp){}
	void draw() const override {
		cmp->draw();
	}
protected:
	Component* cmp;
};