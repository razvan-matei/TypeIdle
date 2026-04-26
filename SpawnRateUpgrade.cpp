#include "SpawnRateUpgrade.h"

SpawnRateUpgrade::SpawnRateUpgrade() : BaseComponent(), Upgrade() {}

SpawnRateUpgrade::SpawnRateUpgrade(int id, const std::string& name, double baseCost, double costMultiplier, int level, double bonusValue)
    : BaseComponent(id, name), Upgrade(baseCost, costMultiplier, level, bonusValue) {}

SpawnRateUpgrade::SpawnRateUpgrade(const SpawnRateUpgrade& obj)
    : BaseComponent(obj), Upgrade(obj) {}

SpawnRateUpgrade& SpawnRateUpgrade::operator=(const SpawnRateUpgrade& obj) {
    if (this != &obj) {
        Upgrade::operator=(obj);
    }
    return *this;
}

SpawnRateUpgrade::~SpawnRateUpgrade() {}

void SpawnRateUpgrade::update(Player& player) {}

void SpawnRateUpgrade::displayStatus() const {
    std::cout << "[SpawnRate] " << getName() << " (Lvl " << getLevel() << ") | Cost: " 
              << getCurrentCost() << " | Effect: -" << getBonusValue() << "s spawn time\n";
}

void SpawnRateUpgrade::applyEffect(Player& player) {
    player.addSpawnRateModifier(getBonusValue());
}

void SpawnRateUpgrade::print(std::ostream& os) const {
    os << "SPAWNRATE ";
    Upgrade::print(os);
}

void SpawnRateUpgrade::read(std::istream& is) {
    Upgrade::read(is);
}
