#include "Engine.h"
#include "AutoClicker.h"
#include "MultiplierUpgrade.h"
#include "SpawnRateUpgrade.h"
#include "SpawnCapUpgrade.h"
#include "Exceptions.h"
#include <iostream>
#include <fstream>
#include <conio.h>
#include <chrono>

#ifdef _WIN32
#include <windows.h>
#endif

Engine::Engine() : isRunning(true), generator("abcdefghijklmnopqrstuvwxyz", 2.0, 40, 10) {}

Engine::~Engine() {}

void Engine::init(const std::string& configFile) {
    std::ifstream file(configFile);
    if (!file.is_open()) {
        std::cerr << "config.txt not found, using default values.\n";
        upgrades.push_back(std::make_unique<AutoClicker>(1, "Basic_Auto_Typer", 50.0, 1.2, 0, 1.0));
        upgrades.push_back(std::make_unique<MultiplierUpgrade>(2, "Heavy_Fingers", 100.0, 1.5, 0, 1.0));
        upgrades.push_back(std::make_unique<SpawnRateUpgrade>(3, "Faster_Spawn", 150.0, 1.4, 0, 0.2));
        upgrades.push_back(std::make_unique<SpawnCapUpgrade>(4, "More_Letters", 200.0, 2.0, 0, 1.0));
        return;
    }

    std::string type;
    while (file >> type) {
        if (type == "AUTOCLICKER") {
            auto u = std::make_unique<AutoClicker>();
            file >> *u;
            upgrades.push_back(std::move(u));
        } else if (type == "MULTIPLIER") {
            auto u = std::make_unique<MultiplierUpgrade>();
            file >> *u;
            upgrades.push_back(std::move(u));
        } else if (type == "SPAWNRATE") {
            auto u = std::make_unique<SpawnRateUpgrade>();
            file >> *u;
            upgrades.push_back(std::move(u));
        } else if (type == "SPAWNCAP") {
            auto u = std::make_unique<SpawnCapUpgrade>();
            file >> *u;
            upgrades.push_back(std::move(u));
        }
    }
    file.close();
    
    for (auto& u : upgrades) {
        for(int i=0; i<u->getLevel(); ++i) {
             u->applyEffect(player);
        }
    }
}

void Engine::run() {
    auto lastTime = std::chrono::high_resolution_clock::now();

    while (isRunning) {
        auto currentTime = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> dt = currentTime - lastTime;
        lastTime = currentTime;

        processInput();
        update(dt.count());
        render();

        #ifdef _WIN32
        Sleep(50);
        #endif
    }
}

void Engine::processInput() {
    if (_kbhit()) {
        char ch = _getch();
        if (ch == '1') {
            renderMenu();
        } else if (ch == '9') {
            saveProgress("data/savegame.txt");
        } else if (ch == '0') {
            loadProgress("data/savegame.txt");
        } else if (ch == '2') {
            isRunning = false;
        } else {
            generator.processInput(ch, player);
        }
    }
}

void Engine::update(double dt) {
    generator.update(dt, player);
    for (auto& u : upgrades) {
        if (auto ac = dynamic_cast<AutoClicker*>(u.get())) {
            ac->tick(dt, player);
        } else {
            u->update(player);
        }
    }
}

void Engine::render() {
    #ifdef _WIN32
    system("cls");
    #else
    system("clear");
    #endif

    std::cout << "=== TYPE IDLE ===\n";
    std::cout << "Currency: " << player.getCurrency() << " | Clicks: " << player.getTotalClicks() << "\n";
    std::cout << "Power: " << player.getClickPower() << " | Max Letters: " << player.getSpawnCap() << "\n";
    std::cout << "[1] Shop | [9] Save | [0] Load | [2] Exit\n\n";

    generator.render();
}

void Engine::renderMenu() {
    bool inMenu = true;
    while (inMenu) {
        #ifdef _WIN32
        system("cls");
        #else
        system("clear");
        #endif
        std::cout << "=== SHOP ===\n";
        std::cout << "Currency: " << player.getCurrency() << "\n\n";

        for (size_t i = 0; i < upgrades.size(); ++i) {
            std::cout << "[" << i + 1 << "] ";
            upgrades[i]->displayStatus();
        }
        std::cout << "[0] Back to game\n";

        char ch = _getch();
        if (ch == '0') {
            inMenu = false;
        } else {
            handleMenuInput(ch);
        }
    }
}

void Engine::handleMenuInput(char ch) {
    int index = ch - '1';
    if (index >= 0 && index < static_cast<int>(upgrades.size())) {
        try {
            upgrades[index]->purchase(player);
            upgrades[index]->applyEffect(player);
            std::cout << "Successfully purchased!\n";
        } catch (const GameException& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
        #ifdef _WIN32
        Sleep(1000);
        #endif
    }
}

void Engine::saveProgress(const std::string& saveFile) {
    std::ofstream file(saveFile);
    if (file.is_open()) {
        file << player << "\n";
        for (const auto& u : upgrades) {
            file << *u << "\n";
        }
        file.close();
    }
}

void Engine::loadProgress(const std::string& saveFile) {
    std::ifstream file(saveFile);
    if (file.is_open()) {
        file >> player;
        
        upgrades.clear();
        std::string type;
        while (file >> type) {
            if (type == "AUTOCLICKER") {
                auto u = std::make_unique<AutoClicker>();
                file >> *u;
                upgrades.push_back(std::move(u));
            } else if (type == "MULTIPLIER") {
                auto u = std::make_unique<MultiplierUpgrade>();
                file >> *u;
                upgrades.push_back(std::move(u));
            } else if (type == "SPAWNRATE") {
                auto u = std::make_unique<SpawnRateUpgrade>();
                file >> *u;
                upgrades.push_back(std::move(u));
            } else if (type == "SPAWNCAP") {
                auto u = std::make_unique<SpawnCapUpgrade>();
                file >> *u;
                upgrades.push_back(std::move(u));
            }
        }
        
        file.close();
    }
}
