#include <queue>
#include <iostream>
#include "Event.hpp"
#include "EventQueue.hpp"
#include "Subject.hpp"
#include "Observer.hpp"

void EventQueue::AddToQueue(Event event)
{
	eventQueue.push(event);
}

void EventQueue::RegisterObserver(Observer* observer)
{
	subject.RegisterObserver(observer);
}

void EventQueue::UnregisterObserver(Observer* observer)
{
	subject.UnregisterObserver(observer);
}

void EventQueue::ProcessEvent()
{
	bool queEmpty = eventQueue.empty();

	if (!queEmpty)
	{
		Event event = eventQueue.front();

		eventQueue.pop();

		subject.NotifyObservers(event);
	}
}

void EventQueue::ProcessEvents()
{
	int queSize = eventQueue.size();

	for (int i = 0; i < queSize; i++)
	{
		ProcessEvent();
	}
}