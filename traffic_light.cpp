#include <iostream>
#include <queue>
#include <vector>
#include <unordered_map>
#include <fstream>
#include <string>
#include <iomanip>
#include <thread>
#include <chrono>
#include <limits>
#include <cstdlib>

using namespace std;

enum class SignalState { RED, GREEN, YELLOW };
enum class VehicleType { NORMAL, EMERGENCY };

struct Vehicle {
    int id;
    VehicleType type;
    int arrivalTime;   // simulation second when the vehicle was added

    Vehicle(int id, VehicleType type, int arrivalTime)
        : id(id), type(type), arrivalTime(arrivalTime) {}
};

// Smaller ID comes first (first come, first served)
struct EmergencyComparator {
    bool operator()(const Vehicle& a, const Vehicle& b) const {
        return a.id > b.id;
    }
};

class TrafficLight {
private:
    int id;
    SignalState state;
    int remainingTime;

public:
    TrafficLight(int id)
        : id(id), state(SignalState::RED), remainingTime(0) {}

    void setState(SignalState newState, int duration) {
        state = newState;
        remainingTime = duration;
    }

    void decreaseTime() {
        if (remainingTime > 0) --remainingTime;
    }

    int getId() const { return id; }
    SignalState getState() const { return state; }
    int getRemainingTime() const { return remainingTime; }

    string getStateName() const {
        switch (state) {
            case SignalState::RED:    return "RED";
            case SignalState::GREEN:  return "GREEN";
            case SignalState::YELLOW: return "YELLOW";
        }
        return "UNKNOWN";
    }
};

class TrafficManager {
private:
    static constexpr int LANE_COUNT = 4;
    static constexpr int GREEN_TIME = 8;
    static constexpr int YELLOW_TIME = 3;

    vector<TrafficLight> signals;
    vector<queue<Vehicle>> normalQueues;
    vector<priority_queue<Vehicle, vector<Vehicle>,
                          EmergencyComparator>> emergencyQueues;
    unordered_map<int, VehicleType> vehicleRecords;

    int nextVehicleId;
    int totalVehicles;
    int totalPassed;
    int totalEmergencyVehicles;
    int currentGreenLane;
    int currentTime;
    int totalWaitingTime;

    double averageWait() const {
        if (totalPassed == 0) return 0.0;
        return static_cast<double>(totalWaitingTime) / totalPassed;
    }

    double completion() const {
        if (totalVehicles == 0) return 0.0;
        return static_cast<double>(totalPassed) / totalVehicles * 100.0;
    }

    bool hasVehicles(int lane) const {
        return !normalQueues[lane].empty() || !emergencyQueues[lane].empty();
    }

    // Next lane that has vehicles. If all are empty, the next lane in order.
    int findNextLane() const {
        for (int step = 1; step <= LANE_COUNT; ++step) {
            int lane = (currentGreenLane + step) % LANE_COUNT;
            if (hasVehicles(lane)) return lane;
        }
        return (currentGreenLane + 1) % LANE_COUNT;
    }

    void writeStatistics(ostream& out) const {
        out << fixed << setprecision(2);
        out << "Total Vehicles       : " << totalVehicles << '\n';
        out << "Vehicles Passed      : " << totalPassed << '\n';
        out << "Vehicles Waiting     : " << totalVehicles - totalPassed << '\n';
        out << "Emergency Vehicles   : " << totalEmergencyVehicles << '\n';
        out << "Completion           : " << completion() << "%\n";
        out << "Average Waiting Time : " << averageWait() << " sec\n";
    }

public:
    TrafficManager()
        : nextVehicleId(1), totalVehicles(0), totalPassed(0),
          totalEmergencyVehicles(0), currentGreenLane(0),
          currentTime(0), totalWaitingTime(0) {

        for (int i = 0; i < LANE_COUNT; ++i) {
            signals.emplace_back(i + 1);
            normalQueues.emplace_back();
            emergencyQueues.emplace_back();
        }
        signals[0].setState(SignalState::GREEN, GREEN_TIME);
    }

    void addVehicle(int lane, VehicleType type) {
        if (lane < 1 || lane > LANE_COUNT) {
            cout << "Invalid lane! Please choose 1-4.\n";
            return;
        }

        Vehicle vehicle(nextVehicleId++, type, currentTime);
        int index = lane - 1;

        if (type == VehicleType::EMERGENCY) {
            emergencyQueues[index].push(vehicle);
            ++totalEmergencyVehicles;
            cout << "Emergency vehicle #";
        } else {
            normalQueues[index].push(vehicle);
            cout << "Normal vehicle #";
        }

        vehicleRecords[vehicle.id] = type;
        ++totalVehicles;
        cout << vehicle.id << " added to Lane " << lane << ".\n";
    }

