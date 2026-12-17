#include <Geode/Geode.hpp>
#include "../managers/SettingsManager.hpp"
#include "../utils/Utils.hpp"

using namespace geode::prelude;

static bool s_shownGDPSWarning = false;
static bool s_shownNonModeratorWarning = false;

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

        if (Utils::IsOnGdps()) {
            if (!s_shownNonModeratorWarning && SettingsManager::ShowNonModeratorWarning) {
                async::spawn([this] -> arc::Future<> {
                    auto result = co_await Utils::IsModerator();
                    if (!result.isOk()) co_return;

                    bool isModerator = result.unwrap();
                    
                    if (!isModerator) {
                        queueInMainThread([this] {
                            auto *alert = FLAlertLayer::create(
                                "Rate Utilities Warning",
                                "It seems like you are <co>not a moderator</c> on this GDPS.\n"
                                "Using this mod <cy>without the required permissions</c> will <cr>not work</c>.\n"
                                "<co>You can disable this warning in the mod's settings.</c>",
                                "OK"
                            );
                            alert->m_scene = this;
                            alert->show();

                            s_shownNonModeratorWarning = true;
                        });
                    }
                });
            }
        }

        return true;
    }
};