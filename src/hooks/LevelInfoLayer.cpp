#include <Geode/Geode.hpp>
#include "../managers/SettingsManager.hpp"
#include "../utils/Utils.hpp"

using namespace geode::prelude;

static bool s_shownPermissionsWarning = false;
$on_mod(Loaded) {
    s_shownPermissionsWarning = Mod::get()->getSavedValue<bool>("shown-permissions-warning");
}

#include <Geode/modify/LevelInfoLayer.hpp>
class $modify(LevelInfoLayer) {
    bool init(GJGameLevel *level, bool challenge) {
        if (!LevelInfoLayer::init(level, challenge))
            return false;

        if (!Utils::IsOnGdps() || (!SettingsManager::ShowDailyButton && !SettingsManager::ShowWeeklyButton))
            return true;

        auto *leftMenu = static_cast<CCMenu *>(getChildByID("left-side-menu"));
        if (!leftMenu) return true;

        int levelID = m_level->m_levelID;

        if (SettingsManager::ShowDailyButton) {
            auto *dailyButton = CCMenuItemExt::createSpriteExtra(
                CircleButtonSprite::createWithSpriteFrameName("gj_dailyCrown_001.png"), 
                [levelID](CCMenuItemSpriteExtra *) {
                    if (SettingsManager::ShowConfirmationMessage) {
                        std::string message = "This will set the current level as the <cy>next daily level</c>.\n";
                        if (!s_shownPermissionsWarning) {
                            message +=
                                "This will <co>only work</c> if you have <cy>permissions to set daily levels</c> on a GDPS!\n"
                                "Using it <co>without the mentioned permissions</c> will result in <cr>nothing happening</c> when you click Proceed.\n"
                                "<cr>This will not be shown again.</c>\n";
                            
                            Mod::get()->setSavedValue("shown-permissions-warning", true);
                            s_shownPermissionsWarning = true;
                        }
                        message += "<co>Are you sure you want to proceed?</c>";

                        createQuickPopup(
                            "Set Daily Level",
                            message,
                            "Cancel", "Proceed",
                            [levelID](auto, bool btn2) {
                                if (btn2) {
                                    GameLevelManager::sharedState()->uploadComment(
                                        SettingsManager::DailyCommand, CommentType::Level, levelID, 0
                                    );
                                }
                            }
                        );
                    } else {
                        GameLevelManager::sharedState()->uploadComment(
                            SettingsManager::DailyCommand, CommentType::Level, levelID, 0
                        );
                    }
                }
            );
            dailyButton->setID("daily-button"_spr);
            leftMenu->addChild(dailyButton);
        }

        if (SettingsManager::ShowWeeklyButton) {
            auto *weeklyButton = CCMenuItemExt::createSpriteExtra(
                CircleButtonSprite::createWithSpriteFrameName("gj_weeklyCrown_001.png"), 
                [levelID](CCMenuItemSpriteExtra *) {
                    if (SettingsManager::ShowConfirmationMessage) {
                        std::string message = "This will set the current level as the <cb>next weekly level</c>.\n";
                        if (!s_shownPermissionsWarning) {
                            message +=
                                "This will <co>only work</c> if you have <cb>permissions to set weekly levels</c> on a GDPS!\n"
                                "Using it <co>without the mentioned permissions</c> will result in <cr>nothing happening</c> when you click Proceed.\n"
                                "<cr>This will not be shown again.</c>\n";
                            
                            Mod::get()->setSavedValue("shown-permissions-warning", true);
                            s_shownPermissionsWarning = true;
                        }
                        message += "<co>Are you sure you want to proceed?</c>";

                        createQuickPopup(
                            "Set Weekly Level",
                            message,
                            "Cancel", "Proceed",
                            [levelID](auto, bool btn2) {
                                if (btn2) {
                                    GameLevelManager::sharedState()->uploadComment(
                                        SettingsManager::WeeklyCommand, CommentType::Level, levelID, 0
                                    );
                                }
                            }
                        );
                    } else {
                        GameLevelManager::sharedState()->uploadComment(
                            SettingsManager::WeeklyCommand, CommentType::Level, levelID, 0
                        );
                    }
                }
            );
            weeklyButton->setID("weekly-button"_spr);
            leftMenu->addChild(weeklyButton);
        }

        leftMenu->updateLayout();
        return true;
    }
};