#include "MultiplierUpgrade.h"

MultiplierUpgrade::MultiplierUpgrade() : BaseComponent(), Upgrade() {}

MultiplierUpgrade::MultiplierUpgrade(int id, const std::string& name, double baseCost, double costMultiplier, int level, double bonusValue)
    : BaseComponent(id, name), Upgrade(baseCost, costMultiplier, level, bonusValue) {}

MultiplierUpgrade::MultiplierUpgrade(const MultiplierUpgrade& obj)
    : BaseComponent(obj), Upgrade(obj) {}

MultiplierUpgrade& MultiplierUpgrade::operator=(const MultiplierUpgrade& obj) {
    if (this != &obj) {
        Upgrade::operator=(obj);
    }
    return *this;
}

MultiplierUpgrade::~MultiplierUpgrade() {}

void MultiplierUpgrade::update(Player& player) {
}

void MultiplierUpgrade::displayStatus() const {
    std::cout << "[Multiplier] " << getName() << " (Lvl " << getLevel() << ") | Cost: " 
              << getCurrentCost() << " | Effect: +" << getBonusValue() << " power/click\n";
}

void MultiplierUpgrade::applyEffect(Player& player) {
    player.addClickPower(getBonusValue());
}

void MultiplierUpgrade::print(std::ostream& os) const {
    os << "MULTIPLIER ";
    Upgrade::print(os);
}

void MultiplierUpgrade::read(std::istream& is) {
    Upgrade::read(is);
}
