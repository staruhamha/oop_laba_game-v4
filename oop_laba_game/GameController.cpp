#include "GameController.h"
#include "NeutralObjects.h"
#include "LogEvent.h"
#include <iostream>

GameController::GameController(int baseHealth, int maxUnits, int defenseLevel, int resources, int mapWidth, int mapHeight) {
	base = std::make_shared<Base>(baseHealth, maxUnits, defenseLevel, resources);
	terrainMap = std::make_shared<TerrainMap>(mapWidth, mapHeight);
}

Base& GameController::getBase() {
	return *base;
}

const Base& GameController::getBase() const {
	return *base;
}

TerrainMap& GameController::getTerrainMap() {
	return *terrainMap;
}

const TerrainMap& GameController::getTerrainMap() const {
	return *terrainMap;
}

void GameController::setLogger(LoggingProxy* logger) {
	this->logger = logger;

	for (const auto& unit : base->getUnits()) {
		unit->setLogger(logger);
	}
}

std::shared_ptr<Unit> GameController::createUnit(const UnitFactory& factory, int x, int y, const std::string& type) {
	std::unique_ptr<Unit> unit = factory.createUnit(x, y, type);

	if (unit == nullptr) {
		return nullptr;
	}

	std::shared_ptr<Unit> sharedUnit = std::move(unit);

	if (logger) {
		sharedUnit->setLogger(logger);
	}

	base->addUnit(sharedUnit);

	if (logger) {
		logger->log(LogEvent("INFO", "GameController",
			"Создан юнит: " + sharedUnit->getType() +
			", ID: " + std::to_string(sharedUnit->getId())));
	}

	std::cout << "Создан юнит с ID: " << sharedUnit->getId() << std::endl;

	return sharedUnit;
}

bool GameController::moveUnit(Unit& unit, int dx, int dy) {
	int newX = unit.getX() + dx;
	int newY = unit.getY() + dy;

	if (newX < 0 || newY < 0 ||
		newX >= terrainMap->getWidth() || newY >= terrainMap->getHeight()) {
		std::cout << "Нельзя переместиться за пределы карты." << std::endl;

		if (logger) {
			logger->log(LogEvent("WARNING", "GameController",
				"Юнит ID " + std::to_string(unit.getId()) + " попытался выйти за пределы карты"));
		}

		return false;
	}

	Terrain* terrain = terrainMap->getTerrain(newX, newY);

	if (terrain == nullptr) {
		std::cout << "В этой клетке не задан ландшафт." << std::endl;

		if (logger) {
			logger->log(LogEvent("WARNING", "GameController",
				"Для клетки перемещения юнита не задан ландшафт"));
		}

		return false;
	}

	UnitType type = unit.getTypeInfo().type;

	if (!terrain->isPassable(type)) {
		std::cout << "Юнит не может пройти через этот ландшафт." << std::endl;

		if (logger) {
			logger->log(LogEvent("WARNING", "GameController",
				"Юнит ID " + std::to_string(unit.getId()) + " не может пройти через ландшафт"));
		}

		return false;
	}

	float speedModifier = terrain->getSpeedModifier(type);
	int defenseBonus = terrain->getDefenseBonus(type);

	unit.move(dx, dy);

	std::cout << "Юнит переместился на (" << newX << ", " << newY << ")." << std::endl;
	std::cout << "Модификатор скорости: " << speedModifier << std::endl;
	std::cout << "Бонус защиты: " << defenseBonus << std::endl;

	return true;
}

bool GameController::removeDestroyedUnit(const Unit& unit) {
	if (!unit.getHealth().isZero()) {
		std::cout << "Юнит ещё жив. Удаление невозможно." << std::endl;
		return false;
	}

	base->removeUnit(unit.getId());

	std::cout << "Уничтоженный юнит удалён из базы." << std::endl;
	return true;
}

bool GameController::interactWithObject(Unit& unit) {
	NeutralObject* object = terrainMap->getNeutralObjectAt(unit.getX(), unit.getY());

	if (object == nullptr) {
		std::cout << "На этой клетке нет нейтрального объекта." << std::endl;
		return false;
	}

	if (logger) {
		object->setLogger(logger);
	}

	if (SupplyCrate* crate = dynamic_cast<SupplyCrate*>(object)) {
		*crate + unit;
	}
	else if (Mine* mine = dynamic_cast<Mine*>(object)) {
		*mine - unit;
	}
	else if (PowerCrate* powerCrate = dynamic_cast<PowerCrate*>(object)) {
		*powerCrate* unit;
	}
	else if (Dispenser* dispenser = dynamic_cast<Dispenser*>(object)) {
		*dispenser / unit;
	}
	else {
		std::cout << "Неизвестный тип нейтрального объекта." << std::endl;
		return false;
	}

	std::cout << "Юнит взаимодействовал с нейтральным объектом." << std::endl;

	return true;
}
