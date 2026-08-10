# Hospital Queue Management System Using Queue (FIFO)

A full-stack Data Structures and Algorithms (DSA) project featuring a **C++17 Modular Console Backend** and a modern **HTML5/CSS3/JavaScript Web Frontend Dashboard** designed for real-time patient queue processing in healthcare facilities.

---

## Project Highlights & Features

- **Core Data Structure**: First-In-First-Out (**FIFO**) Queue using `std::queue<Patient>` in C++ and a custom `FIFOQueue` class in JavaScript.
- **Auto Patient ID Generation**: Format `PT001`, `PT002`, `PT003`...
- **Real-Time Waiting Timer**: Live updates every second calculated directly from registration timestamps.
- **Fast Lookup**: $O(1)$ Hash Map indexing using `std::unordered_map<std::string, Patient>` (C++) and `Map` (JS).
- **Persistent Data Storage**: File handling via `patients.txt` and browser `localStorage`.
- **Comprehensive Reports**: Formatted Patient Report Cards and Overall Hospital Statistics Reports.
- **Full Search & Management**: Search by ID, Search by Name, Delete Patient, View Next Patient in Queue.

---

## Directory & File Structure

```text
HospitalQueueManagement/
├── main.cpp              # Interactive C++ CLI Driver with menu system
├── Patient.h             # Patient class header (attributes, getters/setters, serialization)
├── Patient.cpp           # Patient implementation & timestamp formatting
├── HospitalQueue.h       # FIFO Queue, Vector archive, and Hash Map header
├── HospitalQueue.cpp     # Enqueue, Dequeue, Search, and Statistics algorithms
├── FileManager.h         # Persistence storage header
├── FileManager.cpp       # File I/O implementation for patients.txt
├── Report.h              # Reporting engine header
├── Report.cpp            # Formatted CLI Report Card and Summary generator
├── patients.txt          # Plaintext database persistence file
├── index.html            # Web Dashboard markup (Task 1 to 5 UI elements)
├── style.css             # Modern Healthcare UI CSS3 system (Blue/White/Light Gray)
├── script.js             # Vanilla JS engine with live timers & FIFO Queue
├── flowchart.mermaid     # Complete system execution flowchart
├── PRESENTATION.md       # 15-Slide Presentation Deck Content
├── PROJECT_REPORT.md     # 20-Page Complete Academic Project Report
└── README.md             # Project documentation & execution guide
```

---

## Environment Setup & How to Run

### 1. C++ Backend Execution (Code::Blocks / GCC Command Line)

#### Option A: Building in Code::Blocks IDE
1. Open **Code::Blocks**.
2. Go to **File -> New -> Project -> Console Application -> C++**.
3. Set Project Name to `HospitalQueueManagement`.
4. Add all source files to the project:
   - Header Files: `Patient.h`, `HospitalQueue.h`, `FileManager.h`, `Report.h`
   - Source Files: `Patient.cpp`, `HospitalQueue.cpp`, `FileManager.cpp`, `Report.cpp`, `main.cpp`
5. Go to **Project -> Build options... -> Compiler Settings -> Language standards** and select **Have g++ follow the C++17 ISO C++ language standard [-std=c++17]**.
6. Click **Build and Run** (`F9`).

#### Option B: Compiling via Command Line (g++)
Run the following terminal command inside the `HospitalQueueManagement` directory:
```bash
g++ -std=c++17 -Wall -Wextra main.cpp Patient.cpp HospitalQueue.cpp FileManager.cpp Report.cpp -o HospitalQueueApp
./HospitalQueueApp
```

---

### 2. Frontend Dashboard Execution (Visual Studio Code / Web Browser)

1. Open Visual Studio Code.
2. Select **File -> Open Folder...** and choose `HospitalQueueManagement/`.
3. Open `index.html`.
4. Right-click `index.html` and select **Open with Live Server** (or double-click `index.html` to open directly in Chrome/Edge/Firefox).

---

## Sample Console Output

```text
=========================================================
     HOSPITAL QUEUE MANAGEMENT SYSTEM (C++17 FIFO)       
=========================================================
 1. Register New Patient & Enqueue (Task 1 & 2)
 2. Serve Next Patient (Task 3)
 3. Track Waiting Time & Display Queue (Task 4)
 4. View Next Patient in Queue
 5. Search Patient by ID
 6. Search Patient by Name
 7. Delete Patient Record
 8. Generate Individual Patient Report Card (Task 5)
 9. Generate Overall Hospital Report (Task 5)
 10. Exit & Save Data
=========================================================
 Current Queue Size: 3 | Total Served: 1
=========================================================
```

---

## Academic & Deliverable Files

- [PROJECT_REPORT.md](file:///c:/Users/DELL/project/HospitalQueueManagement/PROJECT_REPORT.md): Complete 20-page academic submission document with algorithms, complexity analysis, system modules, and testing results.
- [PRESENTATION.md](file:///c:/Users/DELL/project/HospitalQueueManagement/PRESENTATION.md): 15-slide PowerPoint deck outline ready for presentation.
- [flowchart.mermaid](file:///c:/Users/DELL/project/HospitalQueueManagement/flowchart.mermaid): System execution flow diagram in Mermaid standard format.
