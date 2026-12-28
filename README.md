🚦 Traffic Light Simulator

A C++ console application that simulates vehicle flow at a four-lane traffic junction. It manages normal and emergency vehicles with queues and priority queues, controls traffic signals, runs time-based simulations and generates traffic statistics.

✨ Features
Add normal and emergency vehicles to four lanes
Simulate RED, GREEN and YELLOW traffic signals
Process one vehicle per second from the green lane
Emergency vehicles pass first within their own lane
Skip empty lanes when choosing the next green lane
Search vehicles by their unique ID
Display vehicle queues and traffic signals
Show vehicles passed, waiting vehicles, completion percentage and average waiting time
Save statistics to a text file
Validate non-numeric input
🧠 DSA and OOP Concepts
Queue: normal vehicles leave in FIFO order
Priority Queue: emergency vehicles, ordered by arrival ID
Vector: stores signals and lane queues
Unordered Map: vehicle records, with average O(1) lookup
OOP: classes, encapsulation and composition
Enums: signal states and vehicle types
File Handling: saving statistics
Timing: one-second delay using chrono and this_thread::sleep_for
🛠️ Technologies Used

C++, STL, VS Code, Git and GitHub

⚙️ How It Works

Each lane has a normal queue and an emergency queue. In each simulated second, the green lane lets one vehicle pass, the signal timer decreases and the signal changes if needed. Green lasts 8 seconds and yellow lasts 3 seconds. Average waiting time is calculated from each passed vehicle's arrival time.

▶️ How to Run
bash
git clone https://github.com/Neha-ECE/Traffic-Light-Simulator.git
cd Traffic-Light-Simulator
g++ -std=c++17 traffic_light.cpp -o traffic_light

Windows:

bash
.\traffic_light.exe

Linux/macOS:

bash
./traffic_light
📸 Screenshots
Main Menu

Main Menu

Traffic Signal Simulation

Traffic Signal Simulation

Vehicle Queues

Vehicle Queues

Traffic Statistics

Traffic Statistics

⚠️ Limitations
Single-threaded, so vehicles cannot be added during a simulation
Emergency vehicles do not interrupt the signal cycle
Fixed signal timings and no real sensor data
🚀 Future Improvements
Emergency signal override
Green time based on vehicle count
Severity levels for emergency vehicles