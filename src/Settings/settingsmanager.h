#ifndef SETTINGS_SETTINGSMANAGER_H
#define SETTINGS_SETTINGSMANAGER_H

#include "src/Settings/settings.h"
#include "src/Settings/storage.h"
#include "src/Utils/eventhandler.h"

#include <span>
#include <string>
#include <string_view>
#include <unordered_map>

namespace Settings
{

class SettingsManager
{
public:
    using SettingChangedEvent = EventHandler<
        //! Path of the setting that was changed.
        const std::string&,
        //! Value of the setting that was changed.
        const std::string&>;

    SettingsManager() = default;

    //! Registers all setting groups, loads values from disk, and notifies listeners.
    void Load();

    //! Updates a setting value in its group storage and fires SettingChangedEvent if changed.
    void SetValue(const Setting& setting, const std::string& value);

    //! Gets the current value of a setting, or an empty string if the path is unknown.
    const std::string& GetValue(const Setting& setting) const;

    SettingChangedEvent::Subscriber& GetSettingChangedEvent()
    {
        return _settingChangedEvent.GetSubscriber();
    }

private:
    //! Registers a settings group, applies defaults, loads from disk, and fires
    //! a SettingChangedEvent for every setting in the group.
    void RegisterGroup(
        std::string_view group,
        std::string_view filePath,
        std::span<const Setting> settings);

    Storage* FindStorage(std::string_view path);
    const Storage* FindStorage(std::string_view path) const;

    std::unordered_map<std::string, Storage> _storages;

    SettingChangedEvent _settingChangedEvent;
};

} // namespace Settings

#endif // SETTINGS_SETTINGSMANAGER_H
