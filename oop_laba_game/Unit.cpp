#include "Unit.h"
#include <algorithm>
#include <ostream>
#include "LoggingProxy.h"
#include "LogEvent.h"

namespace {
    int nextUnitId = 1;
}

Unit::Unit(int x, int y, const Health& health, const Armor& armor, const Attack& attack, UnitType type) : id(nextUnitId++), x(x), y(y), mana(0), currentOrder(""), health(health), armor(armor), attackComponent(attack), typeInfo(UnitTypeInfo::getInfo(type)) {
}

Unit::Unit(const Unit& other) : id(nextUnitId++), x(other.x), y(other.y), mana(other.mana), wood(other.wood), metal(other.metal), energy(other.energy), currentOrder(other.currentOrder), health(other.health), armor(other.armor),attackComponent(other.attackComponent), typeInfo(other.typeInfo) {
}

Unit::~Unit() = default;

int Unit::getId() const 
{
    return id; 
}

int Unit::getX() const
{
    return x;
}

int Unit::getY() const
{
    return y;
}

const std::string& Unit::getCurrentOrder() const {
    return currentOrder;
}

void Unit::setCurrentOrder(const std::string& order) {
    currentOrder = order;

    if (logger) {
        logger->log(LogEvent("INFO", "Unit",
            "Юнит ID " + std::to_string(id) +
            " получил приказ: " + order));
    }
}

const Health& Unit::getHealth() const
{
    return health;
}

const Armor& Unit::getArmor() const
{
    return armor;
}

const Attack& Unit::getAttack() const
{
    return attackComponent;
}

int Unit::getMana() const {
    return mana;
}

void Unit::increaseMana(int amount) {
    if (amount > 0) {
        mana += amount;

        if (logger) {
            logger->log(LogEvent("INFO", "UNIT",
                "Юнит ID " + std::to_string(id) +
                " увеличил ману на " + std::to_string(amount)));
        }
    }
}

int Unit::getWood() const {
    return wood;
}

int Unit::getMetal() const {
    return metal;
}

int Unit::getEnergy() const {
    return energy;
}

void Unit::addWood(int amount) {
    if (amount > 0) {
        wood += amount;

        if (logger) {
            logger->log(LogEvent("INFO", "UNIT",
                "Юнит ID " + std::to_string(id) +
                " получил дерево: " + std::to_string(amount)));
        }
    }
}

void Unit::addMetal(int amount) {
    if (amount > 0) {
        metal += amount;

        if (logger) {
            logger->log(LogEvent("INFO", "UNIT",
                "Юнит ID " + std::to_string(id) +
                " получил металл: " + std::to_string(amount)));
        }
    }
}

void Unit::addEnergy(int amount) {
    if (amount > 0) {
        energy += amount;

        if (logger) {
            logger->log(LogEvent("INFO", "UNIT",
                "Юнит ID " + std::to_string(id) +
                " получил энергию: " + std::to_string(amount)));
        }
    }
}

void Unit::move(int dx, int dy)
{
    x += dx;
    y += dy;

    if (logger) {
        logger->log(LogEvent("INFO", "UNIT",
            "Юнит ID " + std::to_string(id) +
            " переместился на (" + std::to_string(x) +
            ", " + std::to_string(y) + ")"));
    }
}

void Unit::takeDamage(int damage) {
    bool wasAlive = !health.isZero();

    int remainDamage = armor.reduceDamage(damage);
    health.decrease(remainDamage);

    notify(UnitEvent(UnitEventType::Damaged, id, remainDamage));

    if (logger) {
        logger->log(LogEvent("WARNING", "UNIT",
            "Юнит ID " + std::to_string(id) +
            " получил урон: " + std::to_string(remainDamage)));
    }

    if (wasAlive && health.isZero()) {
        notify(UnitEvent(UnitEventType::Destroyed, id, 0));

        if (logger) {
            logger->log(LogEvent("ALERT", "UNIT",
                "Юнит ID " + std::to_string(id) + " уничтожен"));
        }
    }
}

void Unit::takeDamageAfterArmor(int damage) {
    bool wasAlive = !health.isZero();

    health.decrease(damage);

    notify(UnitEvent(UnitEventType::Damaged, id, damage));

    if (logger) {
        logger->log(LogEvent("WARNING", "UNIT",
            "Юнит ID " + std::to_string(id) +
            " получил урон: " + std::to_string(damage)));
    }

    if (wasAlive && health.isZero()) {
        notify(UnitEvent(UnitEventType::Destroyed, id, 0));

        if (logger) {
            logger->log(LogEvent("ALERT", "UNIT",
                "Юнит ID " + std::to_string(id) + " уничтожен"));
        }
    }
}

void Unit::restoreHealth(int amount) {
    health.increase(amount);

    if (logger && amount > 0) {
        logger->log(LogEvent("INFO", "UNIT",
            "Юнит ID " + std::to_string(id) +
            " восстановил здоровье на " + std::to_string(amount)));
    }
}

void Unit::increaseAttack(int amount) {
    attackComponent.setDamage(attackComponent.getDamage() + amount);

    if (logger && amount > 0) {
        logger->log(LogEvent("INFO", "UNIT",
            "Юнит ID " + std::to_string(id) +
            " увеличил атаку на " + std::to_string(amount)));
    }
}

int Unit::calculateDamage() const {
    return attackComponent.calculateDamage(0);
}

void Unit::attack(Unit& target) const {
    int damage = calculateDamage();
    target.takeDamage(damage);

    if (logger) {
        logger->log(LogEvent("INFO", "UNIT",
            "Юнит ID " + std::to_string(id) +
            " атаковал юнита ID " + std::to_string(target.getId()) +
            ", нанесённый урон: " + std::to_string(damage)));
    }
}

const UnitTypeInfo& Unit::getTypeInfo() const {
    return *typeInfo;
}

void Unit::setLogger(LoggingProxy* logger) {
    this->logger = logger;
}

void Unit::subscribe(IObserver* observer) {
    if (observer != nullptr &&
        std::find(observers.begin(), observers.end(), observer) == observers.end()) {
        observers.push_back(observer);
    }
}

void Unit::unsubscribe(IObserver* observer) {
    observers.erase(std::remove(observers.begin(), observers.end(), observer), observers.end());
}

void Unit::notify(const UnitEvent& event) {
    std::vector<IObserver*> observersCopy = observers;

    for (IObserver* observer : observersCopy) {
        observer->onUnitEvent(event);
    }
}

std::ostream& operator<<(std::ostream& os, const Unit& unit) {
    os << "Unit ID: " << unit.getId()
        << ", Type: " << unit.getType()
        << ", Position: (" << unit.getX() << ", " << unit.getY() << ")"
        << ", Health: " << unit.getHealth().getCurrentHealth()
        << "/" << unit.getHealth().getMaxHealth()
        << ", Armor: " << unit.getArmor().getCurrentArmor()
        << "/" << unit.getArmor().getMaxArmor()
        << ", Attack: " << unit.getAttack().getDamage();

    return os;
}