    void processCurrentLane() {
        int lane = currentGreenLane;
        if (signals[lane].getState() != SignalState::GREEN) return;

        if (!emergencyQueues[lane].empty()) {
            Vehicle vehicle = emergencyQueues[lane].top();
            emergencyQueues[lane].pop();
            ++totalPassed;
            totalWaitingTime += currentTime - vehicle.arrivalTime;
            cout << "Emergency vehicle #" << vehicle.id
                 << " passed from Lane " << lane + 1 << ".\n";
            return;
        }

        if (!normalQueues[lane].empty()) {
            Vehicle vehicle = normalQueues[lane].front();
            normalQueues[lane].pop();
            ++totalPassed;
            totalWaitingTime += currentTime - vehicle.arrivalTime;
            cout << "Vehicle #" << vehicle.id
                 << " passed from Lane " << lane + 1 << ".\n";
        }
    }

    void changeSignal() {
        TrafficLight& current = signals[currentGreenLane];
        if (current.getRemainingTime() > 0) return;

        if (current.getState() == SignalState::GREEN) {
            current.setState(SignalState::YELLOW, YELLOW_TIME);
        } else if (current.getState() == SignalState::YELLOW) {
            current.setState(SignalState::RED, 0);
            currentGreenLane = findNextLane();
            signals[currentGreenLane].setState(SignalState::GREEN, GREEN_TIME);
        }
    }

    // One simulated second
    void update() {
        ++currentTime;
        processCurrentLane();
        for (auto& signal : signals) signal.decreaseTime();
        changeSignal();
    }

    void displaySignals() const {
        cout << "\n=============== TRAFFIC SIGNALS ===============\n";
        for (const auto& signal : signals) {
            cout << "Lane " << signal.getId() << " : "
                 << setw(7) << signal.getStateName()
                 << " | Remaining: " << setw(2)
                 << signal.getRemainingTime() << " sec\n";
        }
    }

    void displayQueues() const {
        cout << "\n=============== VEHICLE QUEUES ================\n";
        for (int i = 0; i < LANE_COUNT; ++i) {
            cout << "Lane " << i + 1
                 << " -> Normal: " << normalQueues[i].size()
                 << " | Emergency: " << emergencyQueues[i].size() << '\n';
        }
    }

    void searchVehicle(int id) const {
        auto it = vehicleRecords.find(id);
        if (it == vehicleRecords.end()) {
            cout << "Vehicle #" << id << " was not found.\n";
            return;
        }
        cout << "\nVehicle #" << id << " found.\nType: "
             << (it->second == VehicleType::EMERGENCY ? "Emergency" : "Normal")
             << '\n';
    }

    void displayStatistics() const {
        cout << "\n============== TRAFFIC STATISTICS =============\n";
        writeStatistics(cout);
    }

    void saveStatistics() const {
        ofstream file("traffic_statistics.txt");
        if (!file.is_open()) {
            cout << "Error: Could not create statistics file.\n";
            return;
        }
        file << "TRAFFIC LIGHT SIMULATOR\n=======================\n\n";
        writeStatistics(file);
        cout << "Statistics saved successfully.\n";
    }

    void runSimulation(int seconds) {
        if (seconds <= 0) {
            cout << "Simulation time must be greater than 0.\n";
            return;
        }

        for (int i = 0; i < seconds; ++i) {
#ifdef _WIN32
            system("cls");
#else
            system("clear");
#endif
            cout << "Simulation Time: " << i + 1 << " / "
                 << seconds << " seconds\n";

            update();
            displaySignals();
            displayQueues();
            displayStatistics();

            this_thread::sleep_for(chrono::seconds(1));
        }
        cout << "\nSimulation completed successfully!\n";
    }
};

int getInteger(const string& message) {
    int value;
    while (true) {
        cout << message;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        if (cin.eof()) exit(0);   // stop if input is closed
        cout << "Invalid input. Please enter a number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void showMenu() {
    cout << "\n=========== TRAFFIC LIGHT SIMULATOR ===========\n"
         << "1. Add Normal Vehicle\n"
         << "2. Add Emergency Vehicle\n"
         << "3. Display Traffic Signals\n"
         << "4. Display Vehicle Queues\n"
         << "5. Search Vehicle\n"
         << "6. Run Simulation\n"
         << "7. Display Statistics\n"
         << "8. Save Statistics\n"
         << "9. Exit\n";
}

int main() {
    TrafficManager manager;

    while (true) {
        showMenu();
        int choice = getInteger("Enter your choice: ");

        switch (choice) {
            case 1:
                manager.addVehicle(getInteger("Enter lane number (1-4): "),
                                   VehicleType::NORMAL);
                break;
            case 2:
                manager.addVehicle(getInteger("Enter lane number (1-4): "),
                                   VehicleType::EMERGENCY);
                break;
            case 3: manager.displaySignals(); break;
            case 4: manager.displayQueues(); break;
            case 5:
                manager.searchVehicle(getInteger("Enter vehicle ID: "));
                break;
            case 6:
                manager.runSimulation(getInteger("Enter simulation duration (seconds): "));
                break;
            case 7: manager.displayStatistics(); break;
            case 8: manager.saveStatistics(); break;
            case 9:
                cout << "\nThank you for using Traffic Light Simulator!\n";
                return 0;
            default:
                cout << "Invalid choice! Please select 1-9.\n";
        }

        cout << "\nPress Enter to continue...";
        cin.get();
    }
}