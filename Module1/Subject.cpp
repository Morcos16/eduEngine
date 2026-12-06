#include "Subject.hpp"
#include "Observer.hpp"
#include <vector>
#include <algorithm>


void Subject::RegisterObserver(Observer* observer)
{
	if (observer == nullptr)
		return;

	bool unique = std::find(observers.begin(), observers.end(), observer) == observers.end();
	
	if (unique)
		observers.push_back(observer);
}

void Subject::UnregisterObserver(Observer* observer)
{
	std::erase(observers, observer);
}

void Subject::NotifyObservers(const Event& event)
{
	for (Observer* ob : observers)
	{
		ob->OnNotify(event);
	}
}