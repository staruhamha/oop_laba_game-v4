#include "Tests.h"
#include "GameController.h"
#include "Factories.h"
#include "LoggingProxy.h"
#include <iostream>

void checkTest(const std::string& name, bool condition) {
	if (condition) {
		std::cout << "Тест пройден: " << name << "\n";
	}
	else {
		std::cout << "Тест не пройден: " << name << "\n";
	}
}

void testLogging() {
	LoggingProxy logger;
	logger.setLoggerFromString("console");
	logger.setFormatterFromString("text");

	GameController controller(1000, 3, 0, 100, 3, 3);
	controller.setLogger(&logger);

	AssaultFactory factory;

	auto unit = controller.createUnit(factory, 0, 0, "Soldier");

	checkTest("Создание юнита",
		unit != nullptr);

	checkTest("Счётчик базы после создания",
		controller.getBase().getUnitCount() == 1);

	if (unit != nullptr) {
		std::cout << "\nПроверка уничтожения юнита\n";

		unit->takeDamage(10000);

		checkTest("Счётчик базы после уничтожения",
			controller.getBase().getUnitCount() == 0);

		controller.removeDestroyedUnit(*unit);
	}
}

void runTests() {
	std::cout << "\nТестирование логирования\n";

	testLogging();

	std::cout << "\nТестирование завершено\n";
}
