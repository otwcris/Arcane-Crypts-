#pragma once

#include "Vec2.hpp"
#include <string>
#include <vector>

enum class TileType { Floor, Wall, Pillar, LogCover, Water, Bridge, Brazier, Portal };
enum class BiomeType { Forest, Graveyard, Crypt, Inferno };

class Dungeon {
public:
    Dungeon(int width, int height);

    void generate(int floorLevel, unsigned int seed);
    bool isSolidForWalk(int gx, int gy) const;
    bool isSolidForWalkPos(const Vec2& pos) const;
    bool isSolidForBullet(int gx, int gy) const;
    bool isSolidForBulletPos(const Vec2& pos) const;
    bool isWaterPos(const Vec2& pos) const;
    TileType tileAt(int gx, int gy) const;
    BiomeType biome() const { return biome_; }
    std::string biomeName() const;

    void openPortal();
    bool isPortalOpen() const { return portalOpen_; }
    Vec2 portalPos() const { return portalPos_; }
    Vec2 playerSpawn() const { return spawnPos_; }
    std::vector<Vec2> enemySpawns(int count, unsigned int seed) const;

    int width() const { return width_; }
    int height() const { return height_; }

private:
    int width_;
    int height_;
    BiomeType biome_ = BiomeType::Forest;
    std::vector<TileType> grid_;
    bool portalOpen_ = false;
    Vec2 portalPos_{0.0f, 0.0f};
    Vec2 spawnPos_{4.0f, 4.0f};
};
