#include "EffectModifier.h"

EffectModifier::EffectModifier() : bonusValue(0.0) {}

EffectModifier::EffectModifier(double bonusValue)
    : bonusValue(bonusValue) {}

EffectModifier::EffectModifier(const EffectModifier& obj)
    : bonusValue(obj.bonusValue) {}

EffectModifier& EffectModifier::operator=(const EffectModifier& obj) {
    if (this != &obj) {
        bonusValue = obj.bonusValue;
    }
    return *this;
}

EffectModifier::~EffectModifier() {}

double EffectModifier::getBonusValue() const { return bonusValue; }
void EffectModifier::setBonusValue(double val) { bonusValue = val; }

void EffectModifier::print(std::ostream& os) const {
    os << bonusValue;
}

void EffectModifier::read(std::istream& is) {
    is >> bonusValue;
}
