#pragma once
#include <exception>
#include <string>
#include <iostream>

class GameException : public std::exception {
private:
    std::string message;
public:
    GameException() : message("Unknown Game Exception") {}
    GameException(const std::string& message) : message(message) {}
    GameException(const GameException& obj) : message(obj.message) {}
    GameException& operator=(const GameException& obj) {
        if (this != &obj) message = obj.message;
        return *this;
    }
    virtual ~GameException() = default;

    virtual const char* what() const noexcept override {
        return message.c_str();
    }

    friend std::ostream& operator<<(std::ostream& os, const GameException& e) {
        os << e.message;
        return os;
    }
    friend std::istream& operator>>(std::istream& is, GameException& e) {
        std::getline(is, e.message);
        return is;
    }
};

class InsufficientFundsException : public GameException {
public:
    InsufficientFundsException() : GameException("Insufficient funds!") {}
    InsufficientFundsException(const std::string& message) : GameException(message) {}
    InsufficientFundsException(const InsufficientFundsException& obj) : GameException(obj) {}
    InsufficientFundsException& operator=(const InsufficientFundsException& obj) {
        GameException::operator=(obj);
        return *this;
    }
    virtual ~InsufficientFundsException() = default;
};

class InvalidInputException : public GameException {
public:
    InvalidInputException() : GameException("Invalid input!") {}
    InvalidInputException(const std::string& message) : GameException(message) {}
    InvalidInputException(const InvalidInputException& obj) : GameException(obj) {}
    InvalidInputException& operator=(const InvalidInputException& obj) {
        GameException::operator=(obj);
        return *this;
    }
    virtual ~InvalidInputException() = default;
};
