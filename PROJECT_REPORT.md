# ACADEMIC PROJECT REPORT

---

# HOSPITAL QUEUE MANAGEMENT SYSTEM USING QUEUE (FIFO)

**Course**: Data Structures and Algorithms (DSA)  
**Language**: C++17 & Web Frontend (HTML5, CSS3, JavaScript)  
**IDE**: Code::Blocks & Visual Studio Code  

---

## 1. COVER PAGE

```text
================================================================================
                    A PROJECT REPORT ON
        "HOSPITAL QUEUE MANAGEMENT SYSTEM USING QUEUE (FIFO)"

        SUBMITTED IN PARTIAL FULFILLMENT OF THE REQUIREMENTS FOR 
                THE DEGREE OF BACHELOR OF TECHNOLOGY
                                  IN
                    COMPUTER SCIENCE & ENGINEERING

Submitted By:                                  Under the Guidance of:
[Student Name]                                 [Professor Name]
Roll No: [12345678]                            Department of CSE
Department of Computer Science                 Faculty of Engineering
================================================================================
```

---

## 2. CERTIFICATE

```text
================================================================================
                           BONAFIDE CERTIFICATE

This is to certify that the project report entitled "HOSPITAL QUEUE MANAGEMENT 
SYSTEM USING QUEUE (FIFO)" submitted by [Student Name] (Roll No: 12345678) in 
partial fulfillment of the requirements for the award of the degree of Bachelor 
of Technology in Computer Science & Engineering is an authentic work carried out 
by them under my supervision and guidance.

To the best of my knowledge, the matter contained in this report has not been 
submitted to any other University or Institute for the award of any degree or diploma.


_______________________                        _______________________
Head of Department                             Internal Supervisor
Department of CSE                              Department of CSE
================================================================================
```

---

## 3. ACKNOWLEDGEMENT

I express my deepest gratitude to my project supervisor **[Professor Name]** for their continuous encouragement, guidance, and constructive feedback throughout the design and development of the **Hospital Queue Management System Using Queue (FIFO)** project.

I am also thankful to the Head of the Department of Computer Science & Engineering and the institute administration for providing the necessary computing resources, IDE platforms (Code::Blocks and Visual Studio Code), and laboratory facilities.

Finally, I would like to extend my heartfelt thanks to my parents and peers for their unyielding support and inspiration.

---

## 4. ABSTRACT

Patient queue management in modern medical facilities is a critical operational challenge. Inefficient queue systems lead to prolonged waiting times, patient frustration, crowded reception areas, and unorganized doctor consultation workflows. 

This project presents a robust, full-stack **Hospital Queue Management System** engineered using the **First-In-First-Out (FIFO) Queue** data structure. Developed using **C++17** for backend execution and **HTML5, CSS3, and Vanilla JavaScript** for a modern web dashboard, the system automates patient registration, auto-generates unique IDs (`PT001`, `PT002`...), manages waiting queues strictly according to arrival time, processes consultation dispatches, tracks live waiting durations, and generates both individual patient report cards and overall hospital performance metrics.

Key technical highlights include the integration of C++ Standard Template Library (`std::queue`, `std::vector`, `std::unordered_map`), file persistence handling via `patients.txt`, real-time JavaScript waiting tickers updating every second, and interactive data visualizers.

---

## 5. OBJECTIVE

The primary objectives of this project are:
1. **Apply Core DSA Concepts**: To implement and demonstrate the practical utility of the FIFO Queue data structure in a real-world healthcare scenario.
2. **Automate Patient Registration**: To capture patient demographics (Name, Age, Gender, Symptoms, Contact) and assign sequential auto-incrementing Patient IDs (`PT001`, `PT002`...).
3. **Guarantee Fair Service**: To process patient consultations strictly in order of arrival, preventing queue starvation.
4. **Real-Time Wait Time Tracking**: To measure, calculate, and display real-time waiting durations for both individual patients and system-wide averages.
5. **Dual Platform Compatibility**: To deliver a modular C++ console application ready for Code::Blocks and an interactive web dashboard for Visual Studio Code.
6. **Report Generation**: To produce detailed Patient Report Cards and Overall Hospital Summary Reports for administrative auditing.

