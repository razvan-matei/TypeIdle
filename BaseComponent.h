#pragma once
#include "GameObject.h"
#include <string>

class BaseComponent : public GameObject {
private:
    int id;
    std::string name;

protected:
    virtual void print(std::ostream& os) const override;
    virtual void read(std::istream& is) override;

public:
    BaseComponent();
    BaseComponent(int id, const std::string& name);
    BaseComponent(const BaseComponent& obj);
    BaseComponent& operator=(const BaseComponent& obj);
    virtual ~BaseComponent();

    int getId() const;
    std::string getName() const;
};
