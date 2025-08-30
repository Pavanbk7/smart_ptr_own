#ifndef CONTROL_BLOCK_HPP
#define CONTROL_BLOCK_HPP

/**
 * @brief Control block for reference counting in SharedPtr and WeakPtr
 * 
 * This class manages the reference counts for SharedPtr and WeakPtr.
 * It keeps track of both strong references (SharedPtr) and weak references (WeakPtr).
 */
template<typename T>
class ControlBlock {
public:
    // Constructor takes ownership of the pointer
    explicit ControlBlock(T* ptr) 
        : ptr_(ptr), strong_count_(1), weak_count_(0) {}
    
    // Destructor doesn't delete the pointer - that's handled in decrement_strong
    ~ControlBlock() = default;
    
    // Increment the strong reference count
    void increment_strong() noexcept {
        ++strong_count_;
    }
    
    // Decrement the strong reference count and delete the object if it reaches zero
    void decrement_strong() noexcept {
        if (--strong_count_ == 0) {
            // Delete the managed object when no more SharedPtrs reference it
            delete ptr_;
            ptr_ = nullptr;
            
            // If there are no weak references either, delete the control block
            if (weak_count_ == 0) {
                delete this;
            }
        }
    }
    
    // Increment the weak reference count
    void increment_weak() noexcept {
        ++weak_count_;
    }
    
    // Decrement the weak reference count and delete the control block if needed
    void decrement_weak() noexcept {
        if (--weak_count_ == 0 && strong_count_ == 0) {
            // If there are no more references at all, delete the control block
            delete this;
        }
    }
    
    // Get the current strong reference count
    long use_count() const noexcept {
        return strong_count_;
    }
    
    // Check if the managed object is still alive
    bool expired() const noexcept {
        return strong_count_ == 0;
    }
    
    // Get the managed object pointer
    T* get() const noexcept {
        return ptr_;
    }
    
private:
    T* ptr_;              // Pointer to the managed object
    long strong_count_;   // Number of SharedPtrs (strong references)
    long weak_count_;     // Number of WeakPtrs (weak references)
};

#endif // CONTROL_BLOCK_HPP
