# Custom Smart Pointers Implementation

This project implements custom smart pointers in C++ that mimic the functionality of the standard library's `std::unique_ptr`, `std::shared_ptr`, and `std::weak_ptr`. The implementation is done from scratch without using the standard library equivalents to demonstrate an understanding of memory management and reference counting.

## Overview

Smart pointers are a critical part of modern C++ programming that help manage dynamically allocated memory by automating the process of memory deallocation. This project implements three types of smart pointers:

1. **UniquePtr**: Manages sole ownership of a dynamically allocated object
2. **SharedPtr**: Implements reference counting for shared ownership
3. **WeakPtr**: Observes objects managed by SharedPtr without affecting their lifetime

## Features

### UniquePtr
- Exclusive ownership model (only one UniquePtr can own the resource)
- Move semantics to transfer ownership
- Deleted copy operations to enforce unique ownership
- Automatic resource cleanup when going out of scope
- Methods: `reset()`, `release()`, `get()`
- Operators: `*`, `->`

### SharedPtr
- Shared ownership model through reference counting
- Copy operations increment the reference count
- Move operations transfer ownership without increasing the count
- Automatic resource cleanup when the last owner is destroyed
- Methods: `use_count()`, `reset()`
- Operators: `*`, `->`

### WeakPtr
- Non-owning observation of objects managed by SharedPtr
- Does not affect the reference count of the managed object
- Methods: `expired()`, `lock()`, `use_count()`
- Prevents dangling pointers

## Project Structure

```
smart_ptr_own/
├── include/
│   ├── unique_ptr.hpp     # UniquePtr implementation
│   ├── shared_ptr.hpp     # SharedPtr implementation
│   ├── weak_ptr.hpp       # WeakPtr implementation
│   └── control_block.hpp  # Reference counting mechanism
├── src/
│   └── main.cpp           # Usage examples
├── tests/
│   ├── test_unique_ptr.cpp
│   ├── test_shared_ptr.cpp
│   └── test_weak_ptr.cpp
├── CMakeLists.txt         # Build configuration
├── LICENSE                # MIT License
└── README.md              # This file
```

## Implementation Details

### Control Block
The control block is a key component for implementing SharedPtr and WeakPtr. It maintains:
- A pointer to the managed object
- A strong reference count (for SharedPtr)
- A weak reference count (for WeakPtr)

### Memory Management
- All smart pointers ensure proper resource cleanup
- No memory leaks or dangling pointers
- Exception safety is maintained

## Building and Running

### Prerequisites
- C++17 compatible compiler (GCC, Clang, MSVC)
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
./smart_ptr_example
```

### Running the Tests
```bash
./run_tests
```

## Usage Examples

### UniquePtr Example
```cpp
#include "unique_ptr.hpp"
#include <iostream>

struct MyClass {
    MyClass() { std::cout << "MyClass constructed\n"; }
    ~MyClass() { std::cout << "MyClass destroyed\n"; }
    void doSomething() { std::cout << "Doing something\n"; }
};

int main() {
    // Create a UniquePtr
    UniquePtr<MyClass> ptr(new MyClass());
    
    // Use the managed object
    ptr->doSomething();
    
    // Transfer ownership
    UniquePtr<MyClass> ptr2 = std::move(ptr);
    
    // ptr is now empty, ptr2 owns the object
    if (!ptr.get()) {
        std::cout << "ptr is empty\n";
    }
    
    // Object is automatically destroyed when ptr2 goes out of scope
    return 0;
}
```

### SharedPtr and WeakPtr Example
```cpp
#include "shared_ptr.hpp"
#include "weak_ptr.hpp"
#include <iostream>

struct MyClass {
    MyClass() { std::cout << "MyClass constructed\n"; }
    ~MyClass() { std::cout << "MyClass destroyed\n"; }
    void doSomething() { std::cout << "Doing something\n"; }
};

int main() {
    // Create a SharedPtr
    SharedPtr<MyClass> shared1(new MyClass());
    
    {
        // Create another SharedPtr sharing ownership
        SharedPtr<MyClass> shared2 = shared1;
        std::cout << "Reference count: " << shared1.use_count() << "\n"; // Outputs: 2
        
        // Create a WeakPtr observing the object
        WeakPtr<MyClass> weak = shared1;
        
        // Use the weak pointer
        if (SharedPtr<MyClass> locked = weak.lock()) {
            locked->doSomething();
        }
    } // shared2 is destroyed, but object lives on because shared1 still exists
    
    std::cout << "Reference count: " << shared1.use_count() << "\n"; // Outputs: 1
    
    // Object is destroyed when shared1 goes out of scope
    return 0;
}
```

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.
