#include "Dungeon.hpp"
#include <algorithm>
#include <cmath>
#include <random>

Dungeon::Dungeon(int width, int height)
    : width_(width), height_(height), grid_(static_cast<size_t>(width * height), TileType::Floor) {}

std::string Dungeon::biomeName() const {
    switch (biome_) {
        case BiomeType::Forest: return "Whispering Woods";
        case BiomeType::Graveyard: return "Moonlit Graveyard";
        case BiomeType::Crypt: return "Obsidian Crypt";
        case BiomeType::Inferno: return "Ashen Sanctum";
    }
    return "Crypt";
}

void Dungeon::generate(int floorLevel, unsigned int seed) {
    std::fill(grid_.begin(), grid_.end(), TileType::Floor);
    portalOpen_ = false;

    int mod = (floorLevel - 1) % 4;
    if (mod == 0) biome_ = BiomeType::Forest;
    else if (mod == 1) biome_ = BiomeType::Graveyard;
    else if (mod == 2) biome_ = BiomeType::Crypt;
    else biome_ = BiomeType::Inferno;

    for (int x = 0; x < width_; ++x) {
        grid_[static_cast<size_t>(x)] = TileType::Wall;
        grid_[static_cast<size_t>((height_ - 1) * width_ + x)] = TileType::Wall;
    }
    for (int y = 0; y < height_; ++y) {
        grid_[static_cast<size_t>(y * width_)] = TileType::Wall;
        grid_[static_cast<size_t>(y * width_ + (width_ - 1))] = TileType::Wall;
    }

    spawnPos_ = {5.5f, static_cast<float>(height_) * 0.5f};
    portalPos_ = {static_cast<float>(width_ - 6), static_cast<float>(height_) * 0.5f};

    std::mt19937 rng(seed + static_cast<unsigned int>(floorLevel * 7919));

    // Carve winding river across Forest (and magma stream on Inferno)
    if (biome_ == BiomeType::Forest || biome_ == BiomeType::Inferno) {
        int riverBaseX = width_ / 2 - 2;
        for (int y = 1; y < height_ - 1; ++y) {
            int offset = static_cast<int>(std::round(std::sin(static_cast<float>(y) * 0.45f) * 1.5f));
            int rx = riverBaseX + offset;
            grid_[static_cast<size_t>(y * width_ + rx)] = TileType::Water;
            grid_[static_cast<size_t>(y * width_ + rx + 1)] = TileType::Water;
        }
        int bridgeRows[2] = {5, height_ - 6};
        for (int by : bridgeRows) {
            for (int x = riverBaseX - 2; x <= riverBaseX + 3; ++x) {
                if (grid_[static_cast<size_t>(by * width_ + x)] == TileType::Water) {
                    grid_[static_cast<size_t>(by * width_ + x)] = TileType::Bridge;
                    if (by + 1 < height_ - 1 &&
                        grid_[static_cast<size_t>((by + 1) * width_ + x)] == TileType::Water) {
                        grid_[static_cast<size_t>((by + 1) * width_ + x)] = TileType::Bridge;
                    }
                }
            }
        }
    }

    std::uniform_int_distribution<int> rx(7, width_ - 8);
    std::uniform_int_distribution<int> ry(3, height_ - 4);

    // Place cover obstacles (stumps/logs in Forest, gravestones/pillars elsewhere)
    int coverCount = 8 + (floorLevel % 4) * 2;
    for (int i = 0; i < coverCount; ++i) {
        int px = rx(rng);
        int py = ry(rng);
        if (std::abs(px - static_cast<int>(spawnPos_.x)) <= 3 &&
            std::abs(py - static_cast<int>(spawnPos_.y)) <= 3) {
            continue;
        }
        if (std::abs(px - static_cast<int>(portalPos_.x)) <= 3 &&
            std::abs(py - static_cast<int>(portalPos_.y)) <= 3) {
            continue;
        }
        TileType cur = grid_[static_cast<size_t>(py * width_ + px)];
        if (cur != TileType::Floor) continue;

        if (biome_ == BiomeType::Forest && i % 2 == 0 && px + 1 < width_ - 2 &&
            grid_[static_cast<size_t>(py * width_ + px + 1)] == TileType::Floor) {
            grid_[static_cast<size_t>(py * width_ + px)] = TileType::LogCover;
            grid_[static_cast<size_t>(py * width_ + px + 1)] = TileType::LogCover;
        } else {
            grid_[static_cast<size_t>(py * width_ + px)] = TileType::Pillar;
        }
    }

    // Place 4 corner torches/braziers
    grid_[static_cast<size_t>(2 * width_ + 3)] = TileType::Brazier;
    grid_[static_cast<size_t>(2 * width_ + (width_ - 4))] = TileType::Brazier;
    grid_[static_cast<size_t>((height_ - 3) * width_ + 3)] = TileType::Brazier;
    grid_[static_cast<size_t>((height_ - 3) * width_ + (width_ - 4))] = TileType::Brazier;
}

