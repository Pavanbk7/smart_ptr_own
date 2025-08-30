# Custom Smart Pointers Project Documentation

This project implements custom smart pointers in C++ that mimic the functionality of the standard library's `std::unique_ptr`, `std::shared_ptr`, and `std::weak_ptr`. The implementation is done from scratch to demonstrate memory management and reference counting concepts.

## Project Structure

```
smart_ptr_own/
├── include/                 # Header files for smart pointer implementations
│   ├── unique_ptr.hpp       # UniquePtr implementation
│   ├── shared_ptr.hpp       # SharedPtr implementation
│   ├── weak_ptr.hpp         # WeakPtr implementation
│   └── control_block.hpp    # Reference counting mechanism
├── src/                     # Source files
│   ├── main.cpp             # Demonstration examples
│   └── test_class.hpp       # Test class for demonstrations
├── tests/                   # Unit tests
│   ├── test_framework.hpp   # Simple testing framework
│   ├── test_unique_ptr.cpp  # Tests for UniquePtr
│   ├── test_shared_ptr.cpp  # Tests for SharedPtr
│   └── test_weak_ptr.cpp    # Tests for WeakPtr
├── doc/                     # Documentation
│   └── doc.md               # This detailed documentation
├── build/                   # Build directory (generated)
├── CMakeLists.txt           # CMake build configuration
├── LICENSE                  # MIT License
└── README.md                # Project documentation
```

## File Descriptions

### Header Files (include/)

#### `unique_ptr.hpp`
- **Purpose**: Implements a smart pointer with exclusive ownership semantics
- **Key Features**:
  - Manages sole ownership of a dynamically allocated object
  - Deleted copy constructor and copy assignment to enforce unique ownership
  - Move constructor and move assignment to transfer ownership
  - Provides `operator*` and `operator->` for accessing the managed object
  - Implements `reset()`, `release()`, and `get()` methods
  - Includes array specialization for managing arrays
  - Provides helper functions `make_unique()` and `make_unique_array()`

#### `control_block.hpp`
- **Purpose**: Implements the reference counting mechanism for SharedPtr and WeakPtr
- **Key Features**:
  - Maintains both strong reference count (for SharedPtr) and weak reference count (for WeakPtr)
  - Handles object deletion when the strong reference count reaches zero
  - Handles control block deletion when both strong and weak reference counts reach zero
  - Provides methods for incrementing and decrementing reference counts
  - Provides utility methods like `use_count()` and `expired()`

#### `shared_ptr.hpp`
- **Purpose**: Implements a smart pointer with shared ownership semantics
- **Key Features**:
  - Uses the control block for reference counting
  - Copy constructor and copy assignment increment the reference count
  - Move constructor and move assignment transfer ownership without increasing the count
  - Provides `use_count()` method to check the number of owners
  - Provides `operator*` and `operator->` for accessing the managed object
  - Implements `reset()` method for replacing the managed object
  - Provides helper function `make_shared()`
  - Friend relationship with WeakPtr for access to the control block

#### `weak_ptr.hpp`
- **Purpose**: Implements a non-owning smart pointer that works with SharedPtr
- **Key Features**:
  - Observes objects managed by SharedPtr without affecting their lifetime
  - Supports construction from a SharedPtr
  - Implements `expired()` to check if the managed object is still alive
  - Provides `lock()` function that returns a SharedPtr if the object is still valid
  - Manages weak reference count in the control block
  - Friend relationship with SharedPtr for access to the control block

### Source Files (src/)

#### `test_class.hpp`
- **Purpose**: Provides a test class for demonstrating smart pointer behavior
- **Key Features**:
  - Prints messages on construction and destruction
  - Tracks instance count to verify proper cleanup
  - Provides methods to demonstrate pointer usage

#### `main.cpp`
- **Purpose**: Demonstrates the usage of all smart pointer implementations
- **Key Features**:
  - Separate demonstration functions for each smart pointer type
  - Shows proper construction, destruction, and ownership transfer
  - Demonstrates reference counting behavior
  - Illustrates how WeakPtr solves cyclic reference problems
  - Comprehensive examples of all smart pointer features

### Test Files (tests/)

#### `test_framework.hpp`
- **Purpose**: Implements a simple testing framework
- **Key Features**:
  - Runs test cases and reports results
  - Provides assertion macros for test conditions
  - Tracks test statistics (tests run, passed, failed)
  - Handles exceptions in test cases

#### `test_unique_ptr.cpp`
- **Purpose**: Tests the UniquePtr implementation
- **Key Features**:
  - Tests default constructor, constructor with pointer
  - Tests move constructor and move assignment
  - Tests reset and release methods
  - Tests dereference operators and boolean conversion
  - Tests array specialization
  - Tests helper functions

#### `test_shared_ptr.cpp`
- **Purpose**: Tests the SharedPtr implementation
- **Key Features**:
  - Tests default constructor, constructor with pointer
  - Tests copy constructor and copy assignment
  - Tests move constructor and move assignment
  - Tests reset method and reference counting
  - Tests dereference operators and boolean conversion
  - Tests helper functions
  - Tests multiple shared pointers sharing ownership

