#pragma once

#include <string>
#include <vector>
#include <filesystem>
#include "ConfigManager.h"
#include "MetadataEngine.h"

struct Project {
    std::string name;
    std::string path;
    std::string lastModified;
    ProjectMetadata metadata;
};

class ProjectIndexer
{
public:
    ProjectIndexer(ConfigManager& config, MetadataEngine& meta);
    ~ProjectIndexer();

    void Scan();
    const std::vector<Project>& GetProjects() const { return m_projects; }

private:
    ConfigManager& m_config;
    MetadataEngine& m_meta;
    std::vector<Project> m_projects;
};
