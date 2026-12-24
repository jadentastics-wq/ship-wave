#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;

// while this exists, the game moves the ship as if it were a wave
struct AsWave {
    PlayerObject* player;
    bool active;

    AsWave(PlayerObject* p) : player(p) {
        active = p->m_isShip && Mod::get()->getSettingValue<bool>("enabled");
        if (active) {
            player->m_isShip = false;
            player->m_isDart = true;
        }
    }
    ~AsWave() {
        if (active) {
            player->m_isDart = false;
            player->m_isShip = true;
        }
    }
};

class $modify(PlayerObject) {
    void update(float dt) {
        AsWave wave(this);
        PlayerObject::update(dt);
    }

    void updateJump(float dt) {
        AsWave wave(this);
        PlayerObject::updateJump(dt);
    }

    bool pushButton(PlayerButton button) {
        AsWave wave(this);
        return PlayerObject::pushButton(button);
    }

    bool releaseButton(PlayerButton button) {
        AsWave wave(this);
        return PlayerObject::releaseButton(button);
    }
};
