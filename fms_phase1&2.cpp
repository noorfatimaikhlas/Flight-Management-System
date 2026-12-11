#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Flight {
    int id;
    string source;
    string destination;
    string airline;
    int depTime;   // e.g. 930 for 09:30
    int arrTime;   // e.g. 1115 for 11:15
    int duration;  // e.g. 145 for 1 hr 45 min
    int fare;
    string status;
};

struct HeapFlight {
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

struct TreeNode {
    Flight record;
    TreeNode* left, * right, * parent;

    TreeNode(Flight item) {
        record = item;
        left = nullptr;
        right = nullptr;
        parent = nullptr;
    }
};

int addMinutesToHHMM(int hhmm, int deltaMins) {
    int total = (hhmm / 100) * 60 + (hhmm % 100) + deltaMins;
    total = ((total % 1440) + 1440) % 1440;
    return (total / 60) * 100 + (total % 60);
}

int calcETA(int dep, int dur) {
    int depMins = (dep / 100) * 60 + (dep % 100);
    int durMins = (dur / 100) * 60 + (dur % 100);
    int total = (depMins + durMins) % 1440;
    return (total / 60) * 100 + (total % 60);
}

struct FlightBST {
    TreeNode* root = nullptr;

    TreeNode* searchFlight(int id) {
        TreeNode* curr = root;
        while (curr != nullptr && curr->record.id != id) {
            if (id < curr->record.id)
                curr = curr->left;
            else
                curr = curr->right;
        }
        return curr;
    }

    bool insertFlight(Flight item) {
        if (searchFlight(item.id) != nullptr) {
            return false;
        }

        TreeNode* node = new TreeNode(item);
        TreeNode* prev = nullptr;
        TreeNode* curr = root;

        while (curr != nullptr) {
            prev = curr;
            if (item.id < curr->record.id)
                curr = curr->left;
            else
                curr = curr->right;
        }

        node->parent = prev;
        if (prev == nullptr)
            root = node;
        else if (item.id < prev->record.id)
            prev->left = node;
        else
            prev->right = node;

        return true;
    }

    TreeNode* minNode(TreeNode* node) {
        while (node->left != nullptr)
            node = node->left;
        return node;
    }

    void transplant(TreeNode* u, TreeNode* v) {
        if (u->parent == nullptr)
            root = v;
        else if (u == u->parent->left)
            u->parent->left = v;
        else
            u->parent->right = v;

        if (v != nullptr)
            v->parent = u->parent;
    }

    bool deleteFlight(int id) {
        TreeNode* target = searchFlight(id);
        if (target == nullptr)
            return false;

        if (target->left == nullptr) {
            transplant(target, target->right);
        }
        else if (target->right == nullptr) {
            transplant(target, target->left);
        }
        else {
            TreeNode* next = minNode(target->right);
            if (next->parent != target) {
                transplant(next, next->right);
                next->right = target->right;
                next->right->parent = next;
            }
            transplant(target, next);
            next->left = target->left;
            if (next->left != nullptr)
                next->left->parent = next;
        }

        delete target;
        return true;
    }

    void displayAll(TreeNode* node) {
        if (node == nullptr)
            return;

        displayAll(node->left);
        cout << "\nID: " << node->record.id
            << " | " << node->record.source << " -> " << node->record.destination
            << " | Airline: " << node->record.airline
            << " | Dep: " << node->record.depTime
            << " | Arr: " << node->record.arrTime
            << " | Dur: " << node->record.duration
            << " | Fare: PKR " << node->record.fare
            << " | Status: " << node->record.status << endl;
        displayAll(node->right);
    }

    void searchBySource(TreeNode* node, string src, int& count) {
        if (node == nullptr)
            return;
        searchBySource(node->left, src, count);
        if (node->record.source == src) {
            count++;
            cout << "   - Flight " << node->record.id
                << " -> " << node->record.destination
                << " | " << node->record.airline
                << " | Dep: " << node->record.depTime
                << " | Status: " << node->record.status << endl;
        }
        searchBySource(node->right, src, count);
    }

    void searchByDestination(TreeNode* node, string dest, int& count) {
        if (node == nullptr)
            return;
        searchByDestination(node->left, dest, count);
        if (node->record.destination == dest) {
            count++;
            cout << "   - Flight " << node->record.id
                << " from " << node->record.source
                << " | " << node->record.airline
                << " | Arr: " << node->record.arrTime
                << " | Status: " << node->record.status << endl;
        }
        searchByDestination(node->right, dest, count);
    }

