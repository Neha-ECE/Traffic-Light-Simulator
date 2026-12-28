# 🚦 Traffic Light Simulator

A C++ console application that simulates vehicle flow at a four-lane traffic junction using queues and priority queues.

## ✨ Features

* Add normal and emergency vehicles to four lanes
* Simulate RED, GREEN and YELLOW signals
* Emergency vehicles pass first within their own lane
* Skip empty lanes when choosing the next green lane
* Search vehicles by ID
* Show completion percentage and average waiting time
* Save statistics to a text file
* Validate non-numeric input

## 🧠 DSA and OOP Concepts

* **Queue:** normal vehicles leave in FIFO order
* **Priority Queue:** emergency vehicles, ordered by arrival ID
* **Vector:** stores signals and lane queues
* **Unordered Map:** vehicle records, average O(1) lookup
* **OOP:** classes, encapsulation and composition
* **Timing:** `chrono` and `this_thread::sleep_for`

## ▶️ How to Run

```bash
git clone https://github.com/Neha-ECE/Traffic-Light-Simulator.git
cd Traffic-Light-Simulator
g++ -std=c++17 traffic_light.cpp -o traffic_light
```

Windows:

```bash
.\traffic_light.exe
```

Linux/macOS:

```bash
./traffic_light
```

## 📸 Screenshots

### Main Menu
![Main Menu](screenshots/main-menu.png)

### Traffic Signal Simulation
![Traffic Signal Simulation](screenshots/traffic-signal-simulation.png)

### Vehicle Queues
![Vehicle Queues](screenshots/vehicle-queues.png)

### Traffic Statistics
![Traffic Statistics](screenshots/traffic-statistics.png)

## ⚠️ Limitations

* Single-threaded, so vehicles cannot be added during a simulation
* Emergency vehicles do not interrupt the signal cycle
* Fixed signal timings and no real sensor data

## 🚀 Future Improvements

* Emergency signal override
* Green time based on vehicle count
* Severity levels for emergency vehicles
