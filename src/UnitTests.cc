// UnitTests.cc
#include "UnitTests.hh"
#include <iostream>

UnitTests::UnitTests() = default;
UnitTests::~UnitTests() = default;

void UnitTests::Register(const std::string& name, TestFunc fn) {
    tests_.push_back({name, fn});
}

bool UnitTests::RunAll(bool stopOnFailure) {
    bool all_passed = true;
    for (auto& [name, fn] : tests_) {
        bool result = false;
        try { result = fn(); }
        catch (...) { result = false; }

        if (result) {
            passed_.push_back(name);
            std::cout << "[PASS] " << name << std::endl;
        } else {
            failed_.push_back(name);
            std::cout << "[FAIL] " << name << std::endl;
            all_passed = false;
            if (stopOnFailure) break;
        }
    }
    return all_passed;
}

std::vector<std::string> UnitTests::FailedTests() const { return failed_; }
std::vector<std::string> UnitTests::PassedTests() const { return passed_; }
