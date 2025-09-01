# SharedPtr Flow Diagrams

## Class Structure
```
+---------------------------+
|       SharedPtr<T>        |
+---------------------------+
| - ControlBlock<T>* cb_    |
+---------------------------+
| + SharedPtr()             |
| + SharedPtr(T* ptr)       |
| + SharedPtr(const         |
|   SharedPtr&)             |
| + SharedPtr(SharedPtr&&)  |
| + ~SharedPtr()            |
| + operator=(const         |
|   SharedPtr&)             |
| + operator=(SharedPtr&&)  |
| + operator*()             |
| + operator->()            |
| + get()                   |
| + use_count()             |
| + reset()                 |
| + operator bool()         |
+---------------------------+
```

## Lifecycle Flow

```
+----------------+     Constructor     +----------------+
|                | -----------------> |                |
|     Start      |                    |  SharedPtr     |
|                |                    |  Created       |
+----------------+                    +----------------+
                                             |
                                             | Use
                                             v
+----------------+     Destructor     +----------------+
|                | <----------------- |                |
| Decrement      |                    |  Operations    |
| Reference      |                    |  on SharedPtr  |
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
|   SharedPtr    |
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
| Is ptr         | No
| not nullptr?   |------+
|                |      |
+----------------+      |
        | Yes           |
        v               |
+----------------+      |
|                |      |
| Create new     |      |
| ControlBlock   |      |
| with ptr       |      |
|                |      |
+----------------+      |
        |               |
        v               |
+----------------+      |
|                |      |
| Set cb_ to     |      |
| new control    |      |
| block          |      |
|                |      |
+----------------+      |
        |               |
        v               v
                  +----------------+
                  |                |
                  | Set cb_ to     |
                  | nullptr        |
                  |                |
                  +----------------+
                        |
                        v
                  +----------------+
                  |                |
                  |   SharedPtr    |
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
| SharedPtr      |     | SharedPtr     |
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
| strong count   |      |
| in control blk |      |
+----------------+      |
                        |
                        v
                  +----------------+
                  |                |
                  |   SharedPtr    |
                  |   Created      |
                  |                |
                  +----------------+
```

### Move Constructor
```
+----------------+     +----------------+
|                |     |                |
| Source         |     | New           |
| SharedPtr      |     | SharedPtr     |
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
|   SharedPtr    |
|   Created      |
|                |
+----------------+
```

### Copy Assignment
```
+----------------+     +----------------+
|                |     |                |
| Source         |     | Target         |
| SharedPtr      |     | SharedPtr      |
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
        |              | not nullptr?   | | strong count   |
        |              |                | | in target cb_  |
        |              +----------------+ +----------------+
        |                      | Yes           |
        |                      v               |
        |              +----------------+      |
        |              |                |      |
        |              | Increment      |      |
        |              | strong count   |      |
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
                       | SharedPtr      |
                       |                |
                       +----------------+
```

### Move Assignment
```
+----------------+     +----------------+
|                |     |                |
| Source         |     | Target         |
| SharedPtr      |     | SharedPtr      |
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
        |              | to source cb_  | | strong count   |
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
                       | SharedPtr      |
                       |                |
                       +----------------+
```

## Resource Management Flow

### reset() Method
```
+----------------+
|                |
| SharedPtr      |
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
| strong count   |      |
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
+----------------+ +----------------+
|                | |                |
| Is new ptr     | | Return         |
| not nullptr?   | |                |
|                | |                |
+----------------+ +----------------+
        | Yes
        v
+----------------+
|                |
| Create new     |
| ControlBlock   |
| with new ptr   |
|                |
+----------------+
        |
        v
+----------------+
|                |
| Set cb_ to     |
| new control    |
| block          |
|                |
+----------------+
```

## Destructor Flow
```
+----------------+
|                |
| SharedPtr      |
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
| strong count   |      |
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

## Helper Functions Flow

### make_shared
```
+----------------+
|                |
| make_shared    |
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
| SharedPtr<T>   |
| with new object|
|                |
+----------------+
```

## Relationship with ControlBlock
```
+----------------+     +----------------+     +----------------+
|                |     |                |     |                |
| SharedPtr      |---->| ControlBlock   |---->| Managed       |
| (Reference)    |     | (Reference     |     | Object        |
|                |     | Counting)      |     |                |
+----------------+     +----------------+     +----------------+
```
