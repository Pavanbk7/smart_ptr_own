#ifndef WEAK_PTR_HPP
#define WEAK_PTR_HPP

#include "shared_ptr.hpp"

/**
 * @brief A custom implementation of weak_ptr that mimics std::weak_ptr
 * 
 * WeakPtr is a smart pointer that holds a non-owning ("weak") reference to an object 
 * that is managed by SharedPtr. It must be converted to SharedPtr to access the object.
 * 
 * @tparam T The type of the managed object
 */
template<typename T>
class WeakPtr {
public:
    // Friend declaration for SharedPtr to access private members
    friend class SharedPtr<T>;
    
    // Default constructor - creates an empty weak pointer
    WeakPtr() noexcept : control_block_(nullptr) {}
    
    // Copy constructor - increments weak reference count
    WeakPtr(const WeakPtr& other) noexcept : control_block_(other.control_block_) {
        if (control_block_) {
            control_block_->increment_weak();
        }
    }
    
    // Constructor from SharedPtr - increments weak reference count
    WeakPtr(const SharedPtr<T>& shared) noexcept : control_block_(shared.control_block_) {
        if (control_block_) {
            control_block_->increment_weak();
        }
    }
    
    // Move constructor - transfers ownership
    WeakPtr(WeakPtr&& other) noexcept : control_block_(other.control_block_) {
        other.control_block_ = nullptr;
    }
    
    // Destructor - decrements weak reference count
    ~WeakPtr() {
        if (control_block_) {
            control_block_->decrement_weak();
        }
    }
    
    // Copy assignment - increments weak reference count
    WeakPtr& operator=(const WeakPtr& other) noexcept {
        if (this != &other) {
            // Decrement the reference count of the current object
            if (control_block_) {
                control_block_->decrement_weak();
            }
            
            // Assign the new control block and increment its reference count
            control_block_ = other.control_block_;
            if (control_block_) {
                control_block_->increment_weak();
            }
        }
        return *this;
    }
    
    // Assignment from SharedPtr - increments weak reference count
    WeakPtr& operator=(const SharedPtr<T>& shared) noexcept {
        // Decrement the reference count of the current object
        if (control_block_) {
            control_block_->decrement_weak();
        }
        
        // Assign the new control block and increment its reference count
        control_block_ = shared.control_block_;
        if (control_block_) {
            control_block_->increment_weak();
        }
        
        return *this;
    }
    
    // Move assignment - transfers ownership
    WeakPtr& operator=(WeakPtr&& other) noexcept {
        if (this != &other) {
            // Decrement the reference count of the current object
            if (control_block_) {
                control_block_->decrement_weak();
            }
            
            // Transfer ownership of the control block
            control_block_ = other.control_block_;
            other.control_block_ = nullptr;
        }
        return *this;
    }
    
    // Check if the managed object is still alive
    bool expired() const noexcept {
        return !control_block_ || control_block_->expired();
    }
    
    // Get the reference count
    long use_count() const noexcept {
        return control_block_ ? control_block_->use_count() : 0;
    }
    
    // Convert to SharedPtr if the managed object is still alive
    SharedPtr<T> lock() const noexcept {
        if (expired()) {
            return SharedPtr<T>();  // Return empty SharedPtr if expired
        } else {
            // Create a SharedPtr that shares ownership
            SharedPtr<T> shared;
            shared.control_block_ = control_block_;
            shared.control_block_->increment_strong();
            return shared;
        }
    }
    
    // Reset to empty state
    void reset() noexcept {
        if (control_block_) {
            control_block_->decrement_weak();
            control_block_ = nullptr;
        }
    }
    
private:
    ControlBlock<T>* control_block_;  // Pointer to the control block
};

// Implementation of SharedPtr constructor from WeakPtr
template<typename T>
SharedPtr<T>::SharedPtr(const WeakPtr<T>& weak) {
    if (!weak.expired()) {
        control_block_ = weak.control_block_;
        control_block_->increment_strong();
    } else {
        control_block_ = nullptr;
    }
}

#endif // WEAK_PTR_HPP
