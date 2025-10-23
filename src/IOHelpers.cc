// IOHelpers.cc
#include "IOHelpers.hh"
#include <filesystem>
#include <fstream>

namespace fs = std::filesystem;

bool IOHelpers::AtomicReplaceFile(const std::string& tmpPath, const std::string& targetPath) {
    try {
        fs::rename(tmpPath, targetPath);
        return true;
    } catch (...) { return false; }
}

bool IOHelpers::WriteMetadataJSON(const std::string& path, const std::string& jsonStr) {
    std::ofstream f(path);
    if (!f.is_open()) return false;
    f << jsonStr;
    f.close();
    return true;
}

bool IOHelpers::EnsureDirectory(const std::string& dirPath) {
    try {
        fs::create_directories(dirPath);
        return true;
    } catch (...) { return false; }
}
