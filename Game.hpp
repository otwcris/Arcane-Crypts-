

#include "Dungeon.hpp"
#include "Entity.hpp"
#include "InputHandler.hpp"
#include "Projectile.hpp"
#include "SaveManager.hpp"
#include <memory>
#include <string>
#include <vector>

enum class ScreenState { Title, CharacterSelect, Playing, RelicDraft, Paused, GameOver };

struct RelicOption {
    std::string title;
    std::string desc;
    int id;
};

class Game {
public:
    Game();
    void run();

private:
    static constexpr int MAP_W = 54;
    static constexpr int MAP_H = 22;

    ScreenState state_ = ScreenState::Title;
    bool running_ = true;
    int floorLevel_ = 1;
    int highScore_ = 0;
    float timeElapsed_ = 0.0f;
    float statusTimer_ = 0.0f;
    std::string statusBanner_;
    Vec2 lastAimDir_{1.0f, 0.0f};

    Dungeon dungeon_;
    std::unique_ptr<Player> player_;
    std::vector<std::unique_ptr<Enemy>> enemies_;
    std::vector<Projectile> projectiles_;
    std::vector<Particle> particles_;
    std::vector<RelicOption> currentRelics_;

    void startNewRun(HeroClass hero);
    bool continueSavedRun();
    void setupFloor(int floor);
    void rollRelicDraft();
    void applyRelic(int index);

    void handleInput(const InputHandler& input, float dt);
    void update(float dt);
    void render() const;

    void firePlayerSpells(Vec2 dir);
    void castFrostNova();
    void performDash(Vec2 dir);
    void spawnBurst(Vec2 pos, const std::string& rgb, int count);
    void saveProgress() const;
};
