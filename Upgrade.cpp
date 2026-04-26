#include "Upgrade.h"

Upgrade::Upgrade() : Purchasable(), EffectModifier() {}

Upgrade::Upgrade(double baseCost, double costMultiplier, int level, double bonusValue)
    : Purchasable(baseCost, costMultiplier, level), EffectModifier(bonusValue) {}

Upgrade::Upgrade(const Upgrade& obj)
    : Purchasable(obj), EffectModifier(obj) {}

Upgrade& Upgrade::operator=(const Upgrade& obj) {
    if (this != &obj) {
        BaseComponent::operator=(obj);
        Purchasable::operator=(obj);
        EffectModifier::operator=(obj);
    }
    return *this;
}

Upgrade::~Upgrade() {}

void Upgrade::print(std::ostream& os) const {
    BaseComponent::print(os); 
    os << " " << getBaseCost() << " " << getCostMultiplier() << " " << getLevel(); 
    os << " " << getBonusValue(); 
}

void Upgrade::read(std::istream& is) {
    BaseComponent::read(is);
    double bCost, cMulti, bValue;
    int lvl;
    is >> bCost >> cMulti >> lvl;
    is >> bValue;
    setBaseCost(bCost);
    setCostMultiplier(cMulti);
    setLevel(lvl);
    setBonusValue(bValue);
}
