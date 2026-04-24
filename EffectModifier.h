#pragma once
#include "BaseComponent.h"

class EffectModifier : virtual public BaseComponent {
protected:
    double bonusValue;

    virtual void print(std::ostream& os) const override;
    virtual void read(std::istream& is) override;

public:
    EffectModifier();
    EffectModifier(int id, const std::string& name, double bonusValue);
    EffectModifier(const EffectModifier& obj);
    EffectModifier& operator=(const EffectModifier& obj);
    virtual ~EffectModifier();

    virtual void applyEffect(Player& player) = 0;
    double getBonusValue() const;
    void setBonusValue(double val);
};
