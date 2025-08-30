#ifndef UNIQUE_PTR_HPP
#define UNIQUE_PTR_HPP

#include <utility>  // For std::move and std::forward

/**
 * @brief A custom implementation of unique_ptr that mimics std::unique_ptr
 * 
 * UniquePtr implements exclusive ownership semantics. The UniquePtr owns
 * and manages the object through a pointer and disposes of it when the
 * UniquePtr goes out of scope.
 * 
 * @tparam T The type of the managed object
 */
template<typename T>
class UniquePtr {
public:
    // Default constructor - creates an empty unique pointer
    UniquePtr() noexcept : ptr_(nullptr) {}
    
    // Constructor with raw pointer
    explicit UniquePtr(T* ptr) noexcept : ptr_(ptr) {}
    
    // Destructor - automatically deletes the managed object
    ~UniquePtr() {
        reset();
    }
    
    // Delete copy constructor to enforce unique ownership
    UniquePtr(const UniquePtr&) = delete;
    
    // Delete copy assignment to enforce unique ownership
    UniquePtr& operator=(const UniquePtr&) = delete;
    
    // Move constructor - transfers ownership
    UniquePtr(UniquePtr&& other) noexcept : ptr_(other.release()) {}
    
    // Move assignment - transfers ownership
    UniquePtr& operator=(UniquePtr&& other) noexcept {
        if (this != &other) {
            reset(other.release());
        }
        return *this;
    }
    
    // Dereference operator
    T& operator*() const {
        return *ptr_;
    }
    
    // Arrow operator
    T* operator->() const {
        return ptr_;
    }
    
    // Get the raw pointer
    T* get() const noexcept {
        return ptr_;
    }
    
    // Release ownership of the pointer and return it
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
    
    // Boolean conversion operator
    explicit operator bool() const noexcept {
        return ptr_ != nullptr;
    }
    
private:
    T* ptr_;  // The raw pointer to the managed object
};

// Specialization for arrays (partial implementation)
template<typename T>
class UniquePtr<T[]> {
public:
    // Default constructor - creates an empty unique pointer
    UniquePtr() noexcept : ptr_(nullptr) {}
    
    // Constructor with raw pointer
    explicit UniquePtr(T* ptr) noexcept : ptr_(ptr) {}
    
    // Destructor - automatically deletes the managed array
    ~UniquePtr() {
        reset();
    }
    
    // Delete copy constructor to enforce unique ownership
    UniquePtr(const UniquePtr&) = delete;
    
    // Delete copy assignment to enforce unique ownership
    UniquePtr& operator=(const UniquePtr&) = delete;
    
    // Move constructor - transfers ownership
    UniquePtr(UniquePtr&& other) noexcept : ptr_(other.release()) {}
    
    // Move assignment - transfers ownership
    UniquePtr& operator=(UniquePtr&& other) noexcept {
        if (this != &other) {
            reset(other.release());
        }
        return *this;
    }
    
    // Array subscript operator
    T& operator[](size_t index) const {
        return ptr_[index];
    }
    
    // Get the raw pointer
    T* get() const noexcept {
        return ptr_;
    }
    
    // Release ownership of the pointer and return it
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
            delete[] old_ptr;
        }
    }
    
    // Boolean conversion operator
    explicit operator bool() const noexcept {
        return ptr_ != nullptr;
    }
    
private:
    T* ptr_;  // The raw pointer to the managed array
};

// Helper function to create a UniquePtr (similar to std::make_unique)
template<typename T, typename... Args>
UniquePtr<T> make_unique(Args&&... args) {
    return UniquePtr<T>(new T(std::forward<Args>(args)...));
}

// Helper function to create a UniquePtr for arrays
template<typename T>
UniquePtr<T[]> make_unique_array(size_t size) {
    return UniquePtr<T[]>(new T[size]());
}

#endif // UNIQUE_PTR_HPP