#### `test_weak_ptr.cpp`
- **Purpose**: Tests the WeakPtr implementation
- **Key Features**:
  - Tests default constructor, constructor from SharedPtr
  - Tests copy constructor and copy assignment
  - Tests move constructor and move assignment
  - Tests expired and lock methods
  - Tests reset method
  - Tests cyclic references solution

### Build System

#### `CMakeLists.txt`
- **Purpose**: Configures the build process
- **Key Features**:
  - Sets C++17 as the required standard
  - Defines targets for the main executable and unit tests
  - Configures output directories
  - Sets compiler options for different platforms
  - Creates a custom target to run all tests

### Documentation

#### `README.md`
- **Purpose**: Provides an overview of the project
- **Key Features**:
  - Describes the project purpose and features
  - Explains the project structure
  - Provides implementation details
  - Includes build and usage instructions
  - Contains code examples

#### `LICENSE`
- **Purpose**: Specifies the terms under which the code can be used
- **Key Features**:
  - MIT License allowing free use, modification, and distribution

## Key Concepts

### Memory Management
The project demonstrates several key memory management concepts:

1. **RAII (Resource Acquisition Is Initialization)**: Resources are acquired during object construction and released during destruction.

2. **Ownership Semantics**:
   - Exclusive ownership (UniquePtr)
   - Shared ownership (SharedPtr)
   - Non-owning observation (WeakPtr)

3. **Reference Counting**: Tracking the number of owners to determine when to delete the managed object.

4. **Move Semantics**: Efficiently transferring ownership without unnecessary copying.

5. **Cyclic References**: Using weak pointers to break reference cycles that would otherwise cause memory leaks.

### Thread Safety
This implementation is designed for single-threaded use. In a multi-threaded environment, atomic operations would be needed for the reference counts.

## Implementation Details

### UniquePtr Implementation
The `UniquePtr` class template manages a single object through a pointer that it owns. Key aspects of the implementation include:

```cpp
template<typename T>
class UniquePtr {
private:
    T* ptr_;  // The raw pointer to the managed object

public:
    // Default constructor creates an empty unique pointer
    UniquePtr() noexcept : ptr_(nullptr) {}
    
    // Constructor with raw pointer takes ownership
    explicit UniquePtr(T* ptr) noexcept : ptr_(ptr) {}
    
    // Destructor automatically deletes the managed object
    ~UniquePtr() {
        reset();
    }
    
    // Delete copy constructor and assignment to enforce unique ownership
    UniquePtr(const UniquePtr&) = delete;
    UniquePtr& operator=(const UniquePtr&) = delete;
    
    // Move constructor transfers ownership
    UniquePtr(UniquePtr&& other) noexcept : ptr_(other.release()) {}
    
    // Move assignment transfers ownership
    UniquePtr& operator=(UniquePtr&& other) noexcept {
        if (this != &other) {
            reset(other.release());
        }
        return *this;
    }
    
    // Access methods
    T& operator*() const { return *ptr_; }
    T* operator->() const { return ptr_; }
    T* get() const noexcept { return ptr_; }
    
    // Release ownership and return the pointer
    T* release() noexcept {
        T* tmp = ptr_;
        ptr_ = nullptr;
        return tmp;
    }
    
    // Reset with a new pointer (deletes the old one)
    void reset(T* ptr = nullptr) noexcept {
        T* old_ptr = ptr_;
        ptr_ = ptr;
        if (old_ptr) {
            delete old_ptr;
        }
    }
};
```

### Control Block Implementation
The `ControlBlock` class manages reference counts for both `SharedPtr` and `WeakPtr`:

```cpp
template<typename T>
class ControlBlock {
private:
    T* ptr_;              // Pointer to the managed object
    long strong_count_;   // Number of SharedPtrs (strong references)
    long weak_count_;     // Number of WeakPtrs (weak references)

public:
    // Constructor takes ownership of the pointer
    explicit ControlBlock(T* ptr) 
        : ptr_(ptr), strong_count_(1), weak_count_(0) {}
    
    // Reference count management
    void increment_strong() noexcept { ++strong_count_; }
    void increment_weak() noexcept { ++weak_count_; }
    
    void decrement_strong() noexcept {
        if (--strong_count_ == 0) {
            delete ptr_;
            ptr_ = nullptr;
            
            if (weak_count_ == 0) {
                delete this;
            }
        }
    }
    
    void decrement_weak() noexcept {
        if (--weak_count_ == 0 && strong_count_ == 0) {
            delete this;
        }
    }
    
    // Utility methods
    long use_count() const noexcept { return strong_count_; }
    bool expired() const noexcept { return strong_count_ == 0; }
    T* get() const noexcept { return ptr_; }
};
```

### SharedPtr Implementation
The `SharedPtr` class template implements shared ownership through reference counting:

