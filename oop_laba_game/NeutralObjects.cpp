#include "NeutralObjects.h"
#include "DamageStrategy.h"
#include "HealthRestoreStrategy.h"
#include "AttackBoostStrategy.h"
#include "ResourceStrategy.h"
#include "ManaBoostStrategy.h"
#include "LogEvent.h"
#include <string>
#include <ostream>

NeutralObject::NeutralObject(std::shared_ptr<IInteractionStrategy> strategy) : strategy(std::move(strategy)) {
}

void NeutralObject::setLogger(LoggingProxy* logger) {
	this->logger = logger;
}

void NeutralObject::applyStrategy(Unit& unit) {
	if (strategy) {
		strategy->apply(unit);
	}
}


SupplyCrate::SupplyCrate(Base& base, int amount) : NeutralObject(std::make_shared<ResourceStrategy>(base, amount)) {
}

void SupplyCrate::interact(Unit& unit) {
	applyStrategy(unit);

	if (logger) {
		logger->log(LogEvent("INFO", "ENV",
			"SupplyCrate: взаимодействие с юнитом ID " + std::to_string(unit.getId())));
	}
}

void SupplyCrate::operator+(Unit& unit) {
	interact(unit);
}


Mine::Mine(int damage) : NeutralObject(std::make_shared<DamageStrategy>(damage)) {
}

void Mine::interact(Unit& unit) {
	applyStrategy(unit);

	if (logger) {
		logger->log(LogEvent("WARNING", "ENV",
			"Mine: взаимодействие с юнитом ID " + std::to_string(unit.getId())));
	}
}

void Mine::operator-(Unit& unit) {
	interact(unit);
}

PowerCrate::PowerCrate(int amount) : NeutralObject(nullptr), amount(amount) {
}

void PowerCrate::interact(Unit& unit) {
	switch (unit.getTypeInfo().type) {
	case UnitType::Assault: {
		AttackBoostStrategy strategy(amount);
		strategy.apply(unit);
		break;
	}
	case UnitType::Marksman: {
		ManaBoostStrategy strategy(amount);
		strategy.apply(unit);
		break;
	}
	case UnitType::Specialist: {
		HealthRestoreStrategy strategy(amount);
		strategy.apply(unit);
		break;
	}
	case UnitType::JetpackUnit: {
		AttackBoostStrategy strategy(amount);
		strategy.apply(unit);
		break;
	}
	}
	if (logger) {
		logger->log(LogEvent("INFO", "ENV",
			"PowerCrate: взаимодействие с юнитом ID " + std::to_string(unit.getId())));
	}
}

void PowerCrate::operator*(Unit& unit) {
	interact(unit);
}


Dispenser::Dispenser(int amount) : NeutralObject(std::make_shared<HealthRestoreStrategy>(amount)) {
}

void Dispenser::interact(Unit& unit) {
	applyStrategy(unit);

	if (logger) {
		logger->log(LogEvent("INFO", "ENV",
			"Dispenser: взаимодействие с юнитом ID " + std::to_string(unit.getId())));
	}
}

void Dispenser::operator/(Unit& unit) {
	interact(unit);
}

std::ostream& operator<<(std::ostream& os, const NeutralObject& object) {
	if (dynamic_cast<const SupplyCrate*>(&object)) {
		os << "Neutral Object: SupplyCrate";
	}
	else if (dynamic_cast<const Mine*>(&object)) {
		os << "Neutral Object: Mine";
	}
	else if (dynamic_cast<const PowerCrate*>(&object)) {
		os << "Neutral Object: PowerCrate";
	}
	else if (dynamic_cast<const Dispenser*>(&object)) {
		os << "Neutral Object: Dispenser";
	}
	else {
		os << "Neutral Object: Unknown";
	}

	return os;
}