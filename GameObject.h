#pragma once
#include <iostream>

class Player;

class GameObject {
protected:
    virtual void print(std::ostream& os) const = 0;
    virtual void read(std::istream& is) = 0;
public:
    GameObject() = default;
    GameObject(const GameObject&) = default;
    GameObject& operator=(const GameObject&) = default;
    virtual ~GameObject() = default;

    virtual void update(Player& player) = 0;
    virtual void displayStatus() const = 0;

    friend std::ostream& operator<<(std::ostream& os, const GameObject& obj) {
        obj.print(os);
        return os;
    }
    friend std::istream& operator>>(std::istream& is, GameObject& obj) {
        obj.read(is);
        return is;
    }
};
