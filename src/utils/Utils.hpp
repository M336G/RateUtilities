#pragma once
#include <Geode/Geode.hpp>

using namespace geode::prelude;

class Utils {
private:
    static std::string const& RequestUserAgent;
    static asp::Duration const RequestTimeout;

public:
    static std::string GetBaseUrl();
    static bool IsOnGdps();

    static arc::Future<Result<bool, void>> IsModerator();
};