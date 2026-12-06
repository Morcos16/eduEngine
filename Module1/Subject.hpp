#pragma once

#include "Observer.hpp"
#include <vector>

class Subject
{
private:
	std::vector <Observer*> observers;
 
public:
	void RegisterObserver(Observer* observer);

	void UnregisterObserver(Observer* observer);

	void NotifyObservers(int eventType, int id, int value);
};