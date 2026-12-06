#pragma once

#include "Observer.hpp"
#include "Event.hpp"
#include <vector>

class Subject
{
private:
	std::vector <Observer*> observers;
 
public:
	void RegisterObserver(Observer* observer);

	void UnregisterObserver(Observer* observer);

	void NotifyObservers(const Event& event);
};