# UniquePtr Flow Diagrams

## Class Structure
```
+---------------------------+
|       UniquePtr<T>        |
+---------------------------+
| - T* ptr_                 |
+---------------------------+
| + UniquePtr()             |
| + UniquePtr(T* ptr)       |
| + ~UniquePtr()            |
| + UniquePtr(UniquePtr&&)  |
| + operator=(UniquePtr&&)  |
| + operator*()             |
| + operator->()            |
| + get()                   |
| + release()               |
| + reset()                 |
| + operator bool()         |
+---------------------------+
```

## Lifecycle Flow

```
+----------------+     Constructor     +----------------+
|                | -----------------> |                |
|     Start      |                    |  UniquePtr     |
|                |                    |  Created       |
+----------------+                    +----------------+
                                             |
                                             | Use
                                             v
+----------------+     Destructor     +----------------+
|                | <----------------- |                |
|  Memory Freed  |                    |  Operations    |
|                |                    |  on UniquePtr  |
+----------------+                    +----------------+
```

## Constructor Flow

### Default Constructor
```
+----------------+
|                |
|     Start      |
|                |
+----------------+
        |
        v
+----------------+
|                |
| Initialize     |
| ptr_ = nullptr |
|                |
+----------------+
        |
        v
+----------------+
|                |
|   UniquePtr    |
|   Created      |
|                |
+----------------+
```

### Constructor with Pointer
```
+----------------+
|                |
|     Start      |
|                |
+----------------+
        |
        v
+----------------+
|                |
| Initialize     |
| ptr_ = ptr     |
|                |
+----------------+
        |
        v
+----------------+
|                |
|   UniquePtr    |
|   Created      |
|                |
+----------------+
```

## Move Operations Flow

### Move Constructor
```
+----------------+     +----------------+
|                |     |                |
| Source         |     | New           |
| UniquePtr      |     | UniquePtr     |
|                |     |                |
+----------------+     +----------------+
        |                      ^
        |                      |
        | Transfer Ownership   |
        +----------------------+
        |
        v
+----------------+
|                |
| Source ptr_    |
| set to nullptr |
|                |
+----------------+
```

### Move Assignment
```
+----------------+     +----------------+
|                |     |                |
| Source         |     | Target         |
| UniquePtr      |     | UniquePtr      |
|                |     |                |
+----------------+     +----------------+
        |                      ^
        |                      |
        | Transfer Ownership   |
        +----------------------+
        |                      |
        |                      |
        v                      |
+----------------+     +----------------+
|                |     |                |
| Source ptr_    |     | Delete old     |
| set to nullptr |     | Target object  |
|                |     |                |
+----------------+     +----------------+
```

## Resource Management Flow

### Reset Method
```
+----------------+
|                |
| UniquePtr      |
| with object    |
|                |
+----------------+
        |
        v
+----------------+     +----------------+
|                |     |                |
| Store old      |     | Set ptr_ to    |
| ptr_ value     |     | new pointer    |
|                |     |                |
+----------------+     +----------------+
        |                      |
        v                      |
+----------------+             |
|                |             |
| Is old ptr_    | No          |
| not nullptr?   |-------------+
|                |
+----------------+
        | Yes
        v
+----------------+
|                |
| Delete old     |
| object         |
|                |
+----------------+
```

### Release Method
```
+----------------+
|                |
| UniquePtr      |
| with object    |
|                |
+----------------+
        |
        v
+----------------+
|                |
| Store ptr_     |
| in temp var    |
|                |
+----------------+
        |
        v
+----------------+
|                |
| Set ptr_ to    |
| nullptr        |
|                |
+----------------+
        |
        v
+----------------+
|                |
| Return temp    |
| pointer        |
|                |
+----------------+
```

## Destructor Flow
```
+----------------+
|                |
| UniquePtr      |
| Destructor     |
|                |
+----------------+
        |
        v
+----------------+
|                |
| Call reset()   |
|                |
+----------------+
        |
        v
+----------------+
|                |
| Object         |
| Destroyed      |
|                |
+----------------+
```

## Array Specialization Flow
The array specialization follows a similar flow but uses `delete[]` instead of `delete` for cleanup.

## Helper Functions Flow

### make_unique
```
+----------------+
|                |
| make_unique    |
| called         |
|                |
+----------------+
        |
        v
+----------------+
|                |
| Create object  |
| with new T()   |
|                |
+----------------+
        |
        v
+----------------+
|                |
| Return         |
| UniquePtr<T>   |
|                |
+----------------+
```

### make_unique_array
```
+----------------+
|                |
| make_unique_   |
| array called   |
|                |
+----------------+
        |
        v
+----------------+
|                |
| Create array   |
| with new T[n]  |
|                |
+----------------+
        |
        v
+----------------+
|                |
| Return         |
| UniquePtr<T[]> |
|                |
+----------------+
```