bool Dungeon::isSolidForWalk(int gx, int gy) const {
    if (gx < 0 || gy < 0 || gx >= width_ || gy >= height_) return true;
    TileType t = grid_[static_cast<size_t>(gy * width_ + gx)];
    return t == TileType::Wall || t == TileType::Pillar ||
           t == TileType::LogCover || t == TileType::Water || t == TileType::Brazier;
}

bool Dungeon::isSolidForWalkPos(const Vec2& pos) const {
    return isSolidForWalk(static_cast<int>(std::floor(pos.x)),
                          static_cast<int>(std::floor(pos.y)));
}

bool Dungeon::isSolidForBullet(int gx, int gy) const {
    if (gx < 0 || gy < 0 || gx >= width_ || gy >= height_) return true;
    TileType t = grid_[static_cast<size_t>(gy * width_ + gx)];
    return t == TileType::Wall || t == TileType::Pillar ||
           t == TileType::LogCover || t == TileType::Brazier;
}

bool Dungeon::isSolidForBulletPos(const Vec2& pos) const {
    return isSolidForBullet(static_cast<int>(std::floor(pos.x)),
                            static_cast<int>(std::floor(pos.y)));
}

bool Dungeon::isWaterPos(const Vec2& pos) const {
    int gx = static_cast<int>(std::floor(pos.x));
    int gy = static_cast<int>(std::floor(pos.y));
    return tileAt(gx, gy) == TileType::Water;
}

TileType Dungeon::tileAt(int gx, int gy) const {
    if (gx < 0 || gy < 0 || gx >= width_ || gy >= height_) return TileType::Wall;
    return grid_[static_cast<size_t>(gy * width_ + gx)];
}

void Dungeon::openPortal() {
    portalOpen_ = true;
    int px = static_cast<int>(portalPos_.x);
    int py = static_cast<int>(portalPos_.y);
    grid_[static_cast<size_t>(py * width_ + px)] = TileType::Portal;
}

std::vector<Vec2> Dungeon::enemySpawns(int count, unsigned int seed) const {
    std::vector<Vec2> result;
    std::mt19937 rng(seed + 1337u);
    std::uniform_int_distribution<int> rx(width_ / 2 + 2, width_ - 4);
    std::uniform_int_distribution<int> ry(2, height_ - 3);

    int attempts = 0;
    while (static_cast<int>(result.size()) < count && attempts < 300) {
        ++attempts;
        int sx = rx(rng);
        int sy = ry(rng);
        if (isSolidForWalk(sx, sy)) continue;
        Vec2 candidate{static_cast<float>(sx) + 0.5f, static_cast<float>(sy) + 0.5f};
        if ((candidate - spawnPos_).length() < 10.0f) continue;
        result.push_back(candidate);
    }
    return result;
}
