#pragma once

class Observer
{
public:
	virtual void OnNotify(int eventType, int id, int value) = 0;

	virtual ~Observer() = default;
};