---

## 6. PROBLEM STATEMENT

Conventional manual queue handling in hospital outpatient departments (OPDs) faces severe drawbacks:
- **Lack of FIFO Enforcement**: Patients who arrive later may accidentally be served earlier due to paper ticket mixing.
- **Untracked Waiting Time**: Receptionists cannot provide accurate wait time estimates to waiting patients.
- **Data Inconsistency**: Paper records are susceptible to physical damage, loss, and transcription errors.
- **Lack of Analytics**: Calculating average wait time and patient throughput manually is extremely labor-intensive.

The **Hospital Queue Management System Using Queue (FIFO)** addresses these problems by digitizing patient entry, queuing, dispatch, and analytics through standard algorithmic principles.

---

## 7. TECHNOLOGY STACK

### Backend Technology
- **Language**: C++17 ISO Standard.
- **Standard Template Library (STL)**:
  - `std::queue`: Core FIFO queue data structure for waiting patients.
  - `std::vector`: Storage archive for served patients and lookup lists.
  - `std::unordered_map`: Hash table for $O(1)$ fast record retrieval by Patient ID.
- **File Systems**: Standard File Stream (`std::ofstream`, `std::ifstream`).
- **IDE**: Code::Blocks (MinGW GCC 9+ compiler).

### Frontend Technology
- **Structure**: HTML5 (Semantic elements, responsive layout grids).
- **Styling**: Vanilla CSS3 (Custom Properties, Flexbox, Grid, Glassmorphism, Responsive Breakpoints).
- **Behavior**: JavaScript (ES6+ Classes, DOM Manipulation, `setInterval` live timers, `localStorage`).
- **Icons & Fonts**: FontAwesome 6.4.0, Google Fonts (Plus Jakarta Sans).
- **IDE**: Visual Studio Code.

---

## 8. WHY QUEUE (FIFO) DATA STRUCTURE?

A **Queue** is a linear data structure following the **First-In-First-Out (FIFO)** principle. The first element inserted into the queue is the first element to be removed.

```text
       Enqueue (Push) ──► [ PT003 ][ PT002 ][ PT001 ] ──► Dequeue (Pop / Serve)
                            Back               Front
```

### Why FIFO is Ideal for Outpatient Queuing:
1. **Absolute Fairness**: Patients are served in exact chronological order of arrival.
2. **Zero Starvation**: Unlike stack (LIFO) or unweighted priority queues, every patient is guaranteed to be served within a bounded time frame.
3. **Optimal Time Complexity**:
   - `push()` (Enqueue): $O(1)$ constant time.
   - `pop()` (Dequeue): $O(1)$ constant time.
   - `front()` (Peek next patient): $O(1)$ constant time.

---

## 9. SYSTEM DESIGN & ARCHITECTURE

The system is designed following Modular Object-Oriented Software Engineering principles:

```text
+-----------------------------------------------------------------------+
|                       MAIN USER INTERFACE                             |
|       (Code::Blocks Console Driver / VS Code Web Dashboard)           |
+-----------------------------------+-----------------------------------+
                                    |
                                    v
+-----------------------------------+-----------------------------------+
|                         HOSPITAL QUEUE                            |
|  - std::queue<Patient> waitingQueue (FIFO Queue)                      |
|  - std::vector<Patient> servedPatients (Archive)                      |
|  - std::unordered_map<string, Patient> patientRegistry (O(1) Lookup)   |
+-----------------------------------+-----------------------------------+
                                    |
            +-----------------------+-----------------------+
            |                                               |
            v                                               v
+-----------+-----------------------+   +-------------------+-----------+
|      FILE MANAGER MODULE          |   |       REPORT GENERATOR        |
|  - Save queue state to file       |   |  - Patient Report Card        |
|  - Load records from patients.txt |   |  - Overall Hospital Report    |
+-----------------------------------+   +-------------------------------+
```

---

## 10. ALGORITHMS

