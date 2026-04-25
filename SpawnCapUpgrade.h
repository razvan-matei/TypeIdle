#pragma once
#include "Upgrade.h"

class SpawnCapUpgrade : public Upgrade {
protected:
    virtual void print(std::ostream& os) const override;
    virtual void read(std::istream& is) override;

public:
    SpawnCapUpgrade();
    SpawnCapUpgrade(int id, const std::string& name, double baseCost, double costMultiplier, int level, double bonusValue);
    SpawnCapUpgrade(const SpawnCapUpgrade& obj);
    SpawnCapUpgrade& operator=(const SpawnCapUpgrade& obj);
    virtual ~SpawnCapUpgrade();

    virtual void update(Player& player) override;
    virtual void displayStatus() const override;
    virtual void applyEffect(Player& player) override;
};
