# 🛒 Place Order — Software Testing Suite

A C++ implementation of a **Place Order** use case with a complete test harness covering both **White Box** and **Black Box** testing strategies.

---

## 📁 Project Structure

```
place_order.cpp       ← Single-file implementation + test runner
Screenshots-2.pdf     ← Sample output screenshots (execution evidence)
```

---

## 🧠 System Overview

The project simulates a simplified food-delivery order placement flow, modelling the following entities and controllers:

### Entities

| Class | Responsibility |
|---|---|
| `Customer` | Validates customer ID (non-empty) |
| `Cart` | Validates items list (non-empty) and total (> 0) |
| `Restaurant` | Tracks open/closed status; throws if closed |
| `DeliveryAgent` | Tracks availability; throws if unavailable |

### Controllers

| Class | Responsibility |
|---|---|
| `PaymentController` | Simulates payment processing; throws on failure |
| `DeliveryController` | Delegates agent assignment |
| `PlaceOrderController` | Orchestrates the full order placement flow |

### Order Flow

```
Customer validated
       ↓
Cart validated
       ↓
Restaurant availability checked
       ↓
Payment processed
       ↓
Delivery agent assigned
       ↓
Order placed ✔
```

Any failure at any step causes `placeOrder()` to return `false`.

---

## 🔬 Testing Strategy

### ✅ White Box Testing (15 Test Cases — `WB1`–`WB15`)

Tests the **internal structure** of the code — branches, statements, loops, and exception paths.

| Coverage Type | What It Tests |
|---|---|
| **Statement** | Every line/statement executes at least once |
| **Branch** | Both TRUE and FALSE branches of each condition |
| **Loop** | Loop runs 0 times, 1 time, and multiple times |
| **Code** | Full execution path + exception handling |

**Results (from screenshot):**
- ✔ Passed: **11 / 15**
- ❌ Failed: **4 / 15**
- 📈 Pass Rate: **73.3%**

**Intentional failures** (negative/boundary path tests):

| Test | Description | Why it Fails |
|---|---|---|
| WB4 | If FALSE branch | Empty customer ID → Customer constructor throws |
| WB9 | Restaurant closed branch | `RestaurantStatus::CLOSED` → throws runtime_error |
| WB11 | Payment failure | `payFail = true` → PaymentController throws |
| WB13 | Delivery failure | `agentAvail = false` → DeliveryAgent throws |

> These failures are **expected and correct** — they verify the system properly rejects invalid states.

---

### ✅ Black Box Testing (15 Test Cases — `BB1`–`BB15`)

Tests the system from the **user's perspective** — inputs and outputs only, without knowledge of internals.

Techniques used:

- **Equivalence Class Partitioning (ECP)** — group valid/invalid inputs into classes
- **Boundary Value Analysis (BVA)** — test at exact boundaries (e.g. total = 1)

**Results (from screenshot):**
- ✔ Passed: **14 / 15**
- ❌ Failed: **1 / 15**
- 📈 Pass Rate: **93.3%**

**Intentional failure:**

| Test | Description | Why it Fails |
|---|---|---|
| BB15 | Payment failure (invalid class) | `payFail = true` → invalid class, correctly rejected |

---

## ⚙️ Prerequisites

You need a C++ compiler that supports **C++11 or later**.

| Tool | Version |
|---|---|
| `g++` (GCC) | ≥ 7.x recommended |
| `clang++` | ≥ 5.x |
| MSVC | Visual Studio 2017+ |

To check if `g++` is installed:
```bash
g++ --version
```

---

## 🚀 Steps to Compile & Run

### Step 1 — Clone or download the file

Place `place_order.cpp` in your working directory.

```bash
cd /your/project/folder
```

### Step 2 — Compile

```bash
g++ -std=c++17 -o place_order place_order.cpp
```

- `-std=c++17` — use C++17 standard (C++11/14 also work)
- `-o place_order` — name the output binary `place_order`

### Step 3 — Run

```bash
./place_order
```

On **Windows**:
```cmd
place_order.exe
```

### Step 4 — Read the output

The program prints two reports to stdout:

```
📝 Executing Test Cases...

=================================================================
                  WHITE BOX TEST EXECUTION REPORT
=================================================================
Execution Date: <current date/time>
Total Test Cases: 15
...

=================================================================
                  BLACK BOX TEST EXECUTION REPORT
=================================================================
...
```

Each row shows:

```
TC ID   Description                        Coverage   %    Status
WB1     Basic valid flow                   Statement  60   ✔ PASS
WB4     If FALSE branch                    Branch     70   ❌ FAIL
```

---

## 💡 Understanding PASS vs FAIL

| Status | Meaning |
|---|---|
| ✔ PASS | `placeOrder()` returned `true` — order went through |
| ❌ FAIL | `placeOrder()` returned `false` — a validation/exception stopped it |

**FAIL does not mean a bug** — many test cases are designed to trigger failure paths to verify the system's error handling works correctly.

---

## 🛠 Modifying the Test Suite

All test cases are defined as `vector<TestCase>` inside `main()`.

Each `TestCase` has the following fields:

```cpp
struct TestCase {
    string id;           // e.g. "WB1"
    string desc;         // Human-readable description
    string coverageType; // "Statement", "Branch", "Loop", "Code" (white box only)
    int coveragePercent; // Estimated % coverage this test contributes
    string cid;          // Customer ID (empty string = invalid)
    vector<int> items;   // Cart items (empty = invalid)
    double total;        // Cart total (≤ 0 = invalid)
    RestaurantStatus rs; // OPEN or CLOSED
    bool payFail;        // true = simulate payment failure
    bool agentAvail;     // true = delivery agent is available
};
```

To add a new test:
```cpp
{"WB16", "My new test", "Branch", 80, "C99", {1,2}, 200, RestaurantStatus::OPEN, false, true}
```

---

## 📊 Summary of Results

| Suite | Total | Passed | Failed | Pass Rate |
|---|---|---|---|---|
| White Box | 15 | 11 | 4 | 73.3% |
| Black Box | 15 | 14 | 1 | 93.3% |
| **Combined** | **30** | **25** | **5** | **83.3%** |

---

## 📌 Notes

- The `currentDate()` function uses `ctime` — output format depends on your system locale.
- All exception handling is done inside `placeOrder()` via a catch-all `catch (...)` block — errors do not propagate to the test runner.
- The `runSuite()` function automatically collects failed cases and prints them in a detailed section at the end.
