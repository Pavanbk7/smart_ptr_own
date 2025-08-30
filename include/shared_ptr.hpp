#ifndef SHARED_PTR_HPP
#define SHARED_PTR_HPP

#include "control_block.hpp"
#include <utility>  // For std::move and std::forward

// Forward declaration for WeakPtr
template<typename T> class WeakPtr;

/**
 * @brief A custom implementation of shared_ptr that mimics std::shared_ptr
 * 
 * SharedPtr implements shared ownership semantics. Multiple SharedPtr instances
 * can own the same object, and the object is destroyed when the last SharedPtr
 * owning it is destroyed or reset.
 * 
 * @tparam T The type of the managed object
 */
template<typename T>
class SharedPtr {
public:
    // Friend declaration for WeakPtr to access private members
    friend class WeakPtr<T>;
    
    // Default constructor - creates an empty shared pointer
    SharedPtr() noexcept : control_block_(nullptr) {}
    
    // Constructor with raw pointer
    explicit SharedPtr(T* ptr) {
        if (ptr) {
            control_block_ = new ControlBlock<T>(ptr);
        } else {
            control_block_ = nullptr;
        }
    }
    
    // Copy constructor - increments reference count
    SharedPtr(const SharedPtr& other) noexcept : control_block_(other.control_block_) {
        if (control_block_) {
            control_block_->increment_strong();
        }
    }
    
    // Move constructor - transfers ownership
    SharedPtr(SharedPtr&& other) noexcept : control_block_(other.control_block_) {
        other.control_block_ = nullptr;
    }
    
    // Constructor from WeakPtr (implemented after WeakPtr is defined)
    explicit SharedPtr(const WeakPtr<T>& weak);
    
    // Destructor - decrements reference count
    ~SharedPtr() {
        if (control_block_) {
            control_block_->decrement_strong();
        }
    }
    
    // Copy assignment - increments reference count
    SharedPtr& operator=(const SharedPtr& other) noexcept {
        if (this != &other) {
            // Decrement the reference count of the current object
            if (control_block_) {
                control_block_->decrement_strong();
            }
            
            // Assign the new control block and increment its reference count
            control_block_ = other.control_block_;
            if (control_block_) {
                control_block_->increment_strong();
            }
        }
        return *this;
    }
    
    // Move assignment - transfers ownership
    SharedPtr& operator=(SharedPtr&& other) noexcept {
        if (this != &other) {
            // Decrement the reference count of the current object
            if (control_block_) {
                control_block_->decrement_strong();
            }
            
            // Transfer ownership of the control block
            control_block_ = other.control_block_;
            other.control_block_ = nullptr;
        }
        return *this;
    }
    
    // Dereference operator
    T& operator*() const {
        return *get();
    }
    
    // Arrow operator
    T* operator->() const {
        return get();
    }
    
    // Get the raw pointer
    T* get() const noexcept {
        return control_block_ ? control_block_->get() : nullptr;
    }
    
    // Reset with a new pointer
    void reset(T* ptr = nullptr) {
        SharedPtr<T> temp(ptr);
        *this = std::move(temp);
    }
    
    // Get the reference count
    long use_count() const noexcept {
        return control_block_ ? control_block_->use_count() : 0;
    }
    
    // Boolean conversion operator
    explicit operator bool() const noexcept {
        return control_block_ && control_block_->get();
    }
    
private:
    ControlBlock<T>* control_block_;  // Pointer to the control block
};

// Helper function to create a SharedPtr (similar to std::make_shared)
template<typename T, typename... Args>
SharedPtr<T> make_shared(Args&&... args) {
    return SharedPtr<T>(new T(std::forward<Args>(args)...));
}

#endif // SHARED_PTR_HPP
