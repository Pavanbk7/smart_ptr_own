#ifndef TEST_FRAMEWORK_HPP
#define TEST_FRAMEWORK_HPP

#include <iostream>
#include <string>
#include <vector>
#include <functional>

/**
 * @brief Simple test framework for unit testing
 */
class TestFramework {
public:
    // Constructor
    TestFramework(const std::string& suite_name) : suite_name_(suite_name), tests_run_(0), tests_passed_(0) {
        std::cout << "=== Test Suite: " << suite_name_ << " ===" << std::endl;
    }
    
    // Destructor - prints test summary
    ~TestFramework() {
        std::cout << "\nTest Summary for " << suite_name_ << ":" << std::endl;
        std::cout << "Tests run: " << tests_run_ << std::endl;
        std::cout << "Tests passed: " << tests_passed_ << std::endl;
        std::cout << "Tests failed: " << (tests_run_ - tests_passed_) << std::endl;
        
        if (tests_run_ == tests_passed_) {
            std::cout << "All tests passed!" << std::endl;
        } else {
            std::cout << "Some tests failed!" << std::endl;
        }
    }
    
    // Run a test case
    void run_test(const std::string& test_name, std::function<bool()> test_func) {
        std::cout << "\nRunning test: " << test_name << std::endl;
        tests_run_++;
        
        bool result = false;
        try {
            result = test_func();
        } catch (const std::exception& e) {
            std::cout << "Exception caught: " << e.what() << std::endl;
            result = false;
        } catch (...) {
            std::cout << "Unknown exception caught" << std::endl;
            result = false;
        }
        
        if (result) {
            std::cout << "PASS: " << test_name << std::endl;
            tests_passed_++;
        } else {
            std::cout << "FAIL: " << test_name << std::endl;
        }
    }
    
private:
    std::string suite_name_;
    int tests_run_;
    int tests_passed_;
};

// Helper macros for assertions
#define ASSERT_TRUE(condition) \
    if (!(condition)) { \
        std::cout << "Assertion failed: " #condition << std::endl; \
        return false; \
    }

#define ASSERT_FALSE(condition) \
    if (condition) { \
        std::cout << "Assertion failed: !" #condition << std::endl; \
        return false; \
    }

#define ASSERT_EQUAL(expected, actual) \
    if ((expected) != (actual)) { \
        std::cout << "Assertion failed: " #expected " == " #actual << std::endl; \
        std::cout << "Expected: " << (expected) << ", Actual: " << (actual) << std::endl; \
        return false; \
    }

#define ASSERT_NOT_EQUAL(expected, actual) \
    if ((expected) == (actual)) { \
        std::cout << "Assertion failed: " #expected " != " #actual << std::endl; \
        std::cout << "Both are: " << (expected) << std::endl; \
        return false; \
    }

#define ASSERT_NULL(pointer) \
    if ((pointer) != nullptr) { \
        std::cout << "Assertion failed: " #pointer " == nullptr" << std::endl; \
        return false; \
    }

#define ASSERT_NOT_NULL(pointer) \
    if ((pointer) == nullptr) { \
        std::cout << "Assertion failed: " #pointer " != nullptr" << std::endl; \
        return false; \
    }

#endif // TEST_FRAMEWORK_HPP
