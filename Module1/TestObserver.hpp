#pragma once

#include "Observer.hpp"
#include <iostream>
#include <string>

class TestObserver : public Observer
{
public: 
	void OnNotify(const Event& event) override
	{
		int eventType = static_cast <int>(event.eventType);

		auto eventID = entt::to_integral(event.id);

		std::cout << eventType;
		std::cout << std::endl;
		std::cout << eventID;
		std::cout << std::endl;
		if (std::holds_alternative<float>(event.value))
			std::cout << std::get<float>(event.value);
		else if (std::holds_alternative<int>(event.value))
			std::cout << std::get<int>(event.value);
		else if (std::holds_alternative<bool>(event.value))
		{
			std::string value = std::get<bool>(event.value) ? "true" : "false";
			std::cout << value;
		}
		else if (std::holds_alternative<glm::vec3>(event.value))
		{
			glm:: vec3 value = std::get<glm::vec3>(event.value);
			std::cout << "X: ";
			std::cout << value.x;
			std::cout << std::endl;
			std::cout << "Y: ";
			std::cout << value.y;
			std::cout << std::endl;
			std::cout << "Z: ";
			std::cout << value.z;
		}
		std::cout << std::endl;
	}
};