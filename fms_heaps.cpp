#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Flight {
    int id;
    string source;
    string destination;
    string airline;
    string depTime;
    string arrTime;
    double duration;
    int fare;
    string status;
    int delay;
    int priority;
};

struct RunwayHeap {
    Flight arr[101];
    int size = 0;

    int findIndex(int id) {
        for (int i = 1; i <= size; i++) {
            if (arr[i].id == id)
                return i;
        }
        return -1;
    }

    int calcScore(string status, int delay) {
        if (status == "Emergency") return 300 + delay;
        if (status == "Delayed") return 200 + delay;
        return 100 + delay;
    }

    bool higher(Flight a, Flight b) {
        if (a.priority != b.priority)
            return a.priority > b.priority;
        if (a.depTime != b.depTime)
            return a.depTime < b.depTime;
        return a.id < b.id;
    }

    void swapFlight(Flight list[], int i, int j) {
        Flight temp = list[i];
        list[i] = list[j];
        list[j] = temp;
    }

    void heapifyUp(int idx) {
        while (idx > 1) {
            int parent = idx / 2;
            if (higher(arr[idx], arr[parent])) {
                swapFlight(arr, idx, parent);
                idx = parent;
            }
            else {
                break;
            }
        }
    }

    void maxHeapify(Flight list[], int n, int idx) {
        while (true) {
            int left = 2 * idx;
            int right = 2 * idx + 1;
            int best = idx;

            if (left <= n && higher(list[left], list[best]))
                best = left;
            if (right <= n && higher(list[right], list[best]))
                best = right;
            if (best == idx)
                break;

            swapFlight(list, idx, best);
            idx = best;
        }
    }

    void heapifyDown(int idx) {
        maxHeapify(arr, size, idx);
    }

    void heapSort(Flight sorted[], int& n) {
        n = size;
        for (int i = 1; i <= n; i++)
            sorted[i] = arr[i];

        for (int i = n / 2; i >= 1; i--)
            maxHeapify(sorted, n, i);

        for (int end = n; end >= 2; end--) {
            swapFlight(sorted, 1, end);
            maxHeapify(sorted, end - 1, 1);
        }
    }

    bool registerFlight(Flight f) {
        if (size == 100) {
            cout << "Runway queue is full.\n";
            return false;
        }
        if (findIndex(f.id) != -1) {
            cout << "Duplicate Flight ID rejected.\n";
            return false;
        }
        if (f.status == "Emergency") {
            cout << "Use Declare Emergency option for Emergency flights.\n";
            return false;
        }
        if (f.status != "Scheduled" && f.status != "Delayed") {
            cout << "Status must be Scheduled or Delayed.\n";
            return false;
        }
        if (f.delay < 0 || f.delay > 99) {
            cout << "Delay must be between 0 and 99 minutes.\n";
            return false;
        }
        if (f.status == "Scheduled" && f.delay > 0)
            f.status = "Delayed";

        f.priority = calcScore(f.status, f.delay);
        size++;
        arr[size] = f;
        heapifyUp(size);
        cout << "Flight registered with Priority Score: " << f.priority << endl;
        return true;
    }

    void viewNextFlight() {
        if (size == 0) {
            cout << "No waiting flights on runway queue.\n";
            return;
        }
        Flight f = arr[1];
        cout << "\nNext Flight -> ID: " << f.id
            << " | " << f.source << " -> " << f.destination
            << " | Airline: " << f.airline
            << " | Dep: " << f.depTime
            << " | Status: " << f.status
            << " | Delay: " << f.delay
            << " | Score: " << f.priority << endl;
    }

    void clearForTakeoff() {
        if (size == 0) {
            cout << "No flights in queue to clear.\n";
            return;
        }
        Flight f = arr[1];
        arr[1] = arr[size];
        size--;
        if (size > 0)
            heapifyDown(1);

        cout << "\nCleared for Takeoff -> ID: " << f.id
            << " | " << f.source << " -> " << f.destination
            << " | Airline: " << f.airline
            << " | Dep: " << f.depTime
            << " | Status: " << f.status
            << " | Score: " << f.priority << endl;
    }

    void declareEmergency(int id) {
        int idx = findIndex(id);
        if (idx == -1) {
            cout << "Flight ID not found in queue.\n";
            return;
        }
        if (arr[idx].status == "Emergency") {
            cout << "Flight is already an Emergency.\n";
            return;
        }
        arr[idx].status = "Emergency";
        arr[idx].priority = calcScore(arr[idx].status, arr[idx].delay);
        heapifyUp(idx);
        cout << "Emergency declared. New Score: " << arr[findIndex(id)].priority << endl;
    }

