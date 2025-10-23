#ifndef VERSIONINFO_HH
#define VERSIONINFO_HH

#include <string>
#include <nlohmann/json.hpp> // optional; implementation may avoid this include in header

struct VersionInfo {
    std::string git_commit = "";
    std::string geant4_version = "";
    std::string physics_list = "";
    std::string geometry_hash = "";     // e.g., md5/sha256 of geometry description
    uint64_t    rng_seed = 0;
    std::string build_date = "";        // ISO8601
    std::string container_image = "";   // docker image digest

    // Convenience: produce JSON string for metadata file.
    std::string ToJson() const;
};

#endif // VERSIONINFO_HH