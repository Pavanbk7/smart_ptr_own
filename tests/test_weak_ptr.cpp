#include "../include/weak_ptr.hpp"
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
    WeakPtr<TestObject> ptr;
    ASSERT_TRUE(ptr.expired());
    ASSERT_EQUAL(0, ptr.use_count());
    return true;
}

bool test_constructor_from_shared_ptr() {
    TestObject::instance_count = 0;
    SharedPtr<TestObject> shared(new TestObject());
    
    WeakPtr<TestObject> weak(shared);
    
    ASSERT_FALSE(weak.expired());
    ASSERT_EQUAL(1, weak.use_count());
    ASSERT_EQUAL(1, TestObject::instance_count);
    return true;
}

bool test_copy_constructor() {
    TestObject::instance_count = 0;
    SharedPtr<TestObject> shared(new TestObject());
    WeakPtr<TestObject> weak1(shared);
    
    WeakPtr<TestObject> weak2(weak1);
    
    ASSERT_FALSE(weak1.expired());
    ASSERT_FALSE(weak2.expired());
    ASSERT_EQUAL(1, weak1.use_count());
    ASSERT_EQUAL(1, weak2.use_count());
    ASSERT_EQUAL(1, TestObject::instance_count);
    return true;
}

bool test_move_constructor() {
    TestObject::instance_count = 0;
    SharedPtr<TestObject> shared(new TestObject());
    WeakPtr<TestObject> weak1(shared);
    
    WeakPtr<TestObject> weak2(std::move(weak1));
    
    ASSERT_TRUE(weak1.expired());
    ASSERT_EQUAL(0, weak1.use_count());
    ASSERT_FALSE(weak2.expired());
    ASSERT_EQUAL(1, weak2.use_count());
    ASSERT_EQUAL(1, TestObject::instance_count);
    return true;
}

bool test_copy_assignment() {
    TestObject::instance_count = 0;
    SharedPtr<TestObject> shared1(new TestObject());
    SharedPtr<TestObject> shared2(new TestObject());
    
    WeakPtr<TestObject> weak1(shared1);
    WeakPtr<TestObject> weak2(shared2);
    
    weak2 = weak1;
    
    ASSERT_FALSE(weak1.expired());
    ASSERT_FALSE(weak2.expired());
    ASSERT_EQUAL(1, weak1.use_count());
    ASSERT_EQUAL(1, weak2.use_count());
    ASSERT_EQUAL(2, TestObject::instance_count);
    
    shared2.reset();
    ASSERT_EQUAL(1, TestObject::instance_count);
    return true;
}

bool test_assignment_from_shared_ptr() {
    TestObject::instance_count = 0;
    SharedPtr<TestObject> shared1(new TestObject());
    SharedPtr<TestObject> shared2(new TestObject());
    
    WeakPtr<TestObject> weak(shared1);
    
    weak = shared2;
    
    ASSERT_FALSE(weak.expired());
    ASSERT_EQUAL(1, weak.use_count());
    ASSERT_EQUAL(2, TestObject::instance_count);
    return true;
}

bool test_move_assignment() {
    TestObject::instance_count = 0;
    SharedPtr<TestObject> shared(new TestObject());
    
    WeakPtr<TestObject> weak1(shared);
    WeakPtr<TestObject> weak2;
    
    weak2 = std::move(weak1);
    
    ASSERT_TRUE(weak1.expired());
    ASSERT_EQUAL(0, weak1.use_count());
    ASSERT_FALSE(weak2.expired());
    ASSERT_EQUAL(1, weak2.use_count());
    ASSERT_EQUAL(1, TestObject::instance_count);
    return true;
}

bool test_expired() {
    TestObject::instance_count = 0;
    WeakPtr<TestObject> weak;
    
    ASSERT_TRUE(weak.expired());
    
    {
        SharedPtr<TestObject> shared(new TestObject());
        weak = shared;
        
        ASSERT_FALSE(weak.expired());
        ASSERT_EQUAL(1, TestObject::instance_count);
    }
    
    ASSERT_TRUE(weak.expired());
    ASSERT_EQUAL(0, TestObject::instance_count);
    return true;
}

bool test_lock() {
    TestObject::instance_count = 0;
    WeakPtr<TestObject> weak;
    
    {
        SharedPtr<TestObject> shared(new TestObject());
        weak = shared;
        
        SharedPtr<TestObject> locked = weak.lock();
        ASSERT_NOT_NULL(locked.get());
        ASSERT_EQUAL(2, locked.use_count());
        ASSERT_EQUAL(1, TestObject::instance_count);
    }
    
    SharedPtr<TestObject> locked = weak.lock();
    ASSERT_NULL(locked.get());
    ASSERT_EQUAL(0, TestObject::instance_count);
    return true;
}

bool test_reset() {
    TestObject::instance_count = 0;
    SharedPtr<TestObject> shared(new TestObject());
    
    WeakPtr<TestObject> weak(shared);
    ASSERT_FALSE(weak.expired());
    
    weak.reset();
    ASSERT_TRUE(weak.expired());
    ASSERT_EQUAL(0, weak.use_count());
    ASSERT_EQUAL(1, TestObject::instance_count);
    return true;
}

bool test_cyclic_references() {
    struct Node {
        SharedPtr<Node> next;
        WeakPtr<Node> prev;
        int value;
        
        explicit Node(int v) : value(v) {
            TestObject::instance_count++;
        }
        
        ~Node() {
            TestObject::instance_count--;
        }
    };
    
    TestObject::instance_count = 0;
    
    {
        SharedPtr<Node> node1(new Node(1));
        SharedPtr<Node> node2(new Node(2));
        
        node1->next = node2;
        node2->prev = node1;
        
        ASSERT_EQUAL(2, TestObject::instance_count);
        
        // Check that we can navigate through the links
        ASSERT_EQUAL(2, node1->next->value);
        
        SharedPtr<Node> prev = node2->prev.lock();
        ASSERT_NOT_NULL(prev.get());
        ASSERT_EQUAL(1, prev->value);
    }
    
    // Both nodes should be destroyed when shared_ptrs go out of scope
    ASSERT_EQUAL(0, TestObject::instance_count);
    return true;
}

int main() {
    TestFramework test_suite("WeakPtr Tests");
    
    test_suite.run_test("Default Constructor", test_default_constructor);
    test_suite.run_test("Constructor from SharedPtr", test_constructor_from_shared_ptr);
    test_suite.run_test("Copy Constructor", test_copy_constructor);
    test_suite.run_test("Move Constructor", test_move_constructor);
    test_suite.run_test("Copy Assignment", test_copy_assignment);
    test_suite.run_test("Assignment from SharedPtr", test_assignment_from_shared_ptr);
    test_suite.run_test("Move Assignment", test_move_assignment);
    test_suite.run_test("Expired", test_expired);
    test_suite.run_test("Lock", test_lock);
    test_suite.run_test("Reset", test_reset);
    test_suite.run_test("Cyclic References", test_cyclic_references);
    
    return 0;
}