    void reportDelay(int id, int extraDelay) {
        int idx = findIndex(id);
        if (idx == -1) {
            cout << "Flight ID not found in queue.\n";
            return;
        }
        if (extraDelay < 1) {
            cout << "Delay must be at least 1 minute.\n";
            return;
        }
        if (arr[idx].delay + extraDelay > 99) {
            cout << "Delay cannot exceed 99 minutes.\n";
            return;
        }
        arr[idx].delay += extraDelay;
        if (arr[idx].status == "Scheduled")
            arr[idx].status = "Delayed";
        arr[idx].priority = calcScore(arr[idx].status, arr[idx].delay);
        heapifyUp(idx);
        cout << "Delay updated. New Score: " << arr[findIndex(id)].priority << endl;
    }

    void displayBoardWithHeapsort() {
        if (size == 0) {
            cout << "Departure board is empty.\n";
            return;
        }
        Flight sorted[101];
        int n = 0;
        heapSort(sorted, n);

        int pos = 1;
        cout << "\n========== DEPARTURE BOARD (HEAPSORT) ==========\n";
        for (int i = n; i >= 1; i--) {
            Flight f = sorted[i];
            cout << pos << ". Flight " << f.id
                << " | Dest: " << f.destination
                << " | Airline: " << f.airline
                << " | Status: " << f.status
                << " | Score: " << f.priority << endl;
            pos++;
        }
    }
    void loadFromFile() {
        ifstream in("priority_flights.txt");
        if (!in.is_open()) {
            cout << "priority_flights.txt not found!\n";
            return;
        }

        Flight f;
        char comma;
        while (in >> f.id >> comma) {
            getline(in, f.source, ',');
            getline(in, f.destination, ',');
            getline(in, f.airline, ',');
            getline(in, f.depTime, ',');
            in >> f.duration >> comma >> f.fare >> comma;
            getline(in, f.status, ',');
            in >> f.delay >> comma >> f.priority;
            f.arrTime = "";

            if (size < 100 && findIndex(f.id) == -1) {
                if (f.delay < 0) f.delay = 0;
                if (f.delay > 99) f.delay = 99;
                f.priority = calcScore(f.status, f.delay);
                size++;
                arr[size] = f;
                heapifyUp(size);
            }
        }
        in.close();
        cout << "Total loaded: " << size << endl;
    }

    void saveToFile() {
        if (size == 0) {
            cout << "Queue is empty. File was not overwritten.\n";
            return;
        }

        ofstream out("priority_flights.txt");
        if (!out.is_open()) {
            cout << "Cannot save priority_flights.txt!\n";
            return;
        }

        for (int i = 1; i <= size; i++) {
            Flight f = arr[i];
            out << f.id << "," << f.source << "," << f.destination << ","
                << f.airline << "," << f.depTime << "," << f.duration << ","
                << f.fare << "," << f.status << "," << f.delay << ","
                << f.priority << endl;
        }
        out.close();
        cout << "Saved " << size << " flights.\n";
    }
};

int main() {
    RunwayHeap heap;
    heap.loadFromFile();

    int choice;
    do {
        cout << "\n============== RUNWAY COMMAND ==============\n"
            << "1. Register Flight\n"
            << "2. View Next Flight\n"
            << "3. Clear Flight for Takeoff\n"
            << "4. Declare Emergency\n"
            << "5. Report Flight Delay\n"
            << "6. Display Departure Board\n"
            << "0. Exit\n"
            << "=============================================\n"
            << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            Flight f;
            cout << "Enter Flight ID: "; cin >> f.id;
            cin.ignore(10000, '\n');
            cout << "Enter Source: "; getline(cin, f.source);
            cout << "Enter Destination: "; getline(cin, f.destination);
            cout << "Enter Airline: "; getline(cin, f.airline);
            cout << "Enter Departure Time: "; getline(cin, f.depTime);
            f.arrTime = "";
            cout << "Enter Flight Duration: "; cin >> f.duration;
            cout << "Enter Ticket Price (PKR): "; cin >> f.fare;
            cin.ignore(10000, '\n');
            cout << "Enter Status (Scheduled/Delayed): "; getline(cin, f.status);
            cout << "Enter Delay Minutes (0-99): "; cin >> f.delay;
            heap.registerFlight(f);
        }
        else if (choice == 2) {
            heap.viewNextFlight();
        }
        else if (choice == 3) {
            heap.clearForTakeoff();
        }
        else if (choice == 4) {
            int id;
            cout << "Enter Flight ID for Emergency: "; cin >> id;
            heap.declareEmergency(id);
        }
        else if (choice == 5) {
            int id, mins;
            cout << "Enter Flight ID: "; cin >> id;
            cout << "Enter additional delay minutes: "; cin >> mins;
            heap.reportDelay(id, mins);
        }
        else if (choice == 6) {
            heap.displayBoardWithHeapsort();
        }
        else if (choice == 0) {
            heap.saveToFile();
            cout << "Exiting Runway Command.\n";
        }
        else {
            cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    return 0;
}