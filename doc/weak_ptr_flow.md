# WeakPtr Flow Diagrams

## Class Structure
```
+---------------------------+
|       WeakPtr<T>          |
+---------------------------+
| - ControlBlock<T>* cb_    |
+---------------------------+
| + WeakPtr()               |
| + WeakPtr(const           |
|   SharedPtr<T>&)          |
| + WeakPtr(const WeakPtr&) |
| + WeakPtr(WeakPtr&&)      |
| + ~WeakPtr()              |
| + operator=(const         |
|   WeakPtr&)               |
| + operator=(WeakPtr&&)    |
| + operator=(const         |
|   SharedPtr<T>&)          |
| + expired()               |
| + use_count()             |
| + reset()                 |
| + lock()                  |
+---------------------------+
```

## Lifecycle Flow

```
+----------------+     Constructor     +----------------+
|                | -----------------> |                |
|     Start      |                    |  WeakPtr       |
|                |                    |  Created       |
+----------------+                    +----------------+
                                             |
                                             | Use
                                             v
+----------------+     Destructor     +----------------+
|                | <----------------- |                |
| Decrement      |                    |  Operations    |
| Weak Reference |                    |  on WeakPtr    |
| Count          |                    |                |
+----------------+                    +----------------+
        |
        v
+----------------+
|                |
| Control Block  |
| Manages        |
| Cleanup        |
|                |
+----------------+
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
| cb_ = nullptr  |
|                |
+----------------+
        |
        v
+----------------+
|                |
|   WeakPtr      |
|   Created      |
|                |
+----------------+
```

### Constructor from SharedPtr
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
| Set cb_ to     |
| shared.cb_     |
|                |
+----------------+
        |
        v
+----------------+
|                |
| Is cb_         | No
| not nullptr?   |------+
|                |      |
+----------------+      |
        | Yes           |
        v               |
+----------------+      |
|                |      |
| Increment      |      |
| weak count     |      |
| in control blk |      |
+----------------+      |
                        |
                        v
                  +----------------+
                  |                |
                  |   WeakPtr      |
                  |   Created      |
                  |                |
                  +----------------+
```

## Copy and Move Operations Flow

### Copy Constructor
```
+----------------+     +----------------+
|                |     |                |
| Source         |     | New           |
| WeakPtr        |     | WeakPtr       |
|                |     |                |
+----------------+     +----------------+
        |                      ^
        | Copy cb_ pointer     |
        +----------------------+
        |
        v
+----------------+
|                |
| Is cb_         | No
| not nullptr?   |------+
|                |      |
+----------------+      |
        | Yes           |
        v               |
+----------------+      |
|                |      |
| Increment      |      |
| weak count     |      |
| in control blk |      |
+----------------+      |
                        |
                        v
                  +----------------+
                  |                |
                  |   WeakPtr      |
                  |   Created      |
                  |                |
                  +----------------+
```

### Move Constructor
```
+----------------+     +----------------+
|                |     |                |
| Source         |     | New           |
| WeakPtr        |     | WeakPtr       |
|                |     |                |
+----------------+     +----------------+
        |                      ^
        | Transfer cb_ pointer |
        +----------------------+
        |
        v
+----------------+
|                |
| Set source     |
| cb_ to nullptr |
|                |
+----------------+
        |
        v
