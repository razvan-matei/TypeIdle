#include "AutoClicker.h"

AutoClicker::AutoClicker() : BaseComponent(), Upgrade(), timeAccumulator(0.0) {}

AutoClicker::AutoClicker(int id, const std::string& name, double baseCost, double costMultiplier, int level, double bonusValue)
    : BaseComponent(id, name), Upgrade(baseCost, costMultiplier, level, bonusValue), timeAccumulator(0.0) {}

AutoClicker::AutoClicker(const AutoClicker& obj)
    : BaseComponent(obj), Upgrade(obj), timeAccumulator(obj.timeAccumulator) {}

AutoClicker& AutoClicker::operator=(const AutoClicker& obj) {
    if (this != &obj) {
        Upgrade::operator=(obj);
        timeAccumulator = obj.timeAccumulator;
    }
    return *this;
}

AutoClicker::~AutoClicker() {}

void AutoClicker::update(Player& player) {
}

void AutoClicker::tick(double dt, Player& player) {
    if (getLevel() == 0) return;
    timeAccumulator += dt;
    double ticksPerSecond = getBonusValue() * getLevel();
    double timePerTick = 1.0 / ticksPerSecond;

    while (timeAccumulator >= timePerTick) {
        applyEffect(player);
        timeAccumulator -= timePerTick;
    }
}

void AutoClicker::displayStatus() const {
    std::cout << "[AutoClicker] " << getName() << " (Lvl " << getLevel() << ") | Cost: " 
              << getCurrentCost() << " | Effect: " << (getBonusValue() * getLevel()) << " clicks/sec\n";
}

void AutoClicker::applyEffect(Player& player) {
    player.addCurrency(player.getClickPower());
    player.incrementClicks();
}

void AutoClicker::print(std::ostream& os) const {
    os << "AUTOCLICKER ";
    Upgrade::print(os);
}

void AutoClicker::read(std::istream& is) {
    Upgrade::read(is);
}
