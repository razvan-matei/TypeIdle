#pragma once
#include "BaseComponent.h"

class Purchasable : virtual public BaseComponent {
protected:
    double baseCost;
    double costMultiplier;
    int level;

    virtual void print(std::ostream& os) const override;
    virtual void read(std::istream& is) override;

public:
    Purchasable();
    Purchasable(int id, const std::string& name, double baseCost, double costMultiplier, int level);
    Purchasable(const Purchasable& obj);
    Purchasable& operator=(const Purchasable& obj);
    virtual ~Purchasable();

    double getCurrentCost() const;
    void purchase(Player& player);
    int getLevel() const;
};
