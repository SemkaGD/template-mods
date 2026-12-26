#include <Geode/Geode.hpp>

using namespace geode::prelude;
#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(PortalCheckpoint, PlayerObject) {
    void collidedWithObject(float dt, GameObject* obj, cocos2d::CCRect rect, bool skipCheck) {
        bool wasActivated = obj ? obj->m_hasBeenActivated : true;
        PlayerObject::collidedWithObject(dt, obj, rect, skipCheck);

        // Срабатывает на любой портал в режиме практики
        if (obj && !wasActivated && obj->m_hasBeenActivated && obj->m_isPortal) {
            if (auto pl = PlayLayer::get(); pl && pl->m_isPracticeMode) {
                pl->createCheckpoint();
            }
        }
    }
};
