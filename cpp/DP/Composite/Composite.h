#pragma once
#include "Objects.h"
#include <iostream>
#include <vector>
#include <string>

class Group : public GraphicObject
{
public:
	std::string name;
	explicit Group(const std::string& name) : name(name){}
	void draw() override {
		std::cout << "Group " << name << '\n';
		for (auto& o : objects)
		{
			o->draw();
		}
	}
	std::vector <std::unique_ptr<GraphicObject>> objects;
};
