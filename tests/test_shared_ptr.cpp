#include "../include/shared_ptr.hpp"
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
    SharedPtr<TestObject> ptr;
    ASSERT_NULL(ptr.get());
    ASSERT_EQUAL(0, ptr.use_count());
    return true;
}

bool test_constructor_with_pointer() {
    TestObject::instance_count = 0;
    {
        SharedPtr<TestObject> ptr(new TestObject());
        ASSERT_NOT_NULL(ptr.get());
        ASSERT_EQUAL(1, ptr.use_count());
        ASSERT_EQUAL(1, TestObject::instance_count);
    }
    ASSERT_EQUAL(0, TestObject::instance_count);
    return true;
}

bool test_copy_constructor() {
    TestObject::instance_count = 0;
    SharedPtr<TestObject> ptr1(new TestObject());
    
    SharedPtr<TestObject> ptr2(ptr1);
    
    ASSERT_EQUAL(ptr1.get(), ptr2.get());
    ASSERT_EQUAL(2, ptr1.use_count());
    ASSERT_EQUAL(2, ptr2.use_count());
    ASSERT_EQUAL(1, TestObject::instance_count);
    return true;
}

bool test_move_constructor() {
    TestObject::instance_count = 0;
    SharedPtr<TestObject> ptr1(new TestObject());
    TestObject* raw_ptr = ptr1.get();
    
    SharedPtr<TestObject> ptr2(std::move(ptr1));
    
    ASSERT_NULL(ptr1.get());
    ASSERT_EQUAL(raw_ptr, ptr2.get());
    ASSERT_EQUAL(0, ptr1.use_count());
    ASSERT_EQUAL(1, ptr2.use_count());
    ASSERT_EQUAL(1, TestObject::instance_count);
    return true;
}

bool test_copy_assignment() {
    TestObject::instance_count = 0;
    SharedPtr<TestObject> ptr1(new TestObject());
    SharedPtr<TestObject> ptr2(new TestObject());
    
    ptr2 = ptr1;
    
    ASSERT_EQUAL(ptr1.get(), ptr2.get());
    ASSERT_EQUAL(2, ptr1.use_count());
    ASSERT_EQUAL(2, ptr2.use_count());
    ASSERT_EQUAL(1, TestObject::instance_count);
    return true;
}

bool test_move_assignment() {
    TestObject::instance_count = 0;
    SharedPtr<TestObject> ptr1(new TestObject());
    SharedPtr<TestObject> ptr2(new TestObject());
    TestObject* raw_ptr = ptr1.get();
    
    ptr2 = std::move(ptr1);
    
    ASSERT_NULL(ptr1.get());
    ASSERT_EQUAL(raw_ptr, ptr2.get());
    ASSERT_EQUAL(0, ptr1.use_count());
    ASSERT_EQUAL(1, ptr2.use_count());
    ASSERT_EQUAL(1, TestObject::instance_count);
    return true;
}

bool test_reset() {
    TestObject::instance_count = 0;
    SharedPtr<TestObject> ptr1(new TestObject());
    SharedPtr<TestObject> ptr2 = ptr1;
    
    ASSERT_EQUAL(2, ptr1.use_count());
    ASSERT_EQUAL(1, TestObject::instance_count);
    
    ptr1.reset();
    ASSERT_NULL(ptr1.get());
    ASSERT_EQUAL(0, ptr1.use_count());
    ASSERT_EQUAL(1, ptr2.use_count());
    ASSERT_EQUAL(1, TestObject::instance_count);
    
    ptr2.reset();
    ASSERT_NULL(ptr2.get());
    ASSERT_EQUAL(0, ptr2.use_count());
    ASSERT_EQUAL(0, TestObject::instance_count);
    
    ptr1.reset(new TestObject());
    ASSERT_NOT_NULL(ptr1.get());
    ASSERT_EQUAL(1, ptr1.use_count());
    ASSERT_EQUAL(1, TestObject::instance_count);
    return true;
}

bool test_dereference_operators() {
    SharedPtr<TestObject> ptr(new TestObject());
    
    ptr->doSomething();  // Test arrow operator
    ASSERT_EQUAL(42, (*ptr).getValue());  // Test dereference operator
    return true;
}

bool test_boolean_conversion() {
    SharedPtr<TestObject> ptr1;
    ASSERT_FALSE(static_cast<bool>(ptr1));
    
    SharedPtr<TestObject> ptr2(new TestObject());
    ASSERT_TRUE(static_cast<bool>(ptr2));
    return true;
}

bool test_make_shared() {
    TestObject::instance_count = 0;
    {
        auto ptr = make_shared<TestObject>();
        ASSERT_NOT_NULL(ptr.get());
        ASSERT_EQUAL(1, ptr.use_count());
        ASSERT_EQUAL(1, TestObject::instance_count);
    }
    ASSERT_EQUAL(0, TestObject::instance_count);
    return true;
}

bool test_multiple_shared_ptrs() {
    TestObject::instance_count = 0;
    {
        SharedPtr<TestObject> ptr1(new TestObject());
        
        {
            SharedPtr<TestObject> ptr2 = ptr1;
            SharedPtr<TestObject> ptr3 = ptr1;
            
            ASSERT_EQUAL(3, ptr1.use_count());
            ASSERT_EQUAL(3, ptr2.use_count());
            ASSERT_EQUAL(3, ptr3.use_count());
            ASSERT_EQUAL(1, TestObject::instance_count);
        }
        
        ASSERT_EQUAL(1, ptr1.use_count());
        ASSERT_EQUAL(1, TestObject::instance_count);
    }
    ASSERT_EQUAL(0, TestObject::instance_count);
    return true;
}

int main() {
    TestFramework test_suite("SharedPtr Tests");
    
    test_suite.run_test("Default Constructor", test_default_constructor);
    test_suite.run_test("Constructor with Pointer", test_constructor_with_pointer);
    test_suite.run_test("Copy Constructor", test_copy_constructor);
    test_suite.run_test("Move Constructor", test_move_constructor);
    test_suite.run_test("Copy Assignment", test_copy_assignment);
    test_suite.run_test("Move Assignment", test_move_assignment);
    test_suite.run_test("Reset", test_reset);
    test_suite.run_test("Dereference Operators", test_dereference_operators);
    test_suite.run_test("Boolean Conversion", test_boolean_conversion);
    test_suite.run_test("make_shared", test_make_shared);
    test_suite.run_test("Multiple SharedPtrs", test_multiple_shared_ptrs);
    
    return 0;
}
