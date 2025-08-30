#include <iostream>
#include <string>

#include "../include/unique_ptr.hpp"
#include "../include/shared_ptr.hpp"
#include "../include/weak_ptr.hpp"
#include "test_class.hpp"

// Function to demonstrate UniquePtr
void demonstrate_unique_ptr() {
    std::cout << "\n=== UniquePtr Demonstration ===\n" << std::endl;
    
    // Create a UniquePtr
    std::cout << "Creating a UniquePtr:" << std::endl;
    UniquePtr<TestObject> ptr1(new TestObject("ptr1_obj"));
    
    // Use the managed object
    std::cout << "\nUsing the managed object:" << std::endl;
    ptr1->doSomething();
    
    // Create another UniquePtr using make_unique
    std::cout << "\nCreating another UniquePtr using make_unique:" << std::endl;
    auto ptr2 = make_unique<TestObject>("ptr2_obj");
    ptr2->doSomething();
    
    // Transfer ownership using move
    std::cout << "\nTransferring ownership with move:" << std::endl;
    UniquePtr<TestObject> ptr3 = std::move(ptr1);
    
    // Check if ptr1 is now empty
    std::cout << "ptr1 is " << (ptr1.get() ? "not empty" : "empty") << std::endl;
    
    // Use ptr3 (which now owns ptr1's object)
    std::cout << "Using ptr3 (which now owns ptr1's object):" << std::endl;
    ptr3->doSomething();
    
    // Reset ptr3 with a new object
    std::cout << "\nResetting ptr3 with a new object:" << std::endl;
    ptr3.reset(new TestObject("ptr3_new_obj"));
    ptr3->doSomething();
    
    // Release ownership from ptr2 and manage it manually
    std::cout << "\nReleasing ownership from ptr2:" << std::endl;
    TestObject* raw_ptr = ptr2.release();
    std::cout << "Raw pointer is now managed manually." << std::endl;
    raw_ptr->doSomething();
    
    // Clean up the manually managed object
    std::cout << "\nCleaning up the manually managed object:" << std::endl;
    delete raw_ptr;
    
    // UniquePtr for arrays
    std::cout << "\nDemonstrating UniquePtr for arrays:" << std::endl;
    UniquePtr<int[]> int_array(new int[5]);
    for (int i = 0; i < 5; ++i) {
        int_array[i] = i * 10;
    }
    
    std::cout << "Array values: ";
    for (int i = 0; i < 5; ++i) {
        std::cout << int_array[i] << " ";
    }
    std::cout << std::endl;
    
    // ptr2 and ptr3 will be automatically destroyed at the end of the function
    std::cout << "\nLeaving function scope - automatic cleanup:" << std::endl;
}

// Function to demonstrate SharedPtr
void demonstrate_shared_ptr() {
    std::cout << "\n=== SharedPtr Demonstration ===\n" << std::endl;
    
    // Create a SharedPtr
    std::cout << "Creating a SharedPtr:" << std::endl;
    SharedPtr<TestObject> ptr1(new TestObject("shared1"));
    std::cout << "Reference count: " << ptr1.use_count() << std::endl;
    
    // Create another SharedPtr sharing ownership
    std::cout << "\nCreating another SharedPtr sharing ownership:" << std::endl;
    SharedPtr<TestObject> ptr2 = ptr1;
    std::cout << "Reference count: " << ptr1.use_count() << std::endl;
    
    // Create a SharedPtr using make_shared
    std::cout << "\nCreating a SharedPtr using make_shared:" << std::endl;
    auto ptr3 = make_shared<TestObject>("shared3");
    std::cout << "Reference count for ptr3: " << ptr3.use_count() << std::endl;
    
    // Transfer ownership using move
    std::cout << "\nTransferring ownership with move:" << std::endl;
    SharedPtr<TestObject> ptr4 = std::move(ptr3);
    std::cout << "ptr3 is " << (ptr3.get() ? "not empty" : "empty") << std::endl;
    std::cout << "Reference count for ptr4: " << ptr4.use_count() << std::endl;
    
    // Reset ptr1 to a new object
    std::cout << "\nResetting ptr1 to a new object:" << std::endl;
    ptr1.reset(new TestObject("shared1_new"));
    std::cout << "Reference count for ptr1: " << ptr1.use_count() << std::endl;
    std::cout << "Reference count for ptr2: " << ptr2.use_count() << std::endl;
    
    // Use the managed objects
    std::cout << "\nUsing the managed objects:" << std::endl;
    ptr1->doSomething();
    ptr2->doSomething();
    ptr4->doSomething();
    
    // Shared pointers will be automatically destroyed at the end of the function
    std::cout << "\nLeaving function scope - automatic cleanup:" << std::endl;
}

