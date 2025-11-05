#pragma once
#include "Decorator.h"

class BorderDecorator : public Decorator {
public:
	BorderDecorator(Component& cmp, double width = 1) : Decorator(cmp), borderWidth(width) {}

	void draw() const override {
		cmp->draw();
		drawBorder();
	}
	void drawBorder() const {
		std::cout << " with a borderline of width " << borderWidth << '\n';
	}
	void setBorder(double width) {
		borderWidth = width;
	}
private:
	double borderWidth;
};