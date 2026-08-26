# Persistent Priority Queue

## Overview

This project implements a persistent priority queue in C++.

The priority queue is implemented using a **binary min-heap**. The state of the queue is persisted in a local file (`data.txt`), so the queue can be restored when the program is started again.

The implementation supports all the required operations:

* `insert`
* `extract_min`
* `extract_max`
* `peek`
* `update`
* `delete`
* `is_empty`

> Note: `delete` is a reserved keyword in C++, so the implementation uses `deleteItem()` for the delete operation.

## Project Structure

```text
persistent-priority-queue/
│
├── module.cpp
├── README.md
└── data.txt
```

`data.txt` is created automatically when the program modifies the queue.

## Data Structure

A **binary min-heap** is used as the underlying data structure.

The item with the smallest priority is always stored at the root of the heap.

For example:

```text
             1
           /   \
          3     5
         / \   / \
        7   8 9  10
```

This allows `peek()` and `extract_min()` to efficiently access the minimum-priority item.

Each item contains:

```cpp
struct Item {
    int id;
    int priority;
    string value;
};
```

The `id` uniquely identifies each item and is used by `update()` and `deleteItem()`.

## Persistence

The queue is persisted using a local text file called `data.txt`.

After every operation that changes the queue, the current state is written to the file.

When a `PriorityQueue` object is created, the constructor loads the previous state from the file.

Therefore, the queue state is preserved even after the program exits.

## Operations

### Insert

Adds a new item to the queue.

```cpp
int id = pq.insert("Task A", 5);
```

Time complexity:

```text
O(log n)
```

### Extract Minimum

Removes and returns the item with the smallest priority.

```cpp
Item item = pq.extract_min();
```

Time complexity:

```text
O(log n)
```

### Extract Maximum

Removes and returns the item with the largest priority.

Since a min-heap does not keep the maximum at a fixed position, the implementation searches the heap for the maximum priority.

Time complexity:

```text
O(n)
```

### Peek

Returns the minimum-priority item without removing it.

```cpp
Item item = pq.peek();
```

Time complexity:

```text
O(1)
```

### Update

Changes the priority of an existing item using its ID.

```cpp
pq.update(id, 2);
```

The heap is adjusted after the priority changes.

Time complexity:

```text
O(n) + O(log n)
```

The `O(n)` part is used to find the item by ID.

### Delete

Removes an item using its ID.

```cpp
pq.deleteItem(id);
```

Time complexity:

```text
O(n) + O(log n)
```

The `O(n)` part is used to find the item by ID.

### Is Empty

Checks whether the queue contains any items.

```cpp
pq.is_empty();
```

Time complexity:

```text
O(1)
```

## Complexity Summary

| Operation     | Time Complexity |
| ------------- | --------------- |
| `insert`      | O(log n)        |
| `extract_min` | O(log n)        |
| `extract_max` | O(n)            |
| `peek`        | O(1)            |
| `update`      | O(n + log n)    |
| `deleteItem`  | O(n + log n)    |
| `is_empty`    | O(1)            |

Persistence requires writing the current queue to disk after modifying operations.

## How to Compile

A C++17-compatible compiler is required.

### Linux / macOS

```bash
g++ -std=c++17 -O2 -Wall -Wextra module.cpp -o priority_queue
```

Run:

```bash
./priority_queue
```

### Windows with MinGW

```bash
g++ -std=c++17 -O2 -Wall -Wextra module.cpp -o priority_queue.exe
```

Run:

```bash
priority_queue.exe
```

## Example

The program demonstrates the required operations:

```text
INSERT
PEEK
UPDATE
EXTRACT MIN
EXTRACT MAX
DELETE
IS EMPTY
```

Example items:

```text
Task A -> Priority 5
Task B -> Priority 2
Task C -> Priority 8
Task D -> Priority 1
```

After updating Task A to priority `0`, Task A becomes the minimum-priority item.

## Real-World Use Cases

Priority queues are useful whenever tasks need to be processed according to priority rather than simply in the order they arrive.

Some common examples are:

1. **Operating Systems**

   * Scheduling processes according to priority.

2. **Network Routers**

   * Processing important network packets before lower-priority packets.

3. **Job Scheduling**

   * Processing urgent jobs before normal jobs.

4. **Dijkstra's Algorithm**

   * Selecting the next vertex with the smallest known distance.

5. **A* Search**

   * Selecting the node with the best estimated cost.

6. **Event-driven Systems**

   * Processing events according to their scheduled time or priority.

## Design Choice

A binary min-heap was chosen because it provides efficient insertion and minimum extraction while being relatively simple to implement.

File-based persistence was chosen instead of PostgreSQL because the assignment allows either approach and file storage keeps the implementation lightweight and self-contained.
