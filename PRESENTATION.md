# PowerPoint Presentation (15 Slides)
## Hospital Queue Management System Using Queue (FIFO)

---

### Slide 1: Title Slide
**Title**: Hospital Queue Management System Using Queue (FIFO)  
**Subtitle**: A Data Structures & Algorithms (DSA) Project  
**Presenter**: Senior Full Stack Developer & Software Engineering Team  
**Technologies**: C++17, STL Queue, HTML5, CSS3, JavaScript (Vanilla)  
**Date**: Academic Year 2025–2026  

---

### Slide 2: Project Overview & Objectives
- **Core Objective**: Optimize patient flow in outpatient hospital reception desks using First-In-First-Out (FIFO) queue semantics.
- **Problem Solved**: Eliminates overcrowding, reduces arbitrary waiting times, and automates patient record dispatching.
- **Key Modules**:
  1. Patient Registration & Auto ID Generation (`PT001`, `PT002`...).
  2. FIFO Queue Management (`std::queue<Patient>`).
  3. Patient Consultation Dispatch & Report Card Generation.
  4. Real-time Wait Time Ticker Engine.
  5. Overall Hospital Summary Analytics.

---

### Slide 3: Technology Stack & IDE Integration
- **Backend Infrastructure**:
  - C++17 Standard Library (`std::queue`, `std::vector`, `std::unordered_map`).
  - IDE: Code::Blocks (MinGW Compiler).
- **Frontend Dashboard**:
  - Semantic HTML5, CSS3 (Custom Variables, Flexbox/Grid Layouts, Glassmorphism).
  - Vanilla JavaScript (ES6+ Class syntax, `setInterval` live timers, `localStorage`).
  - IDE: Visual Studio Code.
- **Data Persistence**: Plaintext database (`patients.txt`) and JSON Web Storage.

---

### Slide 4: Why Queue (FIFO) Data Structure?
- **Definition**: A linear data structure operating on First-In-First-Out principles.
- **Fairness Principle**: Patients who register first are attended to first ($O(1)$ Enqueue & Dequeue).
- **Medical Ethics**: Guaranteed non-starvation for waiting patients.
- **Comparison**:
  - Array / Vector: Shifting elements during dequeue requires $O(n)$ time complexity.
  - Linked List / Queue: Enqueue (`push`) and Dequeue (`pop`) operate in constant time $O(1)$.

---

### Slide 5: System Architecture & Data Flow
```text
[ Receptionist Registration Form ]
               │
               ▼
   [ Patient Object Instantiated ]
               │
               ▼
 [ Enqueue into std::queue (FIFO) ] ──► [ Index into Hash Map O(1) ]
               │                                      │
               ▼                                      ▼
[ Dequeue (Serve Next Patient) ]             [ Save to patients.txt ]
               │
               ▼
[ Print Patient Report Card & Stats ]
```

---

### Slide 6: System Flowchart (Mermaid Visual)
- **Registration Flow**: Reception input -> Auto ID -> Epoch Timestamping -> Enqueue.
- **Serving Flow**: FIFO Check -> Pop Front Element -> Status = Served -> Service Timestamp -> Duration Calculation.
- **Reporting Flow**: Filter by ID/Name -> Calculate Average Wait -> Render Table / CLI Card.

---

### Slide 7: C++ Backend Architecture & Classes
- **`Patient` Class**: Encapsulates demographic data, timestamps (`regTimestamp`, `serviceTimestamp`), and duration calculations.
- **`HospitalQueue` Class**: Combines `std::queue<Patient>`, `std::vector<Patient>`, and `std::unordered_map<std::string, Patient>`.
- **`FileManager` Class**: Handles standard file I/O operations with delimiter parsing (`|`).
- **`Report` Class**: Formats ASCII table views and individual report cards.

---

### Slide 8: Data Structures & Complexity Analysis
| Operation | Data Structure | Time Complexity | Space Complexity |
|---|---|---|---|
| Enqueue Patient | `std::queue::push()` | $O(1)$ | $O(1)$ |
| Serve Patient | `std::queue::pop()` | $O(1)$ | $O(1)$ |
| Search by ID | `std::unordered_map` | $O(1)$ Avg | $O(n)$ |
| Search by Name | Linear Scan Vector | $O(n)$ | $O(n)$ |
| Store Patient File | File I/O Stream | $O(n)$ | $O(n)$ |

---

### Slide 9: Task 1 & 2 - Registration & Enqueueing
- **Auto ID Generator**: Converts numeric counter to zero-padded string (`PT001`, `PT002`).
- **Input Validation**: Prevents negative ages, empty names, or invalid contact numbers.
- **Enqueue Metrics**: Instantly displays Queue Position and Total Waiting Count upon registration.

---

### Slide 10: Task 3 & 4 - Processing & Real-Time Wait Ticker
- **Processing Logic**: Removes patient from front of queue, updates status to `Served`, and records completion time.
- **Wait Time Formula**: $\text{WaitingTime} = \text{ServiceTimestamp} - \text{RegTimestamp}$.
- **Live JavaScript Ticker**: Uses `setInterval` updating DOM nodes every 1,000 milliseconds without page reloads.

---

### Slide 11: Task 5 - Patient & Hospital Analytics Reports
- **Individual Patient Report Card**: Contains ID, Full Name, Disease, Registration Time, Service Time, Total Waiting Duration, Status.
- **Overall Hospital Summary**:
  - Total Registered Patients Count.
  - Total Served Patients Count.
  - Active Waiting Queue Size.
  - Average Wait Time across all served patients.

---

### Slide 12: Modern Web Frontend UI/UX Design
- **Theme**: Blue (`#1E40AF`, `#2563EB`), White (`#FFFFFF`), Light Gray (`#F8FAFC`).
- **Visual Features**:
  - Metric Header Cards with hover micro-animations.
  - Live Queue Data Table with position badges and real-time wait clocks.
  - Modal overlay dialogs for medical report cards.
  - Toast notifications for instant user feedback.

---

### Slide 13: Software Testing & Validation
- **Unit Testing**: Verified queue FIFO behavior with edge cases (empty queue dequeue, single patient queue).
- **Integration Testing**: Checked synchronization between C++ file persistence (`patients.txt`) and console state.
- **Frontend Cross-Browser Testing**: Validated responsiveness on Chrome, Edge, Firefox, and Mobile viewports.

---

### Slide 14: System Advantages & Limitations
- **Advantages**:
  - Zero starvation guarantee via strict FIFO ordering.
  - Lightning-fast $O(1)$ lookup and queue operations.
  - Dual implementation in C++ (ideal for CLI systems) and Web (ideal for desk computers).
- **Limitations**:
  - Does not currently support emergency triage priority preemption (Priority Queue).

---

### Slide 15: Future Scope & Conclusion
- **Future Enhancements**:
  - Integration of **Priority Queue (Min-Heap)** for Emergency ER Triage.
  - Multi-Doctor / Multi-Counter Queue dispatching algorithm.
  - SMS notification integration for waiting patients.
- **Conclusion**: The Hospital Queue Management System successfully demonstrates practical DSA application using standard C++ STL and modern web technologies.
