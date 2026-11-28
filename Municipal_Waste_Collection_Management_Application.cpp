#include <iostream>
#include <vector>
#include <map>
#include <queue>
#include <algorithm>
#include <string>
#include <cassert>
using namespace std;

class User {
protected:
    int id;
    string name;
public:
    User(int i, string n) : id(i), name(n) {}
    virtual void displayRole() const = 0;
    virtual ~User() {}
};

class Worker : public User {
public:
    Worker(int i, string n) : User(i, n) {}
    void displayRole() const override {
        cout << "Worker: " << name << endl;
    }
};

class Vehicle {
    int id;
    string type;
    bool available;
public:
    Vehicle(int i, string t) : id(i), type(t), available(true) {}
    bool isAvailable() const { return available; }
    void setAvailable(bool a) { available = a; }
};

class WasteRequest {
    int id, workerId, vehicleId;
    string citizen, address, type, status;
public:
    WasteRequest(int i, string c, string a, string t)
        : id(i), citizen(c), address(a), type(t),
          status("Pending"), workerId(-1), vehicleId(-1) {}

    int getId() const { return id; }
    string getStatus() const { return status; }
    int getVehicleId() const { return vehicleId; }

    bool assign(int w, int v) {
        if (status != "Pending") return false;
        workerId = w;
        vehicleId = v;
        status = "Assigned";
        return true;
    }

    bool updateStatus(string s) {
        if (s != "Collected" || status != "Assigned")
            return false;
        status = s;
        return true;
    }

    void display() const {
        cout << id << " | " << citizen << " | " << address
             << " | " << type << " | " << status
             << " | " << workerId << " | " << vehicleId << endl;
    }
};

class MunicipalWasteSystem {
    vector<WasteRequest> requests;
    map<int, Worker> workers;
    map<int, Vehicle> vehicles;
    queue<int> pendingQueue;
    int nextId = 101;

public:
    void addWorker(int id, string name) {
        workers.emplace(id, Worker(id, name));
    }

    void addVehicle(int id, string type) {
        vehicles.emplace(id, Vehicle(id, type));
    }

    int registerRequest(string c, string a, string t) {
        if (c.empty() || a.empty() || t.empty()) return -1;

        int id = nextId++;
        requests.emplace_back(id, c, a, t);
        pendingQueue.push(id);
        return id;
    }

    bool assignWorker(int rid, int wid, int vid) {
        auto r = find_if(requests.begin(), requests.end(),
            [rid](const WasteRequest& x) {
                return x.getId() == rid;
            });

        auto w = workers.find(wid);
        auto v = vehicles.find(vid);

        if (r == requests.end() || w == workers.end() ||
            v == vehicles.end() || !v->second.isAvailable())
            return false;

        if (!r->assign(wid, vid)) return false;

        v->second.setAvailable(false);
        return true;
    }

    bool updateRequest(int id, string s) {
        auto r = find_if(requests.begin(), requests.end(),
            [id](const WasteRequest& x) {
                return x.getId() == id;
            });

        if (r == requests.end() || !r->updateStatus(s))
            return false;

        auto v = vehicles.find(r->getVehicleId());
        if (v != vehicles.end())
            v->second.setAvailable(true);

        return true;
    }

    void displayRequests() const {
        cout << "\nID | Citizen | Address | Type | Status | Worker | Vehicle\n";
        for (const auto& r : requests)
            r.display();
    }

    void generateReport() const {
        int p = count_if(requests.begin(), requests.end(),
            [](const WasteRequest& r) {
                return r.getStatus() == "Pending";
            });

        int a = count_if(requests.begin(), requests.end(),
            [](const WasteRequest& r) {
                return r.getStatus() == "Assigned";
            });

        int c = count_if(requests.begin(), requests.end(),
            [](const WasteRequest& r) {
                return r.getStatus() == "Collected";
            });

        cout << "\n----- COLLECTION REPORT -----\n";
        cout << "Total Requests: " << requests.size() << endl;
        cout << "Pending: " << p << endl;
        cout << "Assigned: " << a << endl;
        cout << "Collected: " << c << endl;
    }
};

void runTests() {
    MunicipalWasteSystem s;
    s.addWorker(1, "Arun");
    s.addVehicle(101, "Truck");

    int id = s.registerRequest("Ravi", "Main Street", "Plastic");

    assert(id == 101);
    assert(s.registerRequest("", "Street", "Plastic") == -1);
    assert(s.assignWorker(id, 1, 101));
    assert(!s.assignWorker(id, 1, 101));
    assert(!s.updateRequest(id, "Unknown"));
    assert(s.updateRequest(id, "Collected"));
    assert(!s.updateRequest(999, "Collected"));

    cout << "\nAll 7 Unit Tests Passed!\n";
}

int main() {
    MunicipalWasteSystem s;

    s.addWorker(1, "Arun");
    s.addWorker(2, "Kumar");
    s.addVehicle(101, "Garbage Truck");
    s.addVehicle(102, "Mini Truck");

    int choice;

    do {
        cout << "\n===== MUNICIPAL WASTE COLLECTION SYSTEM =====\n";
        cout << "1. Register Waste Request\n";
        cout << "2. Assign Worker and Vehicle\n";
        cout << "3. Update Collection Status\n";
        cout << "4. Display All Requests\n";
        cout << "5. Generate Report\n";
        cout << "6. Run Unit Tests\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            string c, a, t;

            cout << "Citizen Name: ";
            getline(cin >> ws, c);
            cout << "Address: ";
            getline(cin, a);
            cout << "Waste Type: ";
            getline(cin, t);

            int id = s.registerRequest(c, a, t);
            if (id != -1)
                cout << "Request Registered! ID: " << id << endl;
            else
                cout << "Invalid Request!\n";
        }

        else if (choice == 2) {
            int r, w, v;
            cout << "Request ID: ";
            cin >> r;
            cout << "Worker ID: ";
            cin >> w;
            cout << "Vehicle ID: ";
            cin >> v;

            cout << (s.assignWorker(r, w, v) ?
                "Assignment Successful!\n" :
                "Assignment Failed!\n");
        }

        else if (choice == 3) {
            int id;
            string status;
            cout << "Request ID: ";
            cin >> id;
            cout << "Enter status (Collected): ";
            cin >> status;

            cout << (s.updateRequest(id, status) ?
                "Status Updated!\n" :
                "Update Failed!\n");
        }

        else if (choice == 4)
            s.displayRequests();

        else if (choice == 5)
            s.generateReport();

        else if (choice == 6)
            runTests();

        else if (choice == 0)
            cout << "Exiting Application...\n";

        else
            cout << "Invalid Choice!\n";

    } while (choice != 0);

    return 0;
}