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
};

namespace General
{
    constexpr auto kGroup = "General";
    constexpr auto kFilePath = "Data/Settings/General";

    constexpr Setting kFullscreen{"General/Fullscreen", "false"};

    constexpr std::array kSettings =
    {
        kFullscreen,
    };
}

namespace Network
{
    constexpr auto kGroup = "Network";
    constexpr auto kFilePath = "Data/Settings/Network";

    constexpr Setting kServerPort{"Network/ServerPort", "3652"};

    constexpr std::array kSettings =
    {
        kServerPort,
    };
}

} // namespace Settings

#endif // SETTINGS_H
