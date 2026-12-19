#include "settingsmanager.h"

namespace Settings
{

namespace
{
std::string ExtractGroup(const std::string_view path)
{
    return std::string(path.substr(0, path.find_first_of(kDelimiter)));
}
} // namespace

void SettingsManager::Load()
{
    _storages.clear();
    _groups.clear();

    RegisterGroup(General::kGroup, General::kFilePath, General::kSettings);
    RegisterGroup(Network::kGroup, Network::kFilePath, Network::kSettings);
}

void SettingsManager::RegisterGroup(
    const std::string_view group,
    const std::string_view filePath,
    const std::span<const Setting> settings)
{
    auto& storage = _storages.emplace(std::string(group), Storage(std::string(filePath))).first->second;
    _groups.push_back(GroupInfo{std::string(group), settings});

    for (const auto& setting : settings)
        storage.SetDefaultValue(setting.path, setting.defaultValue);

    storage.Load();

    for (const auto& setting : settings)
        _settingChangedEvent.Fire(std::string(setting.path), storage.GetValue(setting.path));
}

void SettingsManager::SetValue(const Setting& setting, const std::string& value)
{
    Storage* storage = FindStorage(setting.path);
    if (!storage)
        return;

    if (storage->SetValue(setting.path, value))
        _settingChangedEvent.Fire(std::string(setting.path), value);
}

const std::string& SettingsManager::GetValue(const Setting& setting) const
{
    const Storage* storage = FindStorage(setting.path);
    if (!storage)
        return kEmptyString;

    return storage->GetValue(setting.path);
}

Storage* SettingsManager::FindStorage(const std::string_view path)
{
    const auto it = _storages.find(ExtractGroup(path));
    return (it != _storages.end()) ? &it->second : nullptr;
}

const Storage* SettingsManager::FindStorage(const std::string_view path) const
{
    const auto it = _storages.find(ExtractGroup(path));
    return (it != _storages.end()) ? &it->second : nullptr;
}

} // namespace Settings
