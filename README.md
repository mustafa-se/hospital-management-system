# Hospital Management System (Advanced DSA Implementation)

A comprehensive, console-based Hospital Management System developed in C++. This project demonstrates the practical application of core and advanced Data Structures and Algorithms (DSA) to optimize clinical workflows, handle critical emergencies, track inventory, and navigate infrastructure efficiently[cite: 1].

## 📂 Repository Structure

- **src/**: Contains the complete C++ source code (`.cpp`) file mapping out all system features[cite: 1].
- **docs/**: Includes the comprehensive project report and analysis documentation (PDF)[cite: 1].
- **README.md**: Architectural overview, structure, and compilation guide[cite: 1].

## 🛠️ Data Structures & Algorithms Mapping

Each component of the hospital infrastructure is engineered using a matching data structure or algorithmic technique to ensure optimal time complexity[cite: 1]:

| System Feature | Data Structure / Algorithm Applied | Architectural Application[cite: 1] |
| :--- | :--- | :--- |
| **Doctor Management** | **Dynamic Array / Vector**[cite: 1] | Fast, index-based access to small, structured medical staff directories[cite: 1]. |
| **Patient Profiles** | **Singly Linked List**[cite: 1] | Frequent dynamic addition and removal of patient records without memory-shifting penalties[cite: 1]. |
| **Emergency Ward** | **Stack (LIFO)**[cite: 1] | Directs focus instantly to the most recent critical emergency case received[cite: 1]. |
| **Appointment Scheduler** | **Queue (FIFO)**[cite: 1] | Processes general outpatient and booking queues fairly based on arrival order[cite: 1]. |
| **Patient ID Registry** | **Binary Search Tree (BST)**[cite: 1] | Maintains indexed patient identification keys in sorted order for rapid lookup capabilities[cite: 1]. |
| **Room Allocation** | **AVL Tree**[cite: 1] | A self-balancing search tree ensuring that room lookups always remain computationally efficient[cite: 1]. |
| **Medicine Inventory** | **Min-Heap**[cite: 1] | Tracks pharmaceutical inventory by quantity, instantly surfacing items running critically low[cite: 1]. |
| **Triage & Critical Cases** | **Priority Queue (Max-Heap)**[cite: 1] | Sorts incoming severe clinical cases so the patient with highest triage priority is handled first[cite: 1]. |
| **Department Navigation** | **Weighted Graph (Adjacency Matrix)**[cite: 1] | Simulates paths and physical distances across varying distinct hospital departments[cite: 1]. |
| **Data Searching** | **Linear Search**[cite: 1] | Sequentially scans directories to search for medical staff entries by name[cite: 1]. |
| **Data Sorting** | **Selection Sort**[cite: 1] | Structurally orders patient identification records in a predictable ascending layout[cite: 1]. |

### 🌐 Graph Algorithms Integrated
The hospital's department navigation network supports full spatial analysis through the following implementations[cite: 1]:
*   **BFS & DFS Traversals:** For exhaustive mapping of departmental links[cite: 1].
*   **Dijkstra’s Algorithm:** To calculate the absolute shortest path/distance between two units[cite: 1].
*   **Prim’s Algorithm:** To formulate a Minimum Spanning Tree (MST) optimizing hospital-wide connectivity layouts[cite: 1].

## 💾 Persistent Storage (File Handling)

To ensure operational longevity, the application completely avoids data loss by syncing state changes with structured text files at initialization and closing[cite: 1]. The following data tables are permanently managed[cite: 1]:
*   `doctors.txt` | `patients.txt` | `emergencies.txt` | `appointments.txt`[cite: 1]
*   `bst_ids.txt` | `rooms.txt` | `meds.txt` | `graph.txt`[cite: 1]

## 🚀 Execution Instructions

### Prerequisites
Ensure you have an operational C++ compiler installed on your system (such as `g++` via MinGW for Windows, or Clang for macOS).

### Compilation and Run
1. Open your terminal or command prompt window and step into the project directory:
```bash
   cd src