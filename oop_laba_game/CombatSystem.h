#pragma once

#include "Unit.h"
#include "LoggingProxy.h"

class CombatSystem {
private:
	LoggingProxy* logger = nullptr;

public:
	int calculateDamage(Unit& attacker, Unit& target);
	void attack(Unit& attacker, Unit& target);
	void setLogger(LoggingProxy* logger);
};