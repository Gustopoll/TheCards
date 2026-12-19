#include "storage.h"

#include "src/Settings/settings.h"

#include <filesystem>
#include <utility>

namespace Settings
{

Storage::Storage(std::string filePath)
{
    const auto segments = Tokenize(filePath, kDelimiter);
    const std::string rootName = segments.empty() ? "Settings" : segments.back() + "Settings";

    _root = _doc.append_child(rootName.c_str());
    _filePath = std::move(filePath) + ".xml";
}

void Storage::SetDefaultValue(const std::string_view path, const std::string_view defaultValue)
{
    _defaultValues.insert_or_assign(std::string(path), std::string(defaultValue));
}

void Storage::Load()
{
    struct Walker : pugi::xml_tree_walker
    {
        bool for_each(pugi::xml_node& node) override
        {
            auto path = node.path(kDelimiter);
            const auto index = path.find_first_of(kDelimiter, 1);
            if (index == std::string::npos)
                return true;

            path = path.substr(index + 1);

            const auto it = values.find(path);
            if (it != values.end() && !node.text().empty())
                it->second = node.text().get();

            return true;
        }

        StringValues values;
    };

    pugi::xml_document loadedDoc;
    loadedDoc.load_file(_filePath.c_str());

    Walker walker;
    walker.values = _defaultValues;
    loadedDoc.traverse(walker);

    _storedValues = std::move(walker.values);

    for (const auto& [path, value] : _storedValues)
        ApplyValueToXml(path, value);

    SaveToFile();
}

bool Storage::SetValue(const std::string_view path, const std::string& value)
{
    const auto it = _storedValues.find(path);
    if (it != _storedValues.end() && it->second == value)
        return false;

    ApplyValueToXml(path, value);
    SaveToFile();
    _storedValues.insert_or_assign(std::string(path), value);
    return true;
}

const std::string& Storage::GetValue(const std::string_view path) const
{
    const auto it = _storedValues.find(path);
    if (it == _storedValues.end())
        return kEmptyString;

    return it->second;
}

void Storage::ApplyValueToXml(const std::string_view path, const std::string& value)
{
    const auto tokens = Tokenize(path, kDelimiter);

    auto node = _root;
    for (const auto& item : tokens)
    {
        pugi::xml_node existing;
        for (const auto& child : node.children())
        {
            if (child.name() == item)
            {
                existing = child;
                break;
            }
        }

        node = existing.empty() ? node.append_child(item.c_str()) : existing;
    }

    node.text().set(value.c_str());
}

bool Storage::SaveToFile()
{
    const std::filesystem::path targetPath(_filePath);
    if (targetPath.has_parent_path())
    {
        std::error_code ec;
        std::filesystem::create_directories(targetPath.parent_path(), ec);
    }

    return _doc.save_file(_filePath.c_str());
}

std::vector<std::string> Storage::Tokenize(const std::string_view input, const char delimiter)
{
    std::vector<std::string> tokens;
    size_t start = 0;

    while (start <= input.size())
    {
        const size_t end = input.find(delimiter, start);
        const size_t length = (end == std::string_view::npos) ? (input.size() - start) : (end - start);

        if (length > 0)
            tokens.emplace_back(input.substr(start, length));

        if (end == std::string_view::npos)
            break;

        start = end + 1;
    }

    return tokens;
}

} // namespace Settings
