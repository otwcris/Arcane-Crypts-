#include "SaveManager.hpp"
#include <cstdio>
#include <fstream>
#include <sstream>

bool SaveManager::exists(const std::string& path) {
    std::ifstream in(path);
    return in.good();
}

bool SaveManager::save(const SaveData& data, const std::string& path) {
    std::ofstream out(path);
    if (!out.is_open()) return false;

    out << "heroClass=" << data.heroClass << "\n"
        << "floorLevel=" << data.floorLevel << "\n"
        << "hp=" << data.hp << "\n"
        << "maxHp=" << data.maxHp << "\n"
        << "mana=" << data.mana << "\n"
        << "maxMana=" << data.maxMana << "\n"
        << "damageBonus=" << data.damageBonus << "\n"
        << "multiShot=" << data.multiShot << "\n"
        << "fireRateLevel=" << data.fireRateLevel << "\n"
        << "frostBolts=" << (data.frostBolts ? 1 : 0) << "\n"
        << "lifeStealKills=" << data.lifeStealKills << "\n"
        << "souls=" << data.souls << "\n"
        << "score=" << data.score << "\n"
        << "kills=" << data.kills << "\n";
    return out.good();
}

bool SaveManager::load(SaveData& out, const std::string& path) {
    std::ifstream in(path);
    if (!in.is_open()) return false;

    std::string line;
    while (std::getline(in, line)) {
        auto eq = line.find('=');
        if (eq == std::string::npos) continue;
        std::string key = line.substr(0, eq);
        int val = 0;
        try {
            val = std::stoi(line.substr(eq + 1));
        } catch (...) {
            continue;
        }
        if (key == "heroClass") out.heroClass = val;
        else if (key == "floorLevel") out.floorLevel = val;
        else if (key == "hp") out.hp = val;
        else if (key == "maxHp") out.maxHp = val;
        else if (key == "mana") out.mana = val;
        else if (key == "maxMana") out.maxMana = val;
        else if (key == "damageBonus") out.damageBonus = val;
        else if (key == "multiShot") out.multiShot = val;
        else if (key == "fireRateLevel") out.fireRateLevel = val;
        else if (key == "frostBolts") out.frostBolts = (val != 0);
        else if (key == "lifeStealKills") out.lifeStealKills = val;
        else if (key == "souls") out.souls = val;
        else if (key == "score") out.score = val;
        else if (key == "kills") out.kills = val;
    }
    out.highScore = loadHighScore();
    return true;
}

void SaveManager::clearRun(const std::string& path) {
    std::remove(path.c_str());
}

int SaveManager::loadHighScore(const std::string& path) {
    std::ifstream in(path);
    int best = 0;
    if (in >> best) return best;
    return 0;
}

void SaveManager::saveHighScore(int score, const std::string& path) {
    int prev = loadHighScore(path);
    if (score > prev) {
        std::ofstream out(path);
        if (out.is_open()) out << score << "\n";
    }
}
