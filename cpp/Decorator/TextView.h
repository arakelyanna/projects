#pragma once
#include <iostream>
#include <string>
#include "Component.h"

class TextView : public Component {
public:
	TextView(const std::string& text) : content(text) {}
	void draw() const override {
		std::cout << content;
	}
private:
	std::string content;
};