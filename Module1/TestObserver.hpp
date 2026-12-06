#pragma once

#include "Observer.hpp"
#include <iostream>

class TestObserver : public Observer
{
public: 
	void OnNotify(int eventType, int id, int value) override
	{
		std::cout <<eventType;
		std::cout << std::endl;
		std::cout <<id;
		std::cout << std::endl;
		std::cout << value;
		std::cout << std::endl;
	}
};