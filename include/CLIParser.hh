// CLIParser.hh
#ifndef CLIPARSER_HH
#define CLIPARSER_HH

#include <string>
#include <vector>

class CLIConfig {
public:
    CLIConfig();
    ~CLIConfig();

    // Parse command-line arguments; returns true on success
    bool Parse(int argc, char** argv);

    // Accessors
    std::string GetConfigPath() const;
    std::string GetRunName() const;
    int GetNumEvents() const;
    int GetNumThreads() const;
    bool GetUseHDF5() const;

private:
    std::string configPath_;
    std::string runName_;
    int numEvents_;
    int numThreads_;
    bool useHDF5_;
};

#endif // CLIPARSER_HH
