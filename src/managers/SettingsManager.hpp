#pragma once

class SettingsManager {
public:
    static bool ShowDailyButton;
    static bool ShowWeeklyButton;

    static std::string DailyCommand;
    static std::string WeeklyCommand;

    static bool ShowConfirmationMessage;
    static bool ShowNonModeratorWarning;
};