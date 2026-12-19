#ifndef SETTINGS_STORAGE_H
#define SETTINGS_STORAGE_H

#include "External/pugixml/pugixml.hpp"

#include <functional>
#include <map>
#include <string>
#include <string_view>
#include <vector>

namespace Settings
{

using StringValues = std::map<std::string, std::string, std::less<>>;

class Storage
{
public:
    explicit Storage(std::string filePath);

    //! Registers a default value for a setting path.
    void SetDefaultValue(std::string_view path, std::string_view defaultValue);

    //! Reads settings from disk, applies defaults for missing entries, and syncs the XML file.
    void Load();

    //! Sets the value for a setting path and saves to disk if the value changed.
    //! @return True if the stored value changed.
    bool SetValue(std::string_view path, const std::string& value);

    //! Gets the stored value for a setting path, or an empty string if not found.
    const std::string& GetValue(std::string_view path) const;

private:
    void ApplyValueToXml(std::string_view path, const std::string& value);
    bool SaveToFile();

    static std::vector<std::string> Tokenize(std::string_view input, char delimiter);

    StringValues _defaultValues;
    StringValues _storedValues;

    pugi::xml_document _doc;
    pugi::xml_node _root;
    std::string _filePath;
};

} // namespace Settings

#endif // SETTINGS_STORAGE_H
