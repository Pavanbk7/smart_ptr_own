#ifndef TEST_CLASS_HPP
#define TEST_CLASS_HPP

#include <iostream>
#include <string>

/**
 * @brief Test class that prints messages on construction and destruction
 * 
 * This class is used to demonstrate the behavior of smart pointers.
 * It prints messages when objects are constructed and destroyed.
 */
class TestObject {
public:
    // Default constructor
    TestObject() : id_("unknown") {
        std::cout << "TestObject constructed: " << id_ << std::endl;
    }
    
    // Constructor with id
    explicit TestObject(const std::string& id) : id_(id) {
        std::cout << "TestObject constructed: " << id_ << std::endl;
    }
    
    // Copy constructor
    TestObject(const TestObject& other) : id_(other.id_ + " (copy)") {
        std::cout << "TestObject copy-constructed: " << id_ << std::endl;
    }
    
    // Move constructor
    TestObject(TestObject&& other) noexcept : id_(std::move(other.id_)) {
        other.id_ = "moved-from";
        std::cout << "TestObject move-constructed: " << id_ << std::endl;
    }
    
    // Destructor
    ~TestObject() {
        std::cout << "TestObject destroyed: " << id_ << std::endl;
    }
    
    // A method to demonstrate pointer usage
    void doSomething() const {
        std::cout << "TestObject " << id_ << " is doing something" << std::endl;
    }
    
    // Get the id
    const std::string& getId() const {
        return id_;
    }
    
private:
    std::string id_;  // Identifier for this object
};

#endif // TEST_CLASS_HPP
