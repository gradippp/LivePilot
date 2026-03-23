#pragma once

#include <string>
#include <vector>
#include <map>
#include <nlohmann/json.hpp>

struct ProjectMetadata {
    std::vector<std::string> tags;
    std::string notes;
    double hoursWorked = 0.0;
    std::string lastOpened;
};

class MetadataEngine {
public:
    MetadataEngine();
    ~MetadataEngine();

    bool Load();
    bool Save();

    ProjectMetadata& GetMetadata(const std::string& projectPath);
    void UpdateMetadata(const std::string& projectPath, const ProjectMetadata& meta);

private:
    std::string m_dataPath;
    std::map<std::string, ProjectMetadata> m_metadataMap;
};
