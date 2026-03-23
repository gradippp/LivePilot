#include "ConfigManager.h"
#include <fstream>
#include <iostream>
#include <filesystem>

namespace fs = std::filesystem;

ConfigManager::ConfigManager()
{
    m_configPath = "data/config.json";
    if (!fs::exists("data")) {
        fs::create_directory("data");
    }
}

ConfigManager::~ConfigManager()
{
}

bool ConfigManager::Load()
{
    if (!fs::exists(m_configPath)) {
        return false;
    }

    try {
        std::ifstream f(m_configPath);
        nlohmann::json data = nlohmann::json::parse(f);

        if (data.contains("project_paths")) {
            m_projectPaths = data["project_paths"].get<std::vector<std::string>>();
        }
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Error loading config: " << e.what() << std::endl;
        return false;
    }
}

bool ConfigManager::Save()
{
    try {
        nlohmann::json data;
        data["project_paths"] = m_projectPaths;

        std::ofstream f(m_configPath);
        f << data.dump(4);
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Error saving config: " << e.what() << std::endl;
        return false;
    }
}