// Function to demonstrate WeakPtr
void demonstrate_weak_ptr() {
    std::cout << "\n=== WeakPtr Demonstration ===\n" << std::endl;
    
    // Create a SharedPtr
    std::cout << "Creating a SharedPtr:" << std::endl;
    SharedPtr<TestObject> shared(new TestObject("weak_test"));
    std::cout << "Reference count: " << shared.use_count() << std::endl;
    
    // Create a WeakPtr observing the object
    std::cout << "\nCreating a WeakPtr observing the object:" << std::endl;
    WeakPtr<TestObject> weak = shared;
    std::cout << "Reference count (unchanged): " << shared.use_count() << std::endl;
    std::cout << "Weak count via use_count(): " << weak.use_count() << std::endl;
    std::cout << "Is weak expired? " << (weak.expired() ? "Yes" : "No") << std::endl;
    
    // Use the weak pointer to access the object
    std::cout << "\nUsing the weak pointer to access the object:" << std::endl;
    if (SharedPtr<TestObject> locked = weak.lock()) {
        std::cout << "Successfully locked weak pointer." << std::endl;
        std::cout << "Reference count after lock: " << shared.use_count() << std::endl;
        locked->doSomething();
    } else {
        std::cout << "Failed to lock weak pointer - object expired." << std::endl;
    }
    
    // Reset the shared pointer to release ownership
    std::cout << "\nResetting the shared pointer to release ownership:" << std::endl;
    shared.reset();
    std::cout << "Is weak expired? " << (weak.expired() ? "Yes" : "No") << std::endl;
    
    // Try to use the weak pointer after the object is destroyed
    std::cout << "\nTrying to use the weak pointer after the object is destroyed:" << std::endl;
    if (SharedPtr<TestObject> locked = weak.lock()) {
        std::cout << "Successfully locked weak pointer." << std::endl;
        locked->doSomething();
    } else {
        std::cout << "Failed to lock weak pointer - object expired." << std::endl;
    }
    
    // Create a new shared pointer
    std::cout << "\nCreating a new shared pointer:" << std::endl;
    shared = SharedPtr<TestObject>(new TestObject("weak_test_new"));
    
    // Assign the weak pointer to the new shared pointer
    std::cout << "\nAssigning the weak pointer to the new shared pointer:" << std::endl;
    weak = shared;
    std::cout << "Is weak expired? " << (weak.expired() ? "Yes" : "No") << std::endl;
    
    // Use the weak pointer again
    std::cout << "\nUsing the weak pointer again:" << std::endl;
    if (SharedPtr<TestObject> locked = weak.lock()) {
        std::cout << "Successfully locked weak pointer." << std::endl;
        locked->doSomething();
    } else {
        std::cout << "Failed to lock weak pointer - object expired." << std::endl;
    }
    
    // Weak and shared pointers will be automatically destroyed at the end of the function
    std::cout << "\nLeaving function scope - automatic cleanup:" << std::endl;
}

// Function to demonstrate cyclic references and how WeakPtr solves the problem
void demonstrate_cyclic_references() {
    std::cout << "\n=== Cyclic References Demonstration ===\n" << std::endl;
    
    // Define classes with cyclic references
    struct Node {
        SharedPtr<Node> next;  // Strong reference to next node
        WeakPtr<Node> prev;    // Weak reference to previous node
        std::string id;
        
        explicit Node(const std::string& i) : id(i) {
            std::cout << "Node constructed: " << id << std::endl;
        }
        
        ~Node() {
            std::cout << "Node destroyed: " << id << std::endl;
        }
    };
    
    std::cout << "Creating nodes with cyclic references:" << std::endl;
    
    // Create nodes
    SharedPtr<Node> node1(new Node("Node1"));
    SharedPtr<Node> node2(new Node("Node2"));
    
    // Create cyclic references
    std::cout << "\nCreating cyclic references:" << std::endl;
    node1->next = node2;    // Strong reference from node1 to node2
    node2->prev = node1;    // Weak reference from node2 to node1
    
    std::cout << "node1 reference count: " << node1.use_count() << std::endl;
    std::cout << "node2 reference count: " << node2.use_count() << std::endl;
    
    // Access nodes through the references
    std::cout << "\nAccessing nodes through the references:" << std::endl;
    std::cout << "node1->next->id: " << node1->next->id << std::endl;
    
    if (SharedPtr<Node> prev = node2->prev.lock()) {
        std::cout << "node2->prev->id: " << prev->id << std::endl;
    }
    
    // Reset node1 to demonstrate proper cleanup
    std::cout << "\nResetting node1:" << std::endl;
    node1.reset();
    std::cout << "node2 reference count: " << node2.use_count() << std::endl;
    
    // Check if node2 can still access node1 through the weak reference
    std::cout << "\nChecking if node2 can still access node1 through the weak reference:" << std::endl;
    if (SharedPtr<Node> prev = node2->prev.lock()) {
        std::cout << "node2->prev->id: " << prev->id << std::endl;
    } else {
        std::cout << "node2's prev pointer is expired" << std::endl;
    }
    
    // Reset node2 to demonstrate proper cleanup
    std::cout << "\nResetting node2:" << std::endl;
    node2.reset();
    
    std::cout << "\nLeaving function scope - automatic cleanup:" << std::endl;
}

int main() {
    std::cout << "=== Custom Smart Pointers Demonstration ===\n" << std::endl;
    
    demonstrate_unique_ptr();
    demonstrate_shared_ptr();
    demonstrate_weak_ptr();
    demonstrate_cyclic_references();
    
    std::cout << "\nAll demonstrations completed successfully!" << std::endl;
    
    return 0;
}