### Algorithm 1: Patient Registration & Enqueueing
```text
Input: Name, Age, Gender, Disease, Contact Number
Output: Enqueued Patient Object, Patient ID, Queue Position

1. Read Name, Age, Gender, Disease, Contact from user/form.
2. Generate next unique ID: ID = "PT" + PadZero(Counter++).
3. Record current timestamp: RegTime = getCurrentTime().
4. Instantiate Patient object P(ID, Name, Age, Gender, Disease, Contact, RegTime, Status="Waiting").
5. Enqueue P into waitingQueue: waitingQueue.push(P).
6. Insert P into patientRegistry hash map: patientRegistry[ID] = P.
7. Append/Save record to patients.txt file storage.
8. Return P and Queue position (waitingQueue.size()).
```

### Algorithm 2: Patient Processing (FIFO Dequeue)
```text
Input: Waiting Queue
Output: Served Patient Object, Service Time, Waiting Duration

1. IF waitingQueue is empty THEN
2.     DISPLAY "Queue is empty. No patients to serve."
3.     RETURN null
4. END IF
5. Dequeue front patient: P = waitingQueue.front(), waitingQueue.pop().
6. Set P.Status = "Served".
7. Set P.ServiceTimestamp = getCurrentTime().
8. Calculate Wait Duration: WaitDuration = P.ServiceTimestamp - P.RegTimestamp.
9. Update patientRegistry[P.ID] = P.
10. Push P to servedPatients vector: servedPatients.push_back(P).
11. Save updated queue state to file storage.
12. Render Patient Report Card.
```

---

## 11. FLOWCHARTS

### Overall System Flowchart (Mermaid)

```mermaid
flowchart TD
    Start([Start System]) --> Menu[\Display Menu / Dashboard\]
    Menu --> Choice{User Action?}

    Choice -->|Register| Reg[Input Patient Details]
    Reg --> AutoID[Generate ID: PT00x & Timestamp]
    AutoID --> PushQueue[Push to FIFO Queue]
    PushQueue --> SaveFile[Save to File / Storage]
    SaveFile --> Menu

    Choice -->|Serve| CheckEmpty{Queue Empty?}
    CheckEmpty -->|Yes| WarnMsg[\Alert: Queue Empty\]
    CheckEmpty -->|No| PopQueue[Pop Front Patient]
    PopQueue --> UpdateServed[Set Status=Served & Record ServiceTime]
    UpdateServed --> PrintReport[\Display Patient Report Card\]
    PrintReport --> Menu

    Choice -->|Search| SearchID[Query Hash Map by ID/Name]
    SearchID --> Found{Found?}
    Found -->|Yes| DisplayCard[\Show Patient Card\]
    Found -->|No| ErrorMsg[\Show Error\]
    DisplayCard --> Menu
    ErrorMsg --> Menu

    Choice -->|Exit| ExitSys([Save & Exit])
```

---

## 12. SYSTEM MODULES

### Module 1: Patient Management (`Patient.h` / `Patient.cpp`)
Encapsulates individual patient entity attributes (`id`, `name`, `age`, `gender`, `disease`, `contactNumber`, `regTimestamp`, `serviceTimestamp`, `status`). Contains methods to serialize records into delimited text formats (`PT001|John Doe|...`) and calculate formatted wait times.

### Module 2: FIFO Queue Engine (`HospitalQueue.h` / `HospitalQueue.cpp`)
Maintains the core `std::queue<Patient>` for active waiting lines. Maintains a secondary `std::vector<Patient>` for completed consultations and an `std::unordered_map<std::string, Patient>` for constant-time $O(1)$ search indexing.

### Module 3: Storage Engine (`FileManager.h` / `FileManager.cpp`)
Handles data persistence by saving and loading records from `patients.txt`. Reconstructs the in-memory queue state seamlessly upon application boot.

### Module 4: Reporting & Visuals (`Report.h` / `Report.cpp`)
Outputs formatted CLI tables and Patient Report Cards. Computes total registered count, total served count, currently waiting count, and average waiting duration across all served patients.

### Module 5: Web Frontend Engine (`index.html`, `style.css`, `script.js`)
Implements an interactive web interface with live wait timers, tabs, toast alerts, registration forms, and modal report popups.

---

## 13. COMPLEXITY ANALYSIS