```cpp
template<typename T>
class SharedPtr {
private:
    ControlBlock<T>* control_block_;  // Pointer to the control block

public:
    // Default constructor creates an empty shared pointer
    SharedPtr() noexcept : control_block_(nullptr) {}
    
    // Constructor with raw pointer creates a control block
    explicit SharedPtr(T* ptr) {
        if (ptr) {
            control_block_ = new ControlBlock<T>(ptr);
        } else {
            control_block_ = nullptr;
        }
    }
    
    // Copy constructor increments reference count
    SharedPtr(const SharedPtr& other) noexcept : control_block_(other.control_block_) {
        if (control_block_) {
            control_block_->increment_strong();
        }
    }
    
    // Move constructor transfers ownership
    SharedPtr(SharedPtr&& other) noexcept : control_block_(other.control_block_) {
        other.control_block_ = nullptr;
    }
    
    // Destructor decrements reference count
    ~SharedPtr() {
        if (control_block_) {
            control_block_->decrement_strong();
        }
    }
    
    // Copy assignment increments reference count
    SharedPtr& operator=(const SharedPtr& other) noexcept {
        if (this != &other) {
            if (control_block_) {
                control_block_->decrement_strong();
            }
            
            control_block_ = other.control_block_;
            if (control_block_) {
                control_block_->increment_strong();
            }
        }
        return *this;
    }
    
    // Access methods
    T& operator*() const { return *get(); }
    T* operator->() const { return get(); }
    T* get() const noexcept { return control_block_ ? control_block_->get() : nullptr; }
    
    // Reference count
    long use_count() const noexcept { return control_block_ ? control_block_->use_count() : 0; }
};
```

### WeakPtr Implementation
The `WeakPtr` class template provides non-owning observation of objects managed by `SharedPtr`:

```cpp
template<typename T>
class WeakPtr {
private:
    ControlBlock<T>* control_block_;  // Pointer to the control block

public:
    // Default constructor creates an empty weak pointer
    WeakPtr() noexcept : control_block_(nullptr) {}
    
    // Constructor from SharedPtr
    WeakPtr(const SharedPtr<T>& shared) noexcept : control_block_(shared.control_block_) {
        if (control_block_) {
            control_block_->increment_weak();
        }
    }
    
    // Destructor decrements weak reference count
    ~WeakPtr() {
        if (control_block_) {
            control_block_->decrement_weak();
        }
    }
    
    // Check if the managed object is still alive
    bool expired() const noexcept { return !control_block_ || control_block_->expired(); }
    
    // Get the reference count
    long use_count() const noexcept { return control_block_ ? control_block_->use_count() : 0; }
    
    // Convert to SharedPtr if the managed object is still alive
    SharedPtr<T> lock() const noexcept {
        if (expired()) {
            return SharedPtr<T>();
        } else {
            SharedPtr<T> shared;
            shared.control_block_ = control_block_;
            shared.control_block_->increment_strong();
            return shared;
        }
    }
};
```

## Usage Examples

### UniquePtr
```cpp
// Create a UniquePtr
UniquePtr<MyClass> ptr1(new MyClass());

// Use the managed object
ptr1->doSomething();

// Transfer ownership
UniquePtr<MyClass> ptr2 = std::move(ptr1);
// ptr1 is now empty
```

### SharedPtr
```cpp
// Create a SharedPtr
SharedPtr<MyClass> ptr1(new MyClass());

// Share ownership
SharedPtr<MyClass> ptr2 = ptr1;

// Check reference count
std::cout << "Reference count: " << ptr1.use_count() << std::endl; // Outputs: 2
```

### WeakPtr
```cpp
// Create a SharedPtr
SharedPtr<MyClass> shared(new MyClass());

// Create a WeakPtr observing the object
WeakPtr<MyClass> weak = shared;

// Use the weak pointer
if (SharedPtr<MyClass> locked = weak.lock()) {
    locked->doSomething();
}

// When shared is reset, weak becomes expired
shared.reset();
if (weak.expired()) {
    std::cout << "Object no longer exists" << std::endl;
}
```

### Solving Cyclic References
```cpp
struct Node {
    SharedPtr<Node> next;  // Strong reference to next node
    WeakPtr<Node> prev;    // Weak reference to previous node
};

// Create nodes
SharedPtr<Node> node1(new Node());
SharedPtr<Node> node2(new Node());

// Create cyclic references without memory leak
node1->next = node2;    // Strong reference from node1 to node2
node2->prev = node1;    // Weak reference from node2 to node1
```

## Building and Running

### Prerequisites
- C++17 compatible compiler
- CMake 3.10 or higher

### Build Instructions
```bash
mkdir build
cd build
cmake ..
cmake --build .
```

### Running the Examples
```bash
./bin/smart_ptr_example
```

### Running the Tests
```bash
./bin/test_unique_ptr
./bin/test_shared_ptr
./bin/test_weak_ptr
```

Or run all tests at once:
```bash
cmake --build . --target run_tests
```

## Conclusion

This project provides a comprehensive implementation of custom smart pointers that mimic the standard library's functionality. It demonstrates important C++ concepts like RAII, ownership semantics, and reference counting. The code is well-documented and includes extensive tests and examples to help understand how smart pointers work under the hood.

The implementation follows modern C++ practices and provides a solid foundation for understanding memory management in C++. By studying this project, developers can gain insights into how the standard library's smart pointers are implemented and how they can be used effectively in their own code.
