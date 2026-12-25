#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;

class $modify(ShipWavePlayer, PlayerObject) {
    struct Fields {
        bool holding = false;
    };

    bool pushButton(PlayerButton button) {
        if (button == PlayerButton::Jump) m_fields->holding = true;
        return PlayerObject::pushButton(button);
    }

    bool releaseButton(PlayerButton button) {
        if (button == PlayerButton::Jump) m_fields->holding = false;
        return PlayerObject::releaseButton(button);
    }

    void update(float dt) {
        bool active = m_isShip && !m_isDead && !m_isDashing &&
            Mod::get()->getSettingValue<bool>("enabled");
        float startY = this->getPositionY();

        PlayerObject::update(dt);
        if (!active) return;

        // move up or down at 45 degrees like the wave (steeper when mini)
        float step = 5.770002f * m_playerSpeed * dt;
        if (m_vehicleSize < 1.f) step *= 2.f;
        float direction = m_fields->holding ? 1.f : -1.f;
        if (m_isUpsideDown) direction = -direction;

        this->setPositionY(startY + step * direction);
        m_yVelocity = direction; // so block collisions know which way we go
    }
};
