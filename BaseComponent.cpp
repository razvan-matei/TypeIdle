#include "BaseComponent.h"

BaseComponent::BaseComponent() : id(0), name("Unknown") {}

BaseComponent::BaseComponent(int id, const std::string& name) : id(id), name(name) {}

BaseComponent::BaseComponent(const BaseComponent& obj) : id(obj.id), name(obj.name) {}

BaseComponent& BaseComponent::operator=(const BaseComponent& obj) {
    if (this != &obj) {
        id = obj.id;
        name = obj.name;
    }
    return *this;
}

BaseComponent::~BaseComponent() {}

int BaseComponent::getId() const { return id; }
std::string BaseComponent::getName() const { return name; }

void BaseComponent::print(std::ostream& os) const {
    os << id << " " << name;
}

void BaseComponent::read(std::istream& is) {
    is >> id >> name;
}
