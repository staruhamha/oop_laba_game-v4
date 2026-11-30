#include "TerrainMap.h"
#include "TerrainProxy.h"
#include "TerrainTypes.h"
#include <iostream>
#include <windows.h>
#include "LoggingProxy.h"
#include "LogEvent.h"
#include <string>

TerrainMap::TerrainMap(int width, int height) {
	map.resize(height);
	neutralObjects.resize(height);

	for (int y = 0; y < height; y++) {
		map[y].resize(width);
		neutralObjects[y].resize(width);
	}
}

void TerrainMap::setLogger(LoggingProxy* logger) {
	this->logger = logger;
}

Terrain* TerrainMap::getTerrain(int x, int y) const {
	if (x < 0 || y < 0 || y >= map.size() || x >= map[y].size()) {
		return nullptr;
	}

	return map[y][x].get();
}

void TerrainMap::setTerrain(int x, int y, std::unique_ptr<Terrain> terrain) {
	if (x >= 0 && y >= 0 && y < map.size() && x < map[y].size()) {
		if (terrain == nullptr) {
			map[y][x].reset();

			if (logger) {
				logger->log(LogEvent("INFO", "ENV",
					"Удалён ландшафт в клетке (" + std::to_string(x) +
					", " + std::to_string(y) + ")"));
			}
			return;
		}

		std::shared_ptr<Terrain> realTerrain = std::move(terrain);
		map[y][x] = std::make_unique<TerrainProxy>(realTerrain);

		if (logger) {
			logger->log(LogEvent("INFO", "ENV",
				"Изменён ландшафт в клетке (" + std::to_string(x) +
				", " + std::to_string(y) + ")"));
		}
	}
}

NeutralObject* TerrainMap::getNeutralObjectAt(int x, int y) const {
	if (x < 0 || y < 0 || y >= neutralObjects.size() || x >= neutralObjects[y].size()) {
		return nullptr;
	}

	return neutralObjects[y][x].get();
}


void TerrainMap::setNeutralObjectAt(int x, int y, std::shared_ptr<NeutralObject> object) {
	if (x >= 0 && y >= 0 && y < neutralObjects.size() && x < neutralObjects[y].size()) {
		neutralObjects[y][x] = object;

		if (object != nullptr) {
			object->setLogger(logger);
		}

		if (logger) {
			if (object != nullptr) {
				logger->log(LogEvent("INFO", "ENV",
					"Размещён нейтральный объект в клетке (" +
					std::to_string(x) + ", " + std::to_string(y) + ")"));
			}
			else {
				logger->log(LogEvent("INFO", "ENV",
					"Удалён нейтральный объект из клетки (" +
					std::to_string(x) + ", " + std::to_string(y) + ")"));
			}
		}
	}
}

int TerrainMap::getWidth() const {
	if (map.empty()) {
		return 0;
	}

	return static_cast<int>(map[0].size());
}


int TerrainMap::getHeight() const {
	return static_cast<int>(map.size());
}

