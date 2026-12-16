#include <Geode/Geode.hpp>
//#include <km7dev.server_api/ServerAPIEvents.hpp>
#include "Utils.hpp"

using namespace geode::prelude;

// https://github.com/hiimjasmine00/jasmine-tools/blob/6b6a3b00536a341791eb0de33e53b63c49baa8df/src/jasmine.cpp#L39-L66
bool Utils::IsOnGdps() {
    static const bool isOnGdps = []() -> bool {
        std::string url;

//         if (Loader::get()->isModLoaded("km7dev.server_api")) {
//             url = ServerAPIEvents::getCurrentServer().url;
//             if (!url.empty() && url!= "NONE_REGISTERED") {
//                 while (url.ends_with("/")) url.pop_back();
//             } else {
//                 url = "";
//             }
//         }

        // https://github.com/Cvolton/betterinfo-geode/blob/f498ce883bbe50c55521f99ee7dd103e827b2d31/src/utils/ServerUtils.cpp#L34-L54
        if (url.empty()) {
            static_assert(GEODE_COMP_GD_VERSION == 22091, "Incompatible GD version for GDPS check");
            url = std::string(
                reinterpret_cast<const char *>(base::get() +
                    GEODE_WINDOWS(0x758A88)
                    GEODE_ARM_MAC(0x946e1e)
                    GEODE_INTEL_MAC(0xa5c98d)
                    GEODE_ANDROID64(0x11483C0)
                    GEODE_ANDROID32(0xB9D75A)
                    GEODE_IOS(0x7f1da1)
                ), 34
            );
        }

        return url.find("://www.boomlings.com/database") == std::string::npos;
    }();

    return isOnGdps;
}