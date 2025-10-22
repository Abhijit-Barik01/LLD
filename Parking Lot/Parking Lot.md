===> Parking Lot System
1. Design Levels: How would you design a multi-level parking lot? What kind of layout would be best suited for the design?
   
2. Classes and Data Structures: What classes and data structures would you design to make the parking lot, levels, and slots manageable?

3. Vehicle Management: How are you going to manage the vehicle parking and unparking? How are you going to ensure efficient space utilization?
   
4. Tracking Availability: How do you track available parking space and update it in real-time?

Ans)



## 🚗 **Parking Lot System — Interview Ready Breakdown**

---

### 🏗️ **1. Design Levels — How would you design a multi-level parking lot?**

**Goal:** Handle multiple floors, each with different vehicle capacities, efficiently.

#### ✅ **Answer:**

> “I’ll design the parking lot as a hierarchical system —
> a `ParkingLot` having multiple `Levels`,
> each `Level` having multiple `ParkingSpots` grouped by vehicle type.”

#### 🧱 **Structure Overview:**

* **ParkingLot**

  * Has many **Levels** (floors)
  * Maintains entry & exit gates
  * Handles overall vehicle assignment and payment

* **Level**

  * Contains multiple **ParkingSpots** (2-wheeler, 4-wheeler, etc.)
  * Maintains available spot counts per vehicle type

* **ParkingSpot**

  * Knows its location, vehicle type, and occupancy status

* **Layout Choice:**

  > “I’d use a **grid layout per level**, where each spot is indexed for quick access —
  > and organize them logically near gates to optimize retrieval time.”

#### 💡 **Why grid layout?**

* Easy mapping to spot IDs (like A1, A2, B3)
* Easy distance computation from entry points (used in min-heap sorting)
* Scalable for large parking lots (multi-level mapping)

---

### 🧩 **2. Classes and Data Structures**

#### ✅ **Answer:**

> “I’ll model main entities as classes, and use suitable STL containers for efficiency.”

#### 🧱 **Classes:**

| Class                    | Responsibility                                   |
| ------------------------ | ------------------------------------------------ |
| `ParkingLot`             | Manages levels, overall control, and dispatching |
| `Level`                  | Manages available/free slots per vehicle type    |
| `ParkingSpot`            | Holds details like ID, vehicle type, occupancy   |
| `Vehicle`                | Represents vehicle details (plate, type)         |
| `Ticket`                 | Holds entry/exit time and cost                   |
| `Payment`                | Calculates charge per hour/minute                |
| `DisplayBoard`           | Shows available slots in real-time               |
| `EntryGate` / `ExitGate` | Handles parking and unparking logic              |

#### ⚙️ **Data Structures:**

| Data                   | Structure                       | Purpose                           |
| ---------------------- | ------------------------------- | --------------------------------- |
| Available slots        | `priority_queue<Slot>`          | Always get nearest available spot |
| Vehicle mapping        | `unordered_map<string, Ticket>` | Fast vehicle-to-ticket lookup     |
| Spot mapping           | `unordered_map<int, Slot>`      | O(1) access to slot details       |
| Availability per floor | `unordered_map<string, int>`    | Track free slots by type          |

---

### 🚘 **3. Vehicle Management — Parking & Unparking**

#### ✅ **Answer:**

> “When a vehicle arrives, system finds the nearest available slot (based on entry gate and vehicle type) using a min-heap.
> When it exits, the slot is freed and availability updated in real time.”

#### 🧠 **Steps to Park Vehicle:**

1. EntryGate scans vehicle and requests `ParkingLot` for a free spot.
2. Dispatcher picks the **nearest available** slot (using min-heap).
3. System issues a **Ticket** with entry time and slot info.
4. Marks slot as occupied and updates display boards.

#### 🔁 **Steps to Unpark:**

1. Vehicle gives Ticket at ExitGate.
2. System calculates charge based on entry–exit duration.
3. Marks slot as free and reinserts into available min-heap.
4. Updates displays and counts.

#### ⚡ **Efficient Space Utilization:**

* Always assign the **nearest free spot** using `priority_queue`.
* Support multiple floors (if one floor full → try next).
* Maintain different queues for 2-wheelers / 4-wheelers.
* Update counts at both floor & lot level for instant queries.

---

### 📡 **4. Tracking Availability — Real-Time Updates**

#### ✅ **Answer:**

> “Each ParkingSpot has an `isOccupied` flag.
> Whenever it changes, an event updates the Level’s and ParkingLot’s counters.
> Displays and booking systems subscribe to these updates (Observer pattern).”

#### ⚙️ **Data Flow:**

1. **ParkingSpot::setOccupied(bool)** → triggers event.
2. **Level** updates its available slot count.
3. **ParkingLot** updates aggregated counts.
4. **DisplayBoard** updates automatically.

#### 💻 **Data Structures Used:**

```cpp
unordered_map<string, int> availableSlotsPerLevel;
priority_queue<Slot, vector<Slot>, CompareByDistance> availableSpots;
```

#### 🧠 **Patterns Used:**

* **Observer Pattern** → notify display boards on updates
* **Singleton Pattern** → central ParkingLot instance
* **Strategy Pattern** → for payment calculation (hourly / minute)
* **Factory Pattern** → create vehicle or spot objects dynamically

---

### 🎯 **Summary Table (Interview Recap)**

| Design Aspect             | Key Points                                                              |
| ------------------------- | ----------------------------------------------------------------------- |
| **Design Levels**         | Hierarchical – Lot → Levels → Spots (grid layout for easy navigation)   |
| **Classes & DS**          | OOP classes + hash maps + min-heaps                                     |
| **Vehicle Management**    | Priority queue to find nearest free slot, dispatcher manages allocation |
| **Tracking Availability** | Real-time updates via Observer pattern, display syncs with data         |

---




