# Device Maintenance Scheduler

**Course:** CS212 – Data Structures
**Project:** Device Maintenance Scheduler
**Language:** C++
**Source file:** `src.cpp`

## Overview

Device Maintenance Scheduler is a console-based C++ application for managing maintenance work on a set of devices. Each device is identified by a unique numeric asset ID and carries its type, reported issue, current status and priority.

The program keeps the devices in a binary search tree ordered by asset ID, the devices waiting for service in a circular queue, the completed services in a stack, and the maintenance plans in a singly linked list. A single flat menu gives access to all operations, and the user chooses an option number on every iteration.

## Main Features

- Add a new device with its type, issue and priority.
- Delete a device by asset ID, together with every maintenance plan that belongs to it.
- Search for a device by asset ID.
- Display all devices in ascending asset ID order using BST inorder traversal.
- Add a device to the maintenance queue.
- View the devices currently waiting for service.
- Process the next waiting device and record it as completed.
- View the completed maintenance log, newest first.
- Undo the last completed service and return the device to the waiting queue.
- Add, delete, search and display maintenance plans.
- Display devices sorted by priority from High to Low using bubble sort.
- Display the BST in both inorder and preorder.

## Data Structures

| Data Structure | Implementation | Purpose |
|---|---|---|
| Stack | Fixed array `stack[100]` with `top` and `n` | Stores completed device IDs in LIFO order and supports undo. |
| Circular Queue | Fixed array `queueArr[100]` with `front` and `rear` and modulo arithmetic | Stores devices waiting for service in FIFO order. |
| Singly Linked List | `node` structures with `planId`, `assetId`, `details` and `next`, starting at `head` | Stores maintenance plans and removes every plan of a deleted device. |
| Binary Search Tree | `Node` structures with `data`, `type`, `issue`, `status`, `priority`, `left` and `right`, starting at `root` | Indexes devices by asset ID for search, insertion, deletion and ordered traversal. |
| Bubble Sort | Parallel arrays `ids[]` and `priorities[]` filled from the tree | Orders devices by priority for display. |

## Menu Options

1. Add New Device
2. Delete Device
3. Search Device
4. Display All Devices
5. Add Device to Maintenance Queue
6. View Waiting Devices
7. Process Next Device
8. View Completed Maintenance
9. Undo Last Completed Maintenance
10. Add Maintenance Plan
11. Delete Maintenance Plan
12. Search Maintenance Plan
13. Display All Maintenance Plans
14. Display Devices Sorted by Priority
15. Display BST Traversals
16. Exit

## Important Functions

### Stack
- `isStackEmpty`
- `isStackFull`
- `stackSize`
- `push`
- `pop`
- `peek`
- `displayStack`

### Queue
- `isQueueEmpty`
- `isQueueFull`
- `queueSize`
- `enqueue`
- `dequeue`
- `getFront`
- `displayQueue`

### Linked List
- `searchlist`
- `insertatend`
- `deletenode`
- `printList`
- `deleteplansofasset`

### Binary Search Tree
- `insert`
- `search`
- `getSuccessor`
- `delNode`
- `showDevice`
- `inorderTraversal`
- `preorderTraversal`
- `countNodes`

### General / Application
- `copyToArray`
- `bubbleSort`
- `displayByPriority`
- `main`

## Build and Run

Compile with any C++ compiler that supports C++11 or later:

```bash
g++ -std=c++17 src.cpp -o scheduler
```

Run:

```bash
./scheduler
```

On Windows with Visual Studio, create an empty C++ console project, add `src.cpp` to it and build with Debug or Release for x64, then run the generated executable.

## Input Notes

- Asset IDs, plan IDs and priority values are read as integers; if the stream fails, the input state is cleared and the program returns to the menu.
- An asset ID or plan ID that is zero or negative is rejected with `Invalid asset id` or `Invalid plan id`.
- Priority must be between 1 (Low) and 3 (High); any other value is rejected with `Invalid priority`.
- Adding a device with an asset ID that already exists is rejected with `Error: Asset ID already exists!`.
- An asset ID that does not exist in the tree is rejected with `Device not found!` before any queue, plan or completion action.
- A device whose status is already Waiting cannot be queued a second time: `Device is already waiting!`.
- A device that is waiting in the queue cannot be deleted: `Device is waiting in the queue, cannot delete it`.
- Plan IDs must be unique; a duplicate is rejected with `Plan id already registered`.
- Servicing is refused while the completed log is full, and undo is refused while the queue is full, so a device is never lost between the two structures.

## Complexity Overview

- Stack `push`, `pop`, `peek`: O(1). `displayStack`: O(k) for k recorded services.
- Queue `enqueue`, `dequeue`, `getFront`: O(1). `displayQueue`: O(q) for q waiting devices.
- Linked list `searchlist`, `deletenode`: O(m) for m plans. `insertatend`: O(m) because it walks to the end. `deleteplansofasset`: O(m).
- BST `insert`, `search`, `delNode`: O(h) where h is the tree height, O(log n) when balanced and O(n) in the worst case.
- BST `inorderTraversal`, `preorderTraversal`, `countNodes`, `copyToArray`: O(n).
- `bubbleSort`: O(n²) comparisons in every case, since there is no early-exit flag.
- `displayByPriority`: O(n) to copy the tree plus O(n²) to sort.

## Known Implementation Limits

- The stack and the queue are both fixed at a capacity of 100 entries; the 101st entry is rejected with an overflow message.
- The binary search tree is not self-balancing, so inserting asset IDs in sorted order degrades search, insertion and deletion to O(n).
- The bubble sort always performs the full n(n-1)/2 comparisons; it does not stop early when the array is already ordered.
- The queue stores only the asset ID, so the device status in the tree is what records that a device is waiting.
- Undo moves a device back to the queue only when the queue is not full; otherwise the completed entry stays in the log.
- Maintenance plans are appended to the end of the list, so adding a plan costs O(m) rather than O(1).
