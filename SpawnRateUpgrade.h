#pragma once
#include "Upgrade.h"

class SpawnRateUpgrade : public Upgrade {
protected:
    virtual void print(std::ostream& os) const override;
    virtual void read(std::istream& is) override;

public:
    SpawnRateUpgrade();
    SpawnRateUpgrade(int id, const std::string& name, double baseCost, double costMultiplier, int level, double bonusValue);
    SpawnRateUpgrade(const SpawnRateUpgrade& obj);
    SpawnRateUpgrade& operator=(const SpawnRateUpgrade& obj);
    virtual ~SpawnRateUpgrade();

    virtual void update(Player& player) override;
    virtual void displayStatus() const override;
    virtual void applyEffect(Player& player) override;
};
