#include "Base.h"
#include "Factories.h"
#include <iostream>
#include <ostream>
#include "Building.h"
#include "LogEvent.h"
#include <string>

Base::Base(int health, int maxUnits, int defenseLevel, int resources) : health(health), maxUnits(maxUnits), unitCount(0), defenseLevel(defenseLevel), resources(resources) {
}

void Base::setLogger(LoggingProxy* logger) {
	this->logger = logger;
}

int Base::getHealth() const {
	return health;
}

int Base::getMaxUnits() const {
	return maxUnits;
}

void Base::setDefenseLevel(int defenseLevel) {
	this->defenseLevel = defenseLevel;

	if (logger) {
		logger->log(LogEvent("INFO", "BASE",
			"Изменён уровень защиты базы: " + std::to_string(defenseLevel)));
	}
}

int Base::getResources() const {
	return resources;
}

int Base::getUnitCount() const {
	return unitCount;
}


void Base::setHealth(int health) {
	this->health = health;

	if (logger) {
		logger->log(LogEvent("INFO", "BASE",
			"Изменено здоровье базы: " + std::to_string(health)));
	}
}


int Base::getDefenseLevel() const {
	return defenseLevel;
}


void Base::addResources(int amount) {
	resources += amount;

	if (logger) {
		logger->log(LogEvent("INFO", "BASE",
			"Изменение ресурсов базы на " + std::to_string(amount) +
			". Текущее количество: " + std::to_string(resources)));
	}
}

const std::vector<std::shared_ptr<Unit>>& Base::getUnits() const {
	return units;
}

void Base::onUnitEvent(const UnitEvent& event) {
	switch (event.type) {
	case UnitEventType::Created:
		unitCount++;
		std::cout << "Юнит создан." << std::endl;

		if (logger) {
			logger->log(LogEvent("INFO", "BASE",
				"Создан юнит ID: " + std::to_string(event.unitId)));
		}
		break;

	case UnitEventType::Damaged:
		std::cout << "Юнит получил урон: " << event.damage << std::endl;

		if (logger) {
			logger->log(LogEvent("WARNING", "BASE",
				"Юнит ID " + std::to_string(event.unitId) +
				" получил урон: " + std::to_string(event.damage)));
		}
		break;

	case UnitEventType::Destroyed:
		if (unitCount > 0) {
			unitCount--;
		}
		std::cout << "Юнит устранён." << std::endl;

		if (logger) {
			logger->log(LogEvent("INFO", "BASE",
				"Уничтожен юнит ID: " + std::to_string(event.unitId)));
		}
		break;
	}
}

void Base::addUnit(const std::shared_ptr<Unit>& unit) {
	if (unit != nullptr && unitCount < maxUnits) {
		units.push_back(unit);
		unit->subscribe(this);
		unit->notify(UnitEvent(UnitEventType::Created, unit->getId(), 0));
	}
}

std::shared_ptr<Unit> Base::createUnit(int x, int y, const std::string& type) {
	if (unitCount >= maxUnits) {
		return nullptr;
	}

	std::unique_ptr<Unit> newUnit;

	AssaultFactory assaultFactory;
	MarksmanFactory marksmanFactory;
	SpecialistFactory specialistFactory;
	JetpackFactory jetpackFactory;

	newUnit = assaultFactory.createUnit(x, y, type);

	if (newUnit == nullptr) {
		newUnit = marksmanFactory.createUnit(x, y, type);
	}

	if (newUnit == nullptr) {
		newUnit = specialistFactory.createUnit(x, y, type);
	}

	if (newUnit == nullptr) {
		newUnit = jetpackFactory.createUnit(x, y, type);
	}

	if (newUnit == nullptr) {
		return nullptr;
	}

	std::shared_ptr<Unit> unit = std::move(newUnit);

	if (logger) {
		unit->setLogger(logger);
	}

	addUnit(unit);

	if (logger) {
		logger->log(LogEvent("INFO", "BASE",
			"База создала юнита: " + unit->getType() +
			", ID: " + std::to_string(unit->getId())));
	}

	return unit;
}

std::shared_ptr<Unit> Base::getUnit(int unitId) const {
	for (const auto& unit : units) {
		if (unit->getId() == unitId) {
			return unit;
		}
	}

	return nullptr;
}

void Base::removeUnit(int unitId) {
	for (auto it = units.begin(); it != units.end(); ++it) {
		if ((*it)->getId() == unitId) {
			(*it)->unsubscribe(this);
			units.erase(it);
			break;
		}
	}
}

void Base::addBuilding(const std::shared_ptr<Building>& building) {
	if (building != nullptr) {
		buildings.push_back(building);

		if (logger) {
			logger->log(LogEvent("INFO", "BASE",
				"Построено здание ID: " + std::to_string(building->getId())));
		}
	}
}

std::shared_ptr<Building> Base::getBuilding(int buildingId) const {
	for (const auto& building : buildings) {
		if (building->getId() == buildingId) {
			return building;
		}
	}

	return nullptr;
}

int Base::getBuildingCount() const {
	return static_cast<int>(buildings.size());
}

const std::vector<std::shared_ptr<Building>>& Base::getBuildings() const {
	return buildings;
}

std::ostream& operator<<(std::ostream& os, const Base& base) {
	os << "Base Health: " << base.getHealth()
		<< ", Max Units: " << base.getMaxUnits()
		<< ", Unit Count: " << base.getUnitCount()
		<< ", Defense Level: " << base.getDefenseLevel()
		<< ", Resources: " << base.getResources();

	return os;
}
