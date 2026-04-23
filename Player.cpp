#include "Player.h"
#include "Exceptions.h"

Player::Player() : currency(0.0), clickPower(1.0), autoClickPower(0.0), spawnRateModifier(0.0), spawnCap(1), totalClicks(0) {}

Player::Player(double currency, double clickPower, double autoClickPower, double spawnRateModifier, int spawnCap, int totalClicks)
    : currency(currency), clickPower(clickPower), autoClickPower(autoClickPower), spawnRateModifier(spawnRateModifier), spawnCap(spawnCap), totalClicks(totalClicks) {}

Player::Player(const Player& obj)
    : currency(obj.currency), clickPower(obj.clickPower), autoClickPower(obj.autoClickPower), 
      spawnRateModifier(obj.spawnRateModifier), spawnCap(obj.spawnCap), totalClicks(obj.totalClicks) {}

Player& Player::operator=(const Player& obj) {
    if (this != &obj) {
        currency = obj.currency;
        clickPower = obj.clickPower;
        autoClickPower = obj.autoClickPower;
        spawnRateModifier = obj.spawnRateModifier;
        spawnCap = obj.spawnCap;
        totalClicks = obj.totalClicks;
    }
    return *this;
}

Player::~Player() {}

double Player::getCurrency() const { return currency; }

void Player::addCurrency(double amount) {
    currency += amount;
}

void Player::spendCurrency(double amount) {
    if (currency < amount) {
        throw InsufficientFundsException();
    }
    currency -= amount;
}

double Player::getClickPower() const { return clickPower; }
void Player::addClickPower(double amount) { clickPower += amount; }

double Player::getAutoClickPower() const { return autoClickPower; }
void Player::addAutoClickPower(double amount) { autoClickPower += amount; }

double Player::getSpawnRateModifier() const { return spawnRateModifier; }
void Player::addSpawnRateModifier(double amount) { spawnRateModifier += amount; }

int Player::getSpawnCap() const { return spawnCap; }
void Player::addSpawnCap(int amount) { spawnCap += amount; }

void Player::incrementClicks() { totalClicks++; }
int Player::getTotalClicks() const { return totalClicks; }

std::ostream& operator<<(std::ostream& os, const Player& p) {
    os << p.currency << " " << p.clickPower << " " << p.autoClickPower << " " 
       << p.spawnRateModifier << " " << p.spawnCap << " " << p.totalClicks;
    return os;
}

std::istream& operator>>(std::istream& is, Player& p) {
    is >> p.currency >> p.clickPower >> p.autoClickPower >> p.spawnRateModifier >> p.spawnCap >> p.totalClicks;
    return is;
}
