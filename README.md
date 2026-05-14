# 🚚 Truck Delivery Routing System
**Course:** SFT221 – Software Testing | Seneca Polytechnic | Winter 2024  
**Team:** Group 3 | **Role:** Developer & Tester  
**Language:** C | **IDE:** Visual Studio 2022

---

## 📌 Project Overview

A C program that simulates a city delivery network with three truck routes (Blue, Green, Yellow) on a 25×25 grid map. Given a shipment's destination and cargo specs, the system finds which truck can best handle it and calculates the shortest diversion path from the truck's route to the delivery address — avoiding buildings.

Built as a semester-long Agile team project for SFT221, with each milestone introducing a new layer of testing rigor — from test planning and black box testing all the way to white box testing, unit testing, and a full requirements traceability matrix.

---

## 🗺️ How It Works

```
    ABCDEFGHIJKLMNOPQRSTUVWXY
    -------------------------
  1|+   XX     GGGGGGGGG
  5|++++......GG
  6|   Y     B         G
 10| YYYPP   B         GGGGGG   <- P = delivery path to destination
```

1. City map loads with buildings (`X`) and 3 truck routes (`B`=Blue, `G`=Green, `Y`=Yellow)
2. User enters destination (row + column) and shipment weight/volume
3. System checks which trucks can physically carry the shipment
4. Finds the closest point on each eligible truck's route to the destination
5. Calculates the shortest path avoiding buildings
6. Assigns to the truck needing the least detour, shown as `P` on the map

---

## 🔧 Tech Stack

- **Language:** C (C99)
- **Build:** GCC or Visual Studio 2022
- **Unit Testing:** Microsoft CppUnitTest
- **Version Control:** Git / GitHub
- **Methodology:** Agile/Scrum — 4 milestones

---

## 📁 Project Structure

```
truck-delivery-routing-system/
│
├── README.md
│
├── main.c                          # Original entry point (map display only)
├── main_improved.c                 # Full interactive system (all routes + shipment input)
├── mapping.c / mapping.h           # Map grid, route logic, shortest path algorithm
├── function.c / function.h         # Core delivery functions
├── Datastruct.h                    # Shared data structures
│
├── UnitTest3/
│   └── UnitTest3.cpp               # Unit tests (CppUnitTest framework)
│
├── Bb Wb MS4 (version 1).xlsb.xlsx # Black box + white box test cases (MS4)
├── BLACK BOX MS3.xlsx              # Black box test cases (MS3)
├── Traceability MS4.xlsx           # Requirements traceability matrix
└── Test Plan MS2.docx              # Test plan document
```

---

## ▶️ How to Run

### GCC (Linux / Mac / WSL)
```bash
gcc main_improved.c function.c mapping.c -o delivery -lm -include mapping.h
./delivery
```

### Visual Studio 2022
1. Create a new C++ Console project
2. Add all `.c` and `.h` files
3. Build and run (`Ctrl+F5`)
4. To run unit tests: open `UnitTest3.cpp` in a Native Unit Test project → `Test → Test Explorer → Run All`

### Sample Session
```
=== Seneca Delivery Routing System ===

Destination (row 1-25, col A-Y): 10 F
Shipment weight (kg, max 1000): 50
Shipment volume (m3, max 50): 2

Checking trucks...
  Blue  : Available
  Green : Available
  Yellow: Available

Assigning to Yellow truck — 2 steps to destination.
```

---

## 🧪 Testing Methodology

| Milestone | Testing Focus |
|-----------|--------------|
| MS2 | Test plan creation, black box data selection strategy |
| MS3 | Black box test execution, unit testing setup |
| MS4 | White box testing, integration testing, traceability matrix |

**Functions tested in UnitTest3.cpp:**
- `calculateTotalCargoWeight()` — verifies total weight calculation across packages
- `calculateTotalCargoVolume()` — verifies total volume calculation
- `canTruckAccommodateShipment()` — checks weight + volume constraint logic
- `calculateDistance()` — validates Euclidean distance (3-4-5 triangle test)
- `findTruckWithLeastDeviation()` — black box + white box tests with map data
- `calculateMaxCargoLoad()` — validates max load under weight/volume limits

**Test types applied:**
- Black box — equivalence partitioning, boundary value analysis
- White box — branch coverage, edge case discovery from code inspection
- Integration — end-to-end shipment assignment pipeline
- Unit testing — isolated function tests with assertions

---

## ⚠️ Notes

The original `main.c` only displayed the Blue route — `main_improved.c` completes the system by wiring up all 3 routes, shipment input, truck selection, and delivery path display. Some unit test stubs in earlier iterations were incomplete; `UnitTest3.cpp` contains the final, complete test suite.

---

## 📚 What I Learned

- Full software testing lifecycle — from test planning to traceability
- Black box and white box testing techniques applied to real C code
- Writing unit tests with Microsoft CppUnitTest framework
- Debugging with Visual Studio (breakpoints, watch window, call stack)
- Agile/Scrum team collaboration with Git branch management
