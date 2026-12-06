#pragma once

#include "Event.hpp"

class Observer
{
public:
	virtual void OnNotify(const Event& event) = 0;

	virtual ~Observer() = default;
};