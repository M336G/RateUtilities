#include <Geode/Geode.hpp>
#include "../utils/Utils.hpp"

using namespace geode::prelude;

static bool s_shownGDPSWarning = false;

#include <Geode/modify/MenuLayer.hpp>
class $modify(MenuLayer) {
    bool init() {
        if (!MenuLayer::init())
            return false;

        if (!s_shownGDPSWarning && !Utils::IsOnGdps()) {
            auto *alert = FLAlertLayer::create(
                "Rate Utilities Disabled",
                "<cj>Rate Utilities</c> has been <cr>disabled</c> as you are <co>not on a GDPS</c>.",
                "OK"
            );
            alert->m_scene = this;
            alert->show();

            s_shownGDPSWarning = true;
        }

        return true;
    }
};