#include "CombatSystem.h"
#include "LogEvent.h"
#include <string>

int CombatSystem::calculateDamage(Unit& attacker, Unit& target) {
	int enemyArmor = target.getArmor().getCurrentArmor();
	int damage = attacker.getAttack().calculateDamage(enemyArmor);

	if (logger) {
		logger->log(LogEvent("INFO", "COMBAT",
			"Рассчитан урон от юнита ID " +
			std::to_string(attacker.getId()) +
			" против юнита ID " + std::to_string(target.getId()) +
			": " + std::to_string(damage)));
	}

	return damage;
}

void CombatSystem::attack(Unit& attacker, Unit& target) {
	int damage = calculateDamage(attacker, target);
	target.takeDamageAfterArmor(damage);

	if (logger) {
		logger->log(LogEvent("INFO", "COMBAT",
			"Юнит ID " + std::to_string(attacker.getId()) +
			" атаковал юнита ID " + std::to_string(target.getId()) +
			", нанесённый урон: " + std::to_string(damage)));
	}

	if (target.getHealth().getCurrentHealth() <= 0 && logger) {
		logger->log(LogEvent("ALERT", "COMBAT",
			"Юнит ID " + std::to_string(target.getId()) + " уничтожен"));
	}
}

void CombatSystem::setLogger(LoggingProxy* logger) {
	this->logger = logger;
}