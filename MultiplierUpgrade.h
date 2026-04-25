#pragma once
#include "Upgrade.h"

class MultiplierUpgrade : public Upgrade {
protected:
    virtual void print(std::ostream& os) const override;
    virtual void read(std::istream& is) override;

public:
    MultiplierUpgrade();
    MultiplierUpgrade(int id, const std::string& name, double baseCost, double costMultiplier, int level, double bonusValue);
    MultiplierUpgrade(const MultiplierUpgrade& obj);
    MultiplierUpgrade& operator=(const MultiplierUpgrade& obj);
    virtual ~MultiplierUpgrade();

    virtual void update(Player& player) override;
    virtual void displayStatus() const override;
    virtual void applyEffect(Player& player) override;
};
