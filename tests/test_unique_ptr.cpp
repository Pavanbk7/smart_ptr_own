#include "../include/unique_ptr.hpp"
#include "test_framework.hpp"
#include <string>

// Test class for tracking construction/destruction
class TestObject {
public:
    static int instance_count;
    
    TestObject() { ++instance_count; }
    ~TestObject() { --instance_count; }
    
    void doSomething() const {}
    int getValue() const { return 42; }
};

int TestObject::instance_count = 0;

bool test_default_constructor() {
    UniquePtr<TestObject> ptr;
    ASSERT_NULL(ptr.get());
    return true;
}

bool test_constructor_with_pointer() {
    TestObject::instance_count = 0;
    {
        UniquePtr<TestObject> ptr(new TestObject());
        ASSERT_NOT_NULL(ptr.get());
        ASSERT_EQUAL(1, TestObject::instance_count);
    }
    ASSERT_EQUAL(0, TestObject::instance_count);
    return true;
}

bool test_move_constructor() {
    TestObject::instance_count = 0;
    UniquePtr<TestObject> ptr1(new TestObject());
    TestObject* raw_ptr = ptr1.get();
    
    UniquePtr<TestObject> ptr2(std::move(ptr1));
    
    ASSERT_NULL(ptr1.get());
    ASSERT_EQUAL(raw_ptr, ptr2.get());
    ASSERT_EQUAL(1, TestObject::instance_count);
    return true;
}

bool test_move_assignment() {
    TestObject::instance_count = 0;
    UniquePtr<TestObject> ptr1(new TestObject());
    UniquePtr<TestObject> ptr2(new TestObject());
    TestObject* raw_ptr = ptr1.get();
    
    ptr2 = std::move(ptr1);
    
    ASSERT_NULL(ptr1.get());
    ASSERT_EQUAL(raw_ptr, ptr2.get());
    ASSERT_EQUAL(1, TestObject::instance_count);
    return true;
}

bool test_reset() {
    TestObject::instance_count = 0;
    UniquePtr<TestObject> ptr(new TestObject());
    ASSERT_EQUAL(1, TestObject::instance_count);
    
    ptr.reset();
    ASSERT_NULL(ptr.get());
    ASSERT_EQUAL(0, TestObject::instance_count);
    
    ptr.reset(new TestObject());
    ASSERT_NOT_NULL(ptr.get());
    ASSERT_EQUAL(1, TestObject::instance_count);
    return true;
}

bool test_release() {
    TestObject::instance_count = 0;
    UniquePtr<TestObject> ptr(new TestObject());
    
    TestObject* raw_ptr = ptr.release();
    ASSERT_NOT_NULL(raw_ptr);
    ASSERT_NULL(ptr.get());
    ASSERT_EQUAL(1, TestObject::instance_count);
    
    delete raw_ptr;
    ASSERT_EQUAL(0, TestObject::instance_count);
    return true;
}

bool test_dereference_operators() {
    UniquePtr<TestObject> ptr(new TestObject());
    
    ptr->doSomething();  // Test arrow operator
    ASSERT_EQUAL(42, (*ptr).getValue());  // Test dereference operator
    return true;
}

bool test_boolean_conversion() {
    UniquePtr<TestObject> ptr1;
    ASSERT_FALSE(static_cast<bool>(ptr1));
    
    UniquePtr<TestObject> ptr2(new TestObject());
    ASSERT_TRUE(static_cast<bool>(ptr2));
    return true;
}

bool test_array_specialization() {
    UniquePtr<int[]> array_ptr(new int[5]);
    
    for (int i = 0; i < 5; ++i) {
        array_ptr[i] = i * 10;
    }
    
    ASSERT_EQUAL(0, array_ptr[0]);
    ASSERT_EQUAL(10, array_ptr[1]);
    ASSERT_EQUAL(20, array_ptr[2]);
    ASSERT_EQUAL(30, array_ptr[3]);
    ASSERT_EQUAL(40, array_ptr[4]);
    return true;
}

bool test_make_unique() {
    TestObject::instance_count = 0;
    {
        auto ptr = make_unique<TestObject>();
        ASSERT_NOT_NULL(ptr.get());
        ASSERT_EQUAL(1, TestObject::instance_count);
    }
    ASSERT_EQUAL(0, TestObject::instance_count);
    return true;
}

bool test_make_unique_array() {
    auto array_ptr = make_unique_array<int>(5);
    ASSERT_NOT_NULL(array_ptr.get());
    return true;
}

int main() {
    TestFramework test_suite("UniquePtr Tests");
    
    test_suite.run_test("Default Constructor", test_default_constructor);
    test_suite.run_test("Constructor with Pointer", test_constructor_with_pointer);
    test_suite.run_test("Move Constructor", test_move_constructor);
    test_suite.run_test("Move Assignment", test_move_assignment);
    test_suite.run_test("Reset", test_reset);
    test_suite.run_test("Release", test_release);
    test_suite.run_test("Dereference Operators", test_dereference_operators);
    test_suite.run_test("Boolean Conversion", test_boolean_conversion);
    test_suite.run_test("Array Specialization", test_array_specialization);
    test_suite.run_test("make_unique", test_make_unique);
    test_suite.run_test("make_unique_array", test_make_unique_array);
    
    return 0;
}
