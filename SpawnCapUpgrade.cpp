#include "SpawnCapUpgrade.h"

SpawnCapUpgrade::SpawnCapUpgrade() : BaseComponent(), Upgrade() {}

SpawnCapUpgrade::SpawnCapUpgrade(int id, const std::string& name, double baseCost, double costMultiplier, int level, double bonusValue)
    : BaseComponent(id, name), Upgrade(baseCost, costMultiplier, level, bonusValue) {}

SpawnCapUpgrade::SpawnCapUpgrade(const SpawnCapUpgrade& obj)
    : BaseComponent(obj), Upgrade(obj) {}

SpawnCapUpgrade& SpawnCapUpgrade::operator=(const SpawnCapUpgrade& obj) {
    if (this != &obj) {
        Upgrade::operator=(obj);
    }
    return *this;
}

SpawnCapUpgrade::~SpawnCapUpgrade() {}

void SpawnCapUpgrade::update(Player& player) {}

void SpawnCapUpgrade::displayStatus() const {
    std::cout << "[SpawnCap] " << getName() << " (Lvl " << getLevel() << ") | Cost: " 
              << getCurrentCost() << " | Effect: +" << getBonusValue() << " max letters\n";
}

void SpawnCapUpgrade::applyEffect(Player& player) {
    player.addSpawnCap(static_cast<int>(getBonusValue()));
}

void SpawnCapUpgrade::print(std::ostream& os) const {
    os << "SPAWNCAP ";
    Upgrade::print(os);
}

void SpawnCapUpgrade::read(std::istream& is) {
    Upgrade::read(is);
}
