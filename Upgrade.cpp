#include "Upgrade.h"

Upgrade::Upgrade() : BaseComponent(), Purchasable(), EffectModifier() {}

Upgrade::Upgrade(int id, const std::string& name, double baseCost, double costMultiplier, int level, double bonusValue)
    : BaseComponent(id, name), Purchasable(id, name, baseCost, costMultiplier, level), EffectModifier(id, name, bonusValue) {}

Upgrade::Upgrade(const Upgrade& obj)
    : BaseComponent(obj), Purchasable(obj), EffectModifier(obj) {}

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
    os << " " << baseCost << " " << costMultiplier << " " << level; 
    os << " " << bonusValue; 
}

void Upgrade::read(std::istream& is) {
    BaseComponent::read(is);
    is >> baseCost >> costMultiplier >> level >> bonusValue;
}
