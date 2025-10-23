#ifndef IOHELPERS_HH
#define IOHELPERS_HH

#include <string>

namespace IOHelpers {

    // Atomically replace 'target' with 'tmp' (posix rename under the hood).
    // Return true on success.
    bool AtomicReplaceFile(const std::string& tmpPath, const std::string& targetPath);

    // Write a small metadata JSON file to path. The jsonStr should be a valid JSON string.
    // Returns true on success.
    bool WriteMetadataJSON(const std::string& path, const std::string& jsonStr);

    // Ensure directory exists (create if missing). Returns true on success.
    bool EnsureDirectory(const std::string& dirPath);

} // namespace IOHelpers

#endif // IOHELPERS_HH
