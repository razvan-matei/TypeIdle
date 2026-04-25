#pragma once
#include "Player.h"
#include "LetterGenerator.h"
#include "GameObject.h"
#include "Upgrade.h"
#include <vector>
#include <memory>
#include <string>

class Engine {
private:
    Player player;
    LetterGenerator generator;
    std::vector<std::unique_ptr<Upgrade>> upgrades;
    bool isRunning;

public:
    Engine();
    Engine(const Engine&) = delete;
    Engine& operator=(const Engine&) = delete;
    ~Engine();

    void init(const std::string& configFile);
    void run();
    
private:
    void processInput();
    void update(double dt);
    void render();
    
    void renderMenu();
    void handleMenuInput(char ch);
    void saveProgress(const std::string& saveFile);
    void loadProgress(const std::string& saveFile);
};
