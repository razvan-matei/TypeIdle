#include "LetterGenerator.h"
#include <cstdlib>
#include <iostream>
#include <algorithm>

LetterGenerator::LetterGenerator() 
    : charset("abcdefghijklmnopqrstuvwxyz"), timeSinceLastSpawn(0.0), baseSpawnRate(2.0), screenWidth(40), screenHeight(10) {}

LetterGenerator::LetterGenerator(const std::string& charset, double baseSpawnRate, int screenWidth, int screenHeight)
    : charset(charset), timeSinceLastSpawn(0.0), baseSpawnRate(baseSpawnRate), screenWidth(screenWidth), screenHeight(screenHeight) {}

LetterGenerator::LetterGenerator(const LetterGenerator& obj)
    : charset(obj.charset), activeLetters(obj.activeLetters), timeSinceLastSpawn(obj.timeSinceLastSpawn),
      baseSpawnRate(obj.baseSpawnRate), screenWidth(obj.screenWidth), screenHeight(obj.screenHeight) {}

LetterGenerator& LetterGenerator::operator=(const LetterGenerator& obj) {
    if (this != &obj) {
        charset = obj.charset;
        activeLetters = obj.activeLetters;
        timeSinceLastSpawn = obj.timeSinceLastSpawn;
        baseSpawnRate = obj.baseSpawnRate;
        screenWidth = obj.screenWidth;
        screenHeight = obj.screenHeight;
    }
    return *this;
}

LetterGenerator::~LetterGenerator() {}

void LetterGenerator::update(double dt, const Player& player) {
    timeSinceLastSpawn += dt;
    
    double currentSpawnRate = baseSpawnRate - player.getSpawnRateModifier();
    if (currentSpawnRate < 0.1) currentSpawnRate = 0.1;

    if (timeSinceLastSpawn >= currentSpawnRate) {
        if (activeLetters.size() < player.getSpawnCap()) {
            char newChar = charset[rand() % charset.length()];
            int x = rand() % screenWidth;
            int y = rand() % screenHeight;
            activeLetters.push_back({newChar, x, y});
        }
        timeSinceLastSpawn = 0.0;
    }
}

void LetterGenerator::render() const {
    std::vector<std::string> grid(screenHeight, std::string(screenWidth, ' '));
    for (const auto& al : activeLetters) {
        if (al.y >= 0 && al.y < screenHeight && al.x >= 0 && al.x < screenWidth) {
            grid[al.y][al.x] = al.ch;
        }
    }

    std::cout << "------------------------------------------\n";
    for (const auto& row : grid) {
        std::cout << "|" << row << "|\n";
    }
    std::cout << "------------------------------------------\n";
}

void LetterGenerator::processInput(char input, Player& player) {
    int countRemoved = 0;
    
    auto it = activeLetters.begin();
    while (it != activeLetters.end()) {
        if (it->ch == input) {
            countRemoved++;
            it = activeLetters.erase(it);
        } else {
            ++it;
        }
    }

    if (countRemoved > 0) {
        double reward = countRemoved * player.getClickPower();
        player.addCurrency(reward);
        for(int i = 0; i < countRemoved; ++i) {
            player.incrementClicks();
        }
    }
}

const std::vector<ActiveLetter>& LetterGenerator::getActiveLetters() const {
    return activeLetters;
}

void LetterGenerator::clearAll() {
    activeLetters.clear();
}
