#pragma once
#include "Decorator.h"

class ScrollDecorator : public Decorator {
public:
	ScrollDecorator(Component& cmp, size_t size = 1) : Decorator(cmp), scrollSize(size) {}

	void draw() const override {
		cmp->draw();
		drawScroll();
	}
	void drawScroll() const {
		std::cout << " with a scroller of size " << scrollSize << '\n';
	}
	void setScrollSize(size_t size) {
		scrollSize = size;
	}
private:
	size_t scrollSize;
};