#pragma once
#include <vector>
#include <string>
#include "Player.h"

struct ActiveLetter {
    char ch;
    int x;
    int y;
};

class LetterGenerator {
private:
    std::string charset;
    std::vector<ActiveLetter> activeLetters;
    double timeSinceLastSpawn;
    double baseSpawnRate;

    int screenWidth;
    int screenHeight;

public:
    LetterGenerator();
    LetterGenerator(const std::string& charset, double baseSpawnRate, int screenWidth, int screenHeight);
    LetterGenerator(const LetterGenerator& obj);
    LetterGenerator& operator=(const LetterGenerator& obj);
    ~LetterGenerator();

    void update(double dt, const Player& player);
    void render() const;
    void processInput(char input, Player& player);

    const std::vector<ActiveLetter>& getActiveLetters() const;
    void clearAll();
};
