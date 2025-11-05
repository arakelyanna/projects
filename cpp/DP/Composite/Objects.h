#pragma once
#include <iostream>


class GraphicObject
{
public:
	virtual void draw() = 0;

};

class Circle : public GraphicObject
{
public:
	void draw() {
		std::cout << "draw a circle\n";
	}
};


class Rectangle : public GraphicObject
{
public:
	void draw() {
		std::cout << "draw a rectangle\n";
	}
};