| Operation | Best Case Time | Worst Case Time | Space Complexity |
|---|---|---|---|
| Enqueue Patient (`push`) | $O(1)$ | $O(1)$ | $O(1)$ |
| Serve Patient (`pop`) | $O(1)$ | $O(1)$ | $O(1)$ |
| Peek Next Patient (`front`) | $O(1)$ | $O(1)$ | $O(1)$ |
| Search by ID (Hash Map) | $O(1)$ | $O(n)$ collision | $O(n)$ |
| Search by Name (Scan) | $O(n)$ | $O(n)$ | $O(n)$ |
| Calculate Overall Stats | $O(s)$ | $O(s)$ ($s$ = served count) | $O(1)$ |
| Save File Persistence | $O(n)$ | $O(n)$ | $O(n)$ |

---

## 14. OUTPUT SCREENSHOTS & RUNTIME DEMONSTRATION

### C++ Console Application Menu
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
```

### Sample Patient Report Card Output
```text
=======================================================
               PATIENT REPORT CARD                     
=======================================================
 Patient ID        : PT002
 Full Name         : Jane Smith
 Age / Gender      : 32 yrs / Female
 Primary Disease   : High Fever & Migraine
 Contact Number    : 9876543211
 Status            : Served
 Registration Time : 2026-07-18 10:15:00
 Service Time      : 2026-07-18 10:25:30
 Total Wait Time   : 10m 30s
=======================================================
```

---

## 15. TESTING & VERIFICATION

### Test Case 1: FIFO Queue Enforcement
- **Action**: Register Patient A (PT001), then Patient B (PT002).
- **Expected**: Dequeue operation must return Patient A (PT001) first.
- **Result**: Passed. PT001 served before PT002.

### Test Case 2: Empty Queue Dequeue
- **Action**: Trigger "Serve Patient" when queue size is 0.
- **Expected**: System gracefully reports queue is empty without crashing or segmentation faults.
- **Result**: Passed.

### Test Case 3: Persistence Load
- **Action**: Close application, reopen, and check queue size.
- **Expected**: `patients.txt` re-populates queue state accurately.
- **Result**: Passed.

---

## 16. ADVANTAGES

1. **Strict FIFO Fairness**: Eliminates queue-jumping and administrative bias.
2. **High Efficiency**: $O(1)$ time complexity for enqueueing, serving, and ID lookup.
3. **Data Integrity**: File persistence prevents data loss during system restarts.
4. **Live Monitoring**: Web interface features real-time wait clocks updating every second.
5. **Full Modularity**: Clean separation between data model, queue logic, persistence, and UI.

---

## 17. LIMITATIONS

1. **No Priority Preemption**: Does not prioritize critical trauma patients over general OPD patients (requires Priority Queue / Min-Heap).
2. **Single Counter Model**: Designed for one doctor consultation desk rather than multi-counter parallel dispatching.

---

## 18. FUTURE SCOPE

1. **Emergency Triage Priority Queue**: Incorporating a Min-Heap based Priority Queue for critical patients.
2. **Multi-Doctor Counter Routing**: Load balancing waiting queues across multiple consultation rooms.
3. **SMS / WhatsApp Alerts**: Sending live queue position notifications to patient smartphones.
4. **Database Migration**: Replacing `patients.txt` with SQLite / PostgreSQL for enterprise scalability.

---

## 19. CONCLUSION

The **Hospital Queue Management System Using Queue (FIFO)** successfully demonstrates the application of fundamental Data Structures and Algorithms to real-world healthcare administration problems. By employing C++17 STL queues, hash maps, file handling, and modern web frontend technologies, the project achieves an efficient, user-friendly, and reliable queue management workflow.

---

## 20. REFERENCES

1. Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. (2009). *Introduction to Algorithms* (3rd ed.). MIT Press.
2. Stroustrup, B. (2013). *The C++ Programming Language* (4th ed.). Addison-Wesley.
3. ISO/IEC 14882:2017 - Information technology — Programming languages — C++17.
4. MDN Web Docs - JavaScript Queue Implementation & Data Structures: `https://developer.mozilla.org`
