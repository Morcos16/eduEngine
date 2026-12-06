#pragma once

#include <queue>
#include "Event.hpp"
#include "Subject.hpp"
#include "Observer.hpp"

class EventQueue
{
private:
	std::queue<Event> eventQueue;

	Subject subject;

public:
	void AddToQueue(Event event);

	void ProcessEvent();

	void ProcessEvents();

	void RegisterObserver(Observer* observer);

	void UnregisterObserver(Observer* observer);
};