+----------------+
|                |
|   WeakPtr      |
|   Created      |
|                |
+----------------+
```

### Copy Assignment
```
+----------------+     +----------------+
|                |     |                |
| Source         |     | Target         |
| WeakPtr        |     | WeakPtr        |
|                |     |                |
+----------------+     +----------------+
        |                      ^
        |                      |
        |                      |
        |                      |
        |                      |
        |                      v
        |              +----------------+
        |              |                |
        |              | Is target cb_  | Yes
        |              | not nullptr?   |------+
        |              |                |      |
        |              +----------------+      |
        |                      | No            |
        |                      |               |
        |                      |               |
        |                      v               v
        |              +----------------+ +----------------+
        |              |                | |                |
        |              | Is source cb_  | | Decrement      |
        |              | not nullptr?   | | weak count     |
        |              |                | | in target cb_  |
        |              +----------------+ +----------------+
        |                      | Yes           |
        |                      v               |
        |              +----------------+      |
        |              |                |      |
        |              | Increment      |      |
        |              | weak count     |      |
        |              | in source cb_  |      |
        |              +----------------+      |
        |                      |               |
        |                      v               |
        |              +----------------+      |
        |              |                |      |
        |              | Set target cb_ |<-----+
        +------------->| to source cb_  |
                       |                |
                       +----------------+
                              |
                              v
                       +----------------+
                       |                |
                       | Return target  |
                       | WeakPtr        |
                       |                |
                       +----------------+
```

### Move Assignment
```
+----------------+     +----------------+
|                |     |                |
| Source         |     | Target         |
| WeakPtr        |     | WeakPtr        |
|                |     |                |
+----------------+     +----------------+
        |                      ^
        |                      |
        |                      |
        |                      |
        |                      |
        |                      v
        |              +----------------+
        |              |                |
        |              | Is target cb_  | Yes
        |              | not nullptr?   |------+
        |              |                |      |
        |              +----------------+      |
        |                      | No            |
        |                      |               |
        |                      |               |
        |                      v               v
        |              +----------------+ +----------------+
        |              |                | |                |
        |              | Set target cb_ | | Decrement      |
        |              | to source cb_  | | weak count     |
        |              |                | | in target cb_  |
        |              +----------------+ +----------------+
        |                      |               |
        |                      v               |
        |              +----------------+      |
        |              |                |      |
        |              | Set source cb_ |      |
        |              | to nullptr     |      |
        |              |                |      |
        |              +----------------+      |
        |                      |               |
        |                      v               |
        |              +----------------+      |
        |              |                |      |
        |              | Set target cb_ |<-----+
        +------------->| to source cb_  |
                       |                |
                       +----------------+
                              |
                              v
                       +----------------+
                       |                |
                       | Return target  |
                       | WeakPtr        |
                       |                |
                       +----------------+
```

### Assignment from SharedPtr
```
+----------------+     +----------------+
|                |     |                |
| SharedPtr      |     | WeakPtr        |
| Source         |     | Target         |
|                |     |                |
+----------------+     +----------------+
        |                      ^
        |                      |
        |                      |
        |                      |
        |                      |
        |                      v
        |              +----------------+
        |              |                |
        |              | Is target cb_  | Yes
        |              | not nullptr?   |------+
        |              |                |      |
        |              +----------------+      |
        |                      | No            |
        |                      |               |
        |                      |               |
        |                      v               v
        |              +----------------+ +----------------+
        |              |                | |                |
        |              | Is source cb_  | | Decrement      |
        |              | not nullptr?   | | weak count     |
        |              |                | | in target cb_  |
        |              +----------------+ +----------------+
        |                      | Yes           |
        |                      v               |
        |              +----------------+      |
        |              |                |      |
        |              | Increment      |      |
        |              | weak count     |      |
        |              | in source cb_  |      |
        |              +----------------+      |
        |                      |               |
        |                      v               |
        |              +----------------+      |
        |              |                |      |
        |              | Set target cb_ |<-----+
        +------------->| to source cb_  |
                       |                |
                       +----------------+
                              |
                              v
                       +----------------+
                       |                |
                       | Return target  |
                       | WeakPtr        |
                       |                |
                       +----------------+
```

## Resource Management Flow

### reset() Method
```
+----------------+
|                |
| WeakPtr        |
| with object    |
|                |
+----------------+
        |
        v
+----------------+
|                |
| Is cb_         | No
| not nullptr?   |------+
|                |      |
+----------------+      |
        | Yes           |
        v               |
