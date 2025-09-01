# ControlBlock Flow Diagrams

## Class Structure
```
+---------------------------+
|    ControlBlock<T>        |
+---------------------------+
| - T* ptr_                 |
| - long strong_count_      |
| - long weak_count_        |
+---------------------------+
| + ControlBlock(T* ptr)    |
| + ~ControlBlock()         |
| + increment_strong()      |
| + decrement_strong()      |
| + increment_weak()        |
| + decrement_weak()        |
| + use_count()             |
| + expired()               |
| + get()                   |
+---------------------------+
```

## Lifecycle Flow

```
+----------------+     Constructor     +----------------+
|                | -----------------> |                |
|     Start      |                    |  ControlBlock  |
|                |                    |  Created       |
+----------------+                    +----------------+
                                             |
                                             | Use
                                             v
+----------------+     Destructor     +----------------+
|                | <----------------- |                |
|  Memory Freed  |                    |  Reference     |
|                |                    |  Counting      |
+----------------+                    +----------------+
```

## Constructor Flow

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
| strong_count_=1|
| weak_count_ = 0|
|                |
+----------------+
        |
        v
+----------------+
|                |
| ControlBlock   |
| Created        |
|                |
+----------------+
```

## Reference Counting Flow

### increment_strong()
```
+----------------+
|                |
| increment_     |
| strong() called|
|                |
+----------------+
        |
        v
+----------------+
|                |
| Increment      |
| strong_count_  |
|                |
+----------------+
```

### decrement_strong()
```
+----------------+
|                |
| decrement_     |
| strong() called|
|                |
+----------------+
        |
        v
+----------------+
|                |
| Decrement      |
| strong_count_  |
|                |
+----------------+
        |
        v
+----------------+
|                |
| Is             | No
| strong_count_  |------+
| == 0?          |      |
+----------------+      |
        | Yes           |
        v               |
+----------------+      |
|                |      |
| Delete managed |      |
| object (ptr_)  |      |
|                |      |
+----------------+      |
        |               |
        v               |
+----------------+      |
|                |      |
| Set ptr_       |      |
| to nullptr     |      |
|                |      |
+----------------+      |
        |               |
        v               |
+----------------+      |
|                |      |
| Is             | No   |
| weak_count_    |------+
| == 0?          |      |
+----------------+      |
        | Yes           |
        v               |
+----------------+      |
|                |      |
| Delete this    |      |
| ControlBlock   |      |
|                |      |
+----------------+      |
                        |
                        v
                  +----------------+
                  |                |
                  | Return         |
                  |                |
                  +----------------+
```

### increment_weak()
```
+----------------+
|                |
| increment_     |
| weak() called  |
|                |
+----------------+
        |
        v
+----------------+
|                |
| Increment      |
| weak_count_    |
|                |
+----------------+
```

### decrement_weak()
```
+----------------+
|                |
| decrement_     |
| weak() called  |
|                |
+----------------+
        |
        v
+----------------+
|                |
| Decrement      |
| weak_count_    |
|                |
+----------------+
        |
        v
+----------------+
|                |
| Is weak_count_ | No
| == 0 AND       |------+
| strong_count_  |      |
| == 0?          |      |
+----------------+      |
        | Yes           |
        v               |
+----------------+      |
|                |      |
| Delete this    |      |
| ControlBlock   |      |
|                |      |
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
| Return         |
| strong_count_  |
|                |
+----------------+
```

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
| Return         |
| strong_count_  |
| == 0           |
|                |
+----------------+
```

### get()
```
+----------------+
|                |
| get() called   |
|                |
+----------------+
        |
        v
+----------------+
|                |
| Return ptr_    |
|                |
+----------------+
```

## Memory Management Flow

```
+----------------+     +----------------+     +----------------+
|                |     |                |     |                |
| SharedPtr      |     | ControlBlock   |     | Managed       |
| (Reference)    |---->| (Reference     |---->| Object        |
|                |     | Counting)      |     |                |
+----------------+     +----------------+     +----------------+
        ^                      ^
        |                      |
        |                      |
+----------------+             |
|                |             |
| WeakPtr        |-------------+
| (Non-owning)   |
|                |
+----------------+
```
