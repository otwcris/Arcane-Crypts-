#pragma once

#include "Vec2.hpp"
#include "Projectile.hpp"
#include <memory>
#include <string>
#include <vector>

class Entity {
public:
    Entity(Vec2 pos, int maxHp, float speed, std::string glyph, std::string rgb)
        : pos_(pos), hp_(maxHp), maxHp_(maxHp), speed_(speed),
          glyph_(std::move(glyph)), rgb_(std::move(rgb)) {}

    virtual ~Entity() = default;

    virtual void takeDamage(int amount) {
        hp_ -= amount;
        if (hp_ < 0) hp_ = 0;
        hitFlash_ = 0.14f;
    }

    void tickTimers(float dt) {
        if (hitFlash_ > 0.0f) hitFlash_ -= dt;
        if (slowTimer_ > 0.0f) slowTimer_ -= dt;
    }

    void applySlow(float duration) { slowTimer_ = duration; }

    bool isAlive() const { return hp_ > 0; }
    Vec2 pos() const { return pos_; }
    void setPos(Vec2 p) { pos_ = p; }
    int hp() const { return hp_; }
    int maxHp() const { return maxHp_; }
    float effectiveSpeed() const { return slowTimer_ > 0.0f ? speed_ * 0.55f : speed_; }
    const std::string& glyph() const { return glyph_; }
    std::string renderRgb() const {
        if (hitFlash_ > 0.0f) return "255;255;255";
        if (slowTimer_ > 0.0f) return "130;220;255";
        return rgb_;
    }

protected:
    Vec2 pos_;
    int hp_;
    int maxHp_;
    float speed_;
    std::string glyph_;
    std::string rgb_;
    float hitFlash_ = 0.0f;
    float slowTimer_ = 0.0f;
};

enum class HeroClass { Knight, Mage, BountyHunter };

class Player : public Entity {
public:
    Player(Vec2 startPos, HeroClass hero = HeroClass::Mage)
        : Entity(startPos,
                 hero == HeroClass::Knight ? 140 : (hero == HeroClass::BountyHunter ? 90 : 100),
                 hero == HeroClass::Knight ? 13.0f : (hero == HeroClass::BountyHunter ? 16.5f : 14.0f),
                 hero == HeroClass::Knight ? "K" : (hero == HeroClass::BountyHunter ? "H" : "@"),
                 hero == HeroClass::Knight ? "210;220;235" : (hero == HeroClass::BountyHunter ? "245;175;95" : "180;140;255")),
          heroClass(hero),
          mana(hero == HeroClass::Mage ? 120 : (hero == HeroClass::Knight ? 80 : 100)),
          maxMana(hero == HeroClass::Mage ? 120 : (hero == HeroClass::Knight ? 80 : 100)),
          multiShot(hero == HeroClass::BountyHunter ? 2 : 1) {}

    HeroClass heroClass = HeroClass::Mage;
    int mana = 100;
    int maxMana = 100;
    float manaRegenAcc = 0.0f;
    float shootCooldown = 0.0f;
    float novaCooldown = 0.0f;
    float dashCooldown = 0.0f;
    float invulnTimer = 0.0f;

    // Progression upgrades
    int damageBonus = 0;
    int multiShot = 1;       // 1 = single, 2 = twin, 3 = tri-arc
    int fireRateLevel = 0;
    bool frostBolts = false;
    int lifeStealKills = 0;
    int souls = 0;
    int score = 0;
    int kills = 0;

    std::string className() const {
        switch (heroClass) {
            case HeroClass::Knight: return "Knight";
            case HeroClass::Mage: return "Mage";
            case HeroClass::BountyHunter: return "Bounty Hunter";
        }
        return "Mage";
    }

    void heal(int amt) {
        hp_ += amt;
        if (hp_ > maxHp_) hp_ = maxHp_;
    }

    void increaseMaxHp(int amt) {
        maxHp_ += amt;
        hp_ += amt;
    }

    void setStats(int hpVal, int maxHpVal, int manaVal, int maxManaVal) {
        maxHp_ = maxHpVal;
        hp_ = hpVal;
        maxMana = maxManaVal;
        mana = manaVal;
    }

    void takeDamage(int amount) override {
        if (invulnTimer > 0.0f) return;
        Entity::takeDamage(amount);
        invulnTimer = 0.45f;
    }
};

enum class EnemyKind { Ghoul, Archer, Wraith, Boss };

class Enemy : public Entity {
public:
    Enemy(Vec2 pos, int hp, float speed, std::string glyph, std::string rgb,
          EnemyKind kind, int scoreVal, int soulVal, std::string name)
        : Entity(pos, hp, speed, std::move(glyph), std::move(rgb)),
          kind_(kind), scoreVal_(scoreVal), soulVal_(soulVal), name_(std::move(name)) {}

    virtual void updateAI(const Vec2& target, float dt,
                          std::vector<Projectile>& bullets) = 0;

    EnemyKind kind() const { return kind_; }
    int scoreValue() const { return scoreVal_; }
    int soulValue() const { return soulVal_; }
    const std::string& name() const { return name_; }

protected:
    EnemyKind kind_;
    int scoreVal_;
    int soulVal_;
    std::string name_;
    float attackTimer_ = 0.8f;
    float phaseTimer_ = 0.0f;
};

std::unique_ptr<Enemy> makeEnemy(EnemyKind kind, Vec2 pos, int floorLevel);
