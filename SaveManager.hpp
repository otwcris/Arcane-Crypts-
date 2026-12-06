#pragma once

#include "Entity.hpp"
#include <string>

struct SaveData {
    int heroClass = 1; // 0 = Knight, 1 = Mage, 2 = BountyHunter
    int floorLevel = 1;
    int hp = 100;
    int maxHp = 100;
    int mana = 100;
    int maxMana = 100;
    int damageBonus = 0;
    int multiShot = 1;
    int fireRateLevel = 0;
    bool frostBolts = false;
    int lifeStealKills = 0;
    int souls = 0;
    int score = 0;
    int kills = 0;
    int highScore = 0;
};

class SaveManager {
public:
    static bool exists(const std::string& path = "save_game.txt");
    static bool save(const SaveData& data, const std::string& path = "save_game.txt");
    static bool load(SaveData& out, const std::string& path = "save_game.txt");
    static void clearRun(const std::string& path = "save_game.txt");
    static int loadHighScore(const std::string& path = "highscore.txt");
    static void saveHighScore(int score, const std::string& path = "highscore.txt");
};