    void saveToFile(TreeNode* node, ofstream& out) {
        if (node == nullptr)
            return;

        saveToFile(node->left, out);
        Flight f = node->record;
        out << f.id << "," << f.source << "," << f.destination << ","
            << f.airline << "," << f.depTime << "," << f.arrTime << ","
            << f.duration << "," << f.fare << "," << f.status << endl;
        saveToFile(node->right, out);
    }

    void saveBST() {
        if (root == nullptr) {
            cout << "BST is empty. flights.txt not overwritten.\n";
            return;
        }
        ofstream out("flights.txt");
        if (!out.is_open()) {
            cout << "Cannot open flights.txt for writing.\n";
            return;
        }
        saveToFile(root, out);
        out.close();
        cout << "Flights saved to flights.txt.\n";
    }

    void loadFromFile() {
        ifstream in("flights.txt");
        if (!in.is_open()) {
            cout << "flights.txt not found.\n";
            return;
        }

        Flight f;
        char comma;
        while (in >> f.id >> comma) {
            getline(in, f.source, ',');
            getline(in, f.destination, ',');
            getline(in, f.airline, ',');
            in >> f.depTime >> comma >> f.arrTime >> comma >> f.duration >> comma >> f.fare >> comma;
            getline(in, f.status);

            insertFlight(f);
        }
        in.close();
        cout << "Flights loaded from flights.txt.\n";
    }
};

struct RunwayHeap {
    HeapFlight arr[101];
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

    bool higher(HeapFlight a, HeapFlight b) {
        if (a.priority != b.priority)
            return a.priority > b.priority;
        if (a.depTime != b.depTime)
            return a.depTime < b.depTime;
        return a.id < b.id;
    }

