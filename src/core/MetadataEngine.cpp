#include "MetadataEngine.h"
#include <fstream>
#include <filesystem>
#include <iostream>

namespace fs = std::filesystem;

MetadataEngine::MetadataEngine() {
    m_dataPath = "data/metadata.json";
    if (!fs::exists("data")) {
        fs::create_directory("data");
    }
    Load();
}

MetadataEngine::~MetadataEngine() {
    Save();
}

bool MetadataEngine::Load() {
    if (!fs::exists(m_dataPath)) return false;
    try {
        std::ifstream f(m_dataPath);
        nlohmann::json data = nlohmann::json::parse(f);
        for (auto& [path, metaJson] : data.items()) {
            ProjectMetadata meta;
            if (metaJson.contains("tags")) meta.tags = metaJson["tags"].get<std::vector<std::string>>();
            if (metaJson.contains("notes")) meta.notes = metaJson["notes"].get<std::string>();
            if (metaJson.contains("hours_worked")) meta.hoursWorked = metaJson["hours_worked"].get<double>();
            if (metaJson.contains("last_opened")) meta.lastOpened = metaJson["last_opened"].get<std::string>();
            m_metadataMap[path] = meta;
        }
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Metadata load error: " << e.what() << std::endl;
        return false;
    }
}

bool MetadataEngine::Save() {
    try {
        nlohmann::json data;
        for (auto const& [path, meta] : m_metadataMap) {
            nlohmann::json metaJson;
            metaJson["tags"] = meta.tags;
            metaJson["notes"] = meta.notes;
            metaJson["hours_worked"] = meta.hoursWorked;
            metaJson["last_opened"] = meta.lastOpened;
            data[path] = metaJson;
        }
        std::ofstream f(m_dataPath);
        f << data.dump(4);
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Metadata save error: " << e.what() << std::endl;
        return false;
    }
}

ProjectMetadata& MetadataEngine::GetMetadata(const std::string& projectPath) {
    return m_metadataMap[projectPath];
}

void MetadataEngine::UpdateMetadata(const std::string& projectPath, const ProjectMetadata& meta) {
    m_metadataMap[projectPath] = meta;
    Save();
}
