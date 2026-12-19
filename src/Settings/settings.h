#ifndef SETTINGS_H
#define SETTINGS_H

#include <array>
#include <string>
#include <string_view>

namespace Settings
{

constexpr char kDelimiter = '/';
inline const std::string kEmptyString;

struct Setting
{
    std::string_view path;
    std::string_view defaultValue;
    std::string_view displayName;
};

namespace General
{
    constexpr auto kGroup = "General";
    constexpr auto kFilePath = "Data/Settings/General";

    constexpr Setting kFullscreen{"General/Fullscreen", "false", "Fullscreen mode"};
    constexpr Setting kBigPic{"General/BigPicture", "true", "BigPicture mode"};

    constexpr std::array kSettings =
    {
        kFullscreen,
        kBigPic
    };
}

namespace Network
{
    constexpr auto kGroup = "Network";
    constexpr auto kFilePath = "Data/Settings/Network";

    constexpr Setting kServerPort{"Network/ServerPort", "3652", "Server port"};

    constexpr std::array kSettings =
    {
        kServerPort,
    };
}

} // namespace Settings

#endif // SETTINGS_H