+----------------+      |
|                |      |
| Decrement      |      |
| weak count     |      |
| in control blk |      |
+----------------+      |
        |               |
        v               |
+----------------+      |
|                |      |
| Set cb_        |      |
| to nullptr     |      |
|                |      |
+----------------+      |
        |               |
        v               v
                  +----------------+
                  |                |
                  | Return         |
                  |                |
                  +----------------+
```

## Destructor Flow
```
+----------------+
|                |
| WeakPtr        |
| Destructor     |
|                |
+----------------+
        |
        v
+----------------+
|                |
| Is cb_         | No
| not nullptr?   |------+
|                |      |
+----------------+      |
        | Yes           |
        v               |
+----------------+      |
|                |      |
| Decrement      |      |
| weak count     |      |
| in control blk |      |
+----------------+      |
                        |
                        v
                  +----------------+
                  |                |
                  | Return         |
                  |                |
                  +----------------+
```

## Utility Methods Flow

### expired()
```
+----------------+
|                |
| expired()      |
| called         |
|                |
+----------------+
        |
        v
+----------------+
|                |
| Is cb_         | No
| nullptr?       |------+
|                |      |
+----------------+      |
        | No            |
        v               v
+----------------+ +----------------+
|                | |                |
| Return         | | Return true    |
| cb_->expired() | | (is expired)   |
|                | |                |
+----------------+ +----------------+
```

### use_count()
```
+----------------+
|                |
| use_count()    |
| called         |
|                |
+----------------+
        |
        v
+----------------+
|                |
| Is cb_         | No
| nullptr?       |------+
|                |      |
+----------------+      |
        | No            |
        v               v
+----------------+ +----------------+
|                | |                |
| Return         | | Return 0       |
| cb_->use_count()| |                |
|                | |                |
+----------------+ +----------------+
```

### lock()
```
+----------------+
|                |
| lock() called  |
|                |
+----------------+
        |
        v
+----------------+
|                |
| Is expired()?  | Yes
|                |------+
+----------------+      |
        | No            |
        v               v
+----------------+ +----------------+
|                | |                |
| Create new     | | Return empty   |
| SharedPtr      | | SharedPtr      |
|                | |                |
+----------------+ +----------------+
        |
        v
+----------------+
|                |
| Set new        |
| SharedPtr's cb_|
| to this cb_    |
|                |
+----------------+
        |
        v
+----------------+
|                |
| Increment      |
| strong count   |
| in control blk |
|                |
+----------------+
        |
        v
+----------------+
|                |
| Return new     |
| SharedPtr      |
|                |
+----------------+
```

## Relationship with SharedPtr and ControlBlock
```
+----------------+     +----------------+     +----------------+
|                |     |                |     |                |
| SharedPtr      |---->| ControlBlock   |---->| Managed       |
| (Strong Ref)   |     | (Reference     |     | Object        |
|                |     | Counting)      |     |                |
+----------------+     +----------------+     +----------------+
                              ^
                              |
                              |
                       +----------------+
                       |                |
                       | WeakPtr        |
                       | (Weak Ref)     |
                       |                |
                       +----------------+
```

## Cyclic Reference Solution Flow
```
+----------------+     +----------------+
|                |     |                |
| Object A       |     | Object B       |
| with SharedPtr |     | with SharedPtr |
| to B           |     | to A           |
+----------------+     +----------------+
        |                      |
        | Strong Reference     | Weak Reference
        v                      v
+----------------+     +----------------+
|                |     |                |
| Object B       |     | Object A       |
|                |     |                |
+----------------+     +----------------+

When Object A is destroyed:
+----------------+
|                |
| Object A       | X (Destroyed)
| with SharedPtr |
| to B           |
+----------------+
        |
        | Strong Reference removed
        v
+----------------+
|                |
| Object B       | (Can be cleaned up)
|                |
+----------------+
        |
        | Weak Reference (expired)
        v
+----------------+
|                |
| Object A       | X (Already destroyed)
|                |
+----------------+
```