    void swapFlight(HeapFlight list[], int i, int j) {
        HeapFlight temp = list[i];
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

    void maxHeapify(HeapFlight list[], int n, int idx) {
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

    void heapSort(HeapFlight sorted[], int& n) {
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

    HeapFlight fromBSTFlight(Flight bf, int delayVal) {
        HeapFlight hf;
        hf.id = bf.id;
        hf.source = bf.source;
        hf.destination = bf.destination;
        hf.airline = bf.airline;
        hf.depTime = to_string(bf.depTime);
        hf.arrTime = to_string(bf.arrTime);
        hf.duration = bf.duration;
        hf.fare = bf.fare;
        hf.status = (bf.status == "Scheduled" || bf.status == "Delayed") ? bf.status : "Scheduled";
        hf.delay = delayVal;
        if (hf.status == "Scheduled" && hf.delay > 0)
            hf.status = "Delayed";
        hf.priority = calcScore(hf.status, hf.delay);
        return hf;
    }

    bool registerFlight(HeapFlight f) {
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
        cout << "Flight registered in Runway Heap with Priority Score: " << f.priority << endl;
        return true;
    }

    void viewNextFlight() {
        if (size == 0) {
            cout << "No waiting flights on runway queue.\n";
            return;
        }
        HeapFlight f = arr[1];
        cout << "\nNext Flight -> ID: " << f.id
            << " | " << f.source << " -> " << f.destination
            << " | Airline: " << f.airline
            << " | Dep: " << f.depTime
            << " | Status: " << f.status
            << " | Delay: " << f.delay
            << " | Score: " << f.priority << endl;
    }

    bool clearFlightById(int id) {
        int idx = findIndex(id);
        if (idx == -1) {
            cout << "Flight ID not found in runway queue.\n";
            return false;
        }
        HeapFlight removed = arr[idx];
        arr[idx] = arr[size];
        size--;
        if (idx <= size) {
            if (idx > 1 && higher(arr[idx], arr[idx / 2]))
                heapifyUp(idx);
            else
                heapifyDown(idx);
        }
        cout << "\nCleared from Runway Heap -> ID: " << removed.id
            << " | " << removed.source << " -> " << removed.destination
            << " | Status: " << removed.status
            << " | Score: " << removed.priority
            << " (BST record retained)\n";
        return true;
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
        HeapFlight sorted[101];
        int n = 0;
        heapSort(sorted, n);

        int pos = 1;
        cout << "\n========== DEPARTURE BOARD (HEAPSORT) ==========\n";
        for (int i = n; i >= 1; i--) {
            HeapFlight f = sorted[i];
            cout << pos << ". Flight " << f.id
                << " | " << f.source << " -> " << f.destination
                << " | Airline: " << f.airline
                << " | Dep: " << f.depTime
                << " | Status: " << f.status
                << " | Delay: " << f.delay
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

        HeapFlight f;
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
        cout << "Total loaded in heap: " << size << endl;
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
            HeapFlight f = arr[i];
            out << f.id << "," << f.source << "," << f.destination << ","
                << f.airline << "," << f.depTime << "," << f.duration << ","
                << f.fare << "," << f.status << "," << f.delay << ","
                << f.priority << endl;
        }
        out.close();
        cout << "Saved " << size << " flights to priority_flights.txt.\n";
    }
};

int main() {
    FlightBST bst;
    RunwayHeap heap;

    bst.loadFromFile();
    heap.loadFromFile();

    int choice;
    do {
        cout << "\n================ INTEGRATED FLIGHT MANAGEMENT SYSTEM ================\n"
            << "--- MODULE 1: BST FLIGHT DATABASE ---\n"
            << "1. Add New Flight (BST)\n"
            << "2. Search Flight by ID (BST)\n"
            << "3. Delete Flight by ID (BST)\n"
            << "4. Display All Flights (Ascending Flight ID)\n"
            << "5. Calculate Flight Duration and ETA\n"
            << "6. Flight Classification (Source / Destination)\n"
            << "7. Save BST Flights to File\n"
            << "8. Load BST Flights from File\n"
            << "9. Update Flight Status (BST)\n"
            << "--- MODULE 2: RUNWAY COMMAND (MAX-HEAP + HEAPSORT) ---\n"
            << "10. Register Flight in Runway Heap\n"
            << "11. View Next Flight (Without Removing)\n"
            << "12. Clear Flight from Runway Heap\n"
            << "13. Declare Emergency\n"
            << "14. Report / Update Flight Delay\n"
            << "15. Display Departure Board (Heapsort)\n"
            << "16. Save & Load Runway Heap File\n"
            << "0. Save All and Exit\n"
            << "====================================================================\n"
            << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            Flight f;
            cout << "Enter Flight ID: ";
            cin >> f.id;

            if (bst.searchFlight(f.id) != nullptr) {
                cout << "Flight ID already exists. Duplicate not added.\n";
            }
            else {
                cin.ignore(10000, '\n');
                cout << "Enter Source: "; getline(cin, f.source);
                cout << "Enter Destination: "; getline(cin, f.destination);
                cout << "Enter Airline: "; getline(cin, f.airline);
                cout << "Enter Departure Time (e.g. 930): "; cin >> f.depTime;
                cout << "Enter Arrival Time (e.g. 1115): "; cin >> f.arrTime;
                cout << "Enter Duration (e.g. 145): "; cin >> f.duration;
                cout << "Enter Ticket Price (PKR): "; cin >> f.fare;
                f.status = "Scheduled";

                if (f.fare < 0)
                    cout << "Ticket price cannot be negative.\n";
                else if (bst.insertFlight(f))
                    cout << "Flight added to BST with status: Scheduled.\n";
            }
        }
        else if (choice == 2) {
            int id;
            cout << "Enter Flight ID: ";
            cin >> id;
            TreeNode* found = bst.searchFlight(id);
            if (found == nullptr) {
                cout << "Flight ID not found.\n";
            }
            else {
                Flight f = found->record;
                cout << "Found -> ID: " << f.id
                    << " | " << f.source << " -> " << f.destination
                    << " | Airline: " << f.airline
                    << " | Dep: " << f.depTime << " | Arr: " << f.arrTime
                    << " | Dur: " << f.duration << " | Fare: PKR " << f.fare
                    << " | Status: " << f.status << endl;
            }
        }
        else if (choice == 3) {
            int id;
            cout << "Enter Flight ID to delete from BST: ";
            cin >> id;
            if (bst.deleteFlight(id))
                cout << "Flight deleted from BST.\n";
            else
                cout << "Flight ID not found in BST.\n";
        }
        else if (choice == 4) {
            if (bst.root == nullptr)
                cout << "No flight records in BST.\n";
            else
                bst.displayAll(bst.root);
        }
        else if (choice == 5) {
            int id;
            cout << "Enter Flight ID: ";
            cin >> id;
            TreeNode* found = bst.searchFlight(id);
            if (found == nullptr) {
                cout << "Flight not found.\n";
            }
            else {
                int eta = calcETA(found->record.depTime, found->record.duration);
                string timing = "On-Time";
                if (found->record.arrTime < eta) timing = "Early";
                else if (found->record.arrTime > eta) timing = "Delayed";

                cout << "Duration: " << found->record.duration
                    << " | ETA: " << eta
                    << " | Status note: " << timing << endl;
            }
        }
        else if (choice == 6) {
            int subChoice;
            cout << "1. Search Specific Source\n"
                << "2. Search Specific Destination\n"
                << "Choice: ";
            cin >> subChoice;

            if (subChoice == 1) {
                string src;
                cin.ignore(10000, '\n');
                cout << "Enter Source: ";
                getline(cin, src);
                int count = 0;
                bst.searchBySource(bst.root, src, count);
                if (count == 0)
                    cout << "No flights found from " << src << ".\n";
                else
                    cout << "Total flights from " << src << ": " << count << endl;
            }
            else if (subChoice == 2) {
                string dest;
                cin.ignore(10000, '\n');
                cout << "Enter Destination: ";
                getline(cin, dest);
                int count = 0;
                bst.searchByDestination(bst.root, dest, count);
                if (count == 0)
                    cout << "No flights found to " << dest << ".\n";
                else
                    cout << "Total flights to " << dest << ": " << count << endl;
            }
            else {
                cout << "Invalid option.\n";
            }
        }
        else if (choice == 7) {
            bst.saveBST();
        }
        else if (choice == 8) {
            bst.loadFromFile();
        }
        else if (choice == 9) {
            int id;
            cout << "Enter Flight ID: ";
            cin >> id;
            TreeNode* found = bst.searchFlight(id);
            if (found == nullptr) {
                cout << "Flight ID not found.\n";
            }
            else {
                int stChoice;
                cout << "Select Status:\n1. Early\n2. Delayed\n3. Cancelled\nChoice: ";
                cin >> stChoice;

                if (stChoice == 1) {
                    int mins;
                    cout << "How many minutes early? ";
                    cin >> mins;
                    found->record.status = "Early (" + to_string(mins) + " mins early)";
                    found->record.arrTime = addMinutesToHHMM(found->record.arrTime, -mins);
                    cout << "Updated status: " << found->record.status
                        << " | New Arrival: " << found->record.arrTime << endl;
                }
                else if (stChoice == 2) {
                    int mins;
                    cout << "How many minutes delayed? ";
                    cin >> mins;
                    found->record.status = "Delayed (" + to_string(mins) + " mins delayed)";
                    found->record.arrTime = addMinutesToHHMM(found->record.arrTime, mins);
                    cout << "Updated status: " << found->record.status
                        << " | New Arrival: " << found->record.arrTime << endl;
                }
                else if (stChoice == 3) {
                    found->record.status = "Cancelled";
                    cout << "Updated status: Cancelled\n";
                }
                else {
                    cout << "Invalid status option.\n";
                }
            }
        }
        else if (choice == 10) {
            int id, delayMins;
            cout << "Enter Flight ID to register in Runway Heap: ";
            cin >> id;
            TreeNode* found = bst.searchFlight(id);
            if (found == nullptr) {
                cout << "Flight ID not found in BST. Add it to BST first.\n";
            }
            else {
                cout << "Enter Delay Minutes (0-99): ";
                cin >> delayMins;
                HeapFlight hf = heap.fromBSTFlight(found->record, delayMins);
                heap.registerFlight(hf);
            }
        }
        else if (choice == 11) {
            heap.viewNextFlight();
        }
        else if (choice == 12) {
            int id;
            cout << "Enter Flight ID to clear from Runway Heap: ";
            cin >> id;
            heap.clearFlightById(id);
        }
        else if (choice == 13) {
            int id;
            cout << "Enter Flight ID for Emergency: ";
            cin >> id;
            heap.declareEmergency(id);
            TreeNode* found = bst.searchFlight(id);
            if (found != nullptr && heap.findIndex(id) != -1)
                found->record.status = "Emergency";
        }
        else if (choice == 14) {
            int id, mins;
            cout << "Enter Flight ID: ";
            cin >> id;
            cout << "Enter additional delay minutes: ";
            cin >> mins;
            heap.reportDelay(id, mins);
            int idx = heap.findIndex(id);
            TreeNode* found = bst.searchFlight(id);
            if (found != nullptr && idx != -1) {
                found->record.status = "Delayed (" + to_string(heap.arr[idx].delay) + " mins delayed)";
                found->record.arrTime = addMinutesToHHMM(found->record.arrTime, mins);
            }
        }
        else if (choice == 15) {
            heap.displayBoardWithHeapsort();
        }
        else if (choice == 16) {
            int ioChoice;
            cout << "1. Save Runway Heap\n2. Load Runway Heap\nChoice: ";
            cin >> ioChoice;
            if (ioChoice == 1) heap.saveToFile();
            else if (ioChoice == 2) heap.loadFromFile();
            else cout << "Invalid option.\n";
        }
        else if (choice == 0) {
            bst.saveBST();
            heap.saveToFile();
            cout << "Exiting Integrated Flight Management System.\n";
        }
        else {
            cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    return 0;
}