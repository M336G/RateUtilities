#include <Geode/Geode.hpp>
#include "SettingsManager.hpp"

using namespace geode::prelude;

using namespace geode::prelude;

bool SettingsManager::ShowDailyButton = true;
bool SettingsManager::ShowWeeklyButton = true;
bool SettingsManager::ShowConfirmationMessage = true;
bool SettingsManager::ShowNonModeratorWarning = true;

$on_mod(Loaded) {
    SettingsManager::ShowDailyButton = !Mod::get()->getSettingValue<bool>("disable-daily-button");
    SettingsManager::ShowWeeklyButton = !Mod::get()->getSettingValue<bool>("disable-weekly-button");
    SettingsManager::ShowConfirmationMessage = !Mod::get()->getSettingValue<bool>("disable-confirmation-message");
    SettingsManager::ShowNonModeratorWarning = !Mod::get()->getSettingValue<bool>("disable-non-moderator-warning");
}

$execute {
    listenForSettingChanges<bool>("disable-daily-button", [](bool enabled) {
        SettingsManager::ShowDailyButton = !enabled;
    });
    listenForSettingChanges<bool>("disable-weekly-button", [](bool enabled) {
        SettingsManager::ShowWeeklyButton = !enabled;
    });
    listenForSettingChanges<bool>("disable-confirmation-message", [](bool enabled) {
        SettingsManager::ShowConfirmationMessage = !enabled;
    });
    listenForSettingChanges<bool>("disable-non-moderator-warning", [](bool enabled) {
        SettingsManager::ShowNonModeratorWarning = !enabled;
    });
};