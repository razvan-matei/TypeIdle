#include "Purchasable.h"
#include <cmath>

Purchasable::Purchasable() : BaseComponent(), baseCost(10.0), costMultiplier(1.15), level(0) {}

Purchasable::Purchasable(int id, const std::string& name, double baseCost, double costMultiplier, int level)
    : BaseComponent(id, name), baseCost(baseCost), costMultiplier(costMultiplier), level(level) {}

Purchasable::Purchasable(const Purchasable& obj)
    : BaseComponent(obj), baseCost(obj.baseCost), costMultiplier(obj.costMultiplier), level(obj.level) {}

Purchasable& Purchasable::operator=(const Purchasable& obj) {
    if (this != &obj) {
        baseCost = obj.baseCost;
        costMultiplier = obj.costMultiplier;
        level = obj.level;
    }
    return *this;
}

Purchasable::~Purchasable() {}

double Purchasable::getCurrentCost() const {
    return baseCost * std::pow(costMultiplier, level);
}

void Purchasable::purchase(Player& player) {
    double cost = getCurrentCost();
    player.spendCurrency(cost);
    level++;
}

int Purchasable::getLevel() const { return level; }

void Purchasable::print(std::ostream& os) const {
    BaseComponent::print(os);
    os << " " << baseCost << " " << costMultiplier << " " << level;
}

void Purchasable::read(std::istream& is) {
    BaseComponent::read(is);
    is >> baseCost >> costMultiplier >> level;
}
