#include "ProjectIndexer.h"
#include <filesystem>
#include <chrono>
#include <iomanip>
#include <sstream>

namespace fs = std::filesystem;

ProjectIndexer::ProjectIndexer(ConfigManager& config, MetadataEngine& meta)
    : m_config(config), m_meta(meta)
{
}

ProjectIndexer::~ProjectIndexer()
{
}

void ProjectIndexer::Scan()
{
    m_projects.clear();
    const auto& paths = m_config.GetProjectPaths();

    for (const auto& path : paths) {
        if (!fs::exists(path) || !fs::is_directory(path)) continue;

        for (const auto& entry : fs::recursive_directory_iterator(path)) {
            if (entry.is_regular_file() && entry.path().extension() == ".als") {
                Project p;
                p.name = entry.path().stem().string();
                p.path = entry.path().string();

                auto ftime = fs::last_write_time(entry);
                auto sctp = std::chrono::time_point_cast<std::chrono::system_clock::duration>(ftime - fs::file_time_type::clock::now() + std::chrono::system_clock::now());
                std::time_t cftime = std::chrono::system_clock::to_time_t(sctp);

                std::tm tm_buf;
                localtime_s(&tm_buf, &cftime);
                std::stringstream ss;
                ss << std::put_time(&tm_buf, "%Y-%m-%d %H:%M:%S");
                p.lastModified = ss.str();
                
                p.metadata = m_meta.GetMetadata(p.path);

                m_projects.push_back(p);
            }
        }
    }
}
