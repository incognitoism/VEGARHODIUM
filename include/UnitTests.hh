// UnitTests.hh
#ifndef UNITTESTS_HH
#define UNITTESTS_HH

#include <string>
#include <vector>
#include <functional>

class UnitTests {
public:
    using TestFunc = std::function<bool(void)>;

    UnitTests();
    ~UnitTests();

    void Register(const std::string& name, TestFunc fn);
    bool RunAll(bool stopOnFailure = false);
    std::vector<std::string> FailedTests() const;
    std::vector<std::string> PassedTests() const;

private:
    std::vector<std::pair<std::string, TestFunc>> tests_;
    std::vector<std::string> failed_;
    std::vector<std::string> passed_;
};

#endif // UNITTESTS_HH
