#pragma once
#include "Purchasable.h"
#include "EffectModifier.h"

class Upgrade : public Purchasable, public EffectModifier {
protected:
    virtual void print(std::ostream& os) const override;
    virtual void read(std::istream& is) override;

public:
    Upgrade();
    Upgrade(int id, const std::string& name, double baseCost, double costMultiplier, int level, double bonusValue);
    Upgrade(const Upgrade& obj);
    Upgrade& operator=(const Upgrade& obj);
    virtual ~Upgrade();
};
