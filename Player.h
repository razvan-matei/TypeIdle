#pragma once
#include <iostream>

class Player {
private:
    double currency;
    double clickPower;
    double autoClickPower;
    double spawnRateModifier;
    int spawnCap;
    int totalClicks;

public:
    Player();
    Player(double currency, double clickPower, double autoClickPower, double spawnRateModifier, int spawnCap, int totalClicks);
    Player(const Player& obj);
    Player& operator=(const Player& obj);
    ~Player();

    double getCurrency() const;
    void addCurrency(double amount);
    void spendCurrency(double amount);

    double getClickPower() const;
    void addClickPower(double amount);

    double getAutoClickPower() const;
    void addAutoClickPower(double amount);

    double getSpawnRateModifier() const;
    void addSpawnRateModifier(double amount);

    int getSpawnCap() const;
    void addSpawnCap(int amount);

    void incrementClicks();
    int getTotalClicks() const;

    friend std::ostream& operator<<(std::ostream& os, const Player& p);
    friend std::istream& operator>>(std::istream& is, Player& p);
};
