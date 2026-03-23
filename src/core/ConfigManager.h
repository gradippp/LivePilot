#pragma once

#include <string>
#include <vector>
#include <nlohmann/json.hpp>

class ConfigManager
{
public:
    ConfigManager();
    ~ConfigManager();

    bool Load();
    bool Save();

    const std::vector<std::string>& GetProjectPaths() const { return m_projectPaths; }
    void AddProjectPath(const std::string& path) { m_projectPaths.push_back(path); Save(); }
    void SetProjectPaths(const std::vector<std::string>& paths) { m_projectPaths = paths; Save(); }

private:
    std::string m_configPath;
    std::vector<std::string> m_projectPaths;
};
