#pragma once
#include "Upgrade.h"

class AutoClicker : public Upgrade {
private:
    double timeAccumulator;

protected:
    virtual void print(std::ostream& os) const override;
    virtual void read(std::istream& is) override;

public:
    AutoClicker();
    AutoClicker(int id, const std::string& name, double baseCost, double costMultiplier, int level, double bonusValue);
    AutoClicker(const AutoClicker& obj);
    AutoClicker& operator=(const AutoClicker& obj);
    virtual ~AutoClicker();

    virtual void update(Player& player) override;
    virtual void displayStatus() const override;
    virtual void applyEffect(Player& player) override;
    
    void tick(double dt, Player& player);
};
