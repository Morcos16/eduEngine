#include "Subject.hpp"
#include "Observer.hpp"
#include <vector>
#include <algorithm>


void Subject::RegisterObserver(Observer* observer)
{
	if (observer == nullptr)
		return;

	bool alreadyExists = std::find(observers.begin(), observers.end(), observer) == observers.end();
	
	if (alreadyExists)
		observers.push_back(observer);
}

void Subject::UnregisterObserver(Observer* observer)
{
	std::erase(observers, observer);
}

void Subject::NotifyObservers(int eventType, int id, int value)
{
	for (Observer* ob : observers)
	{
		ob->OnNotify(eventType, id, value);
	}
}