#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Flight {
    int id, depTime, arrTime, fare, delay, duration, priority;
    string source, destination, airline, status;
};

// MODULE 1: BINARY SEARCH TREE (BST)
struct TreeNode {
    Flight record;
    TreeNode* left, * right, * parent;
    TreeNode(Flight item) {
        record = item;
        left = right = parent = nullptr;
    }
};

struct FlightBST {
    TreeNode* root;
    FlightBST() { root = nullptr; }

    TreeNode* searchFlight(int id) {
        TreeNode* curr = root;
        while (curr != nullptr && curr->record.id != id) {
            if (id < curr->record.id) curr = curr->left;
            else curr = curr->right;
        }
        return curr;
    }

    bool insertFlight(Flight item) {
        if (searchFlight(item.id) != nullptr) return false;
        TreeNode* node = new TreeNode(item), * prev = nullptr, * curr = root;
        while (curr != nullptr) {
            prev = curr;
            if (item.id < curr->record.id) curr = curr->left;
            else curr = curr->right;
        }
        node->parent = prev;
        if (prev == nullptr) root = node;
        else if (item.id < prev->record.id) prev->left = node;
        else prev->right = node;
        return true;
    }

    TreeNode* minimum(TreeNode* node) {
        while (node != nullptr && node->left != nullptr) node = node->left;
        return node;
    }

    void transplant(TreeNode* u, TreeNode* v) {
        if (u->parent == nullptr) root = v;
        else if (u == u->parent->left) u->parent->left = v;
        else u->parent->right = v;
        if (v != nullptr) v->parent = u->parent;
    }

    bool deleteFlight(int id) {
        TreeNode* z = searchFlight(id);
        if (z == nullptr) return false;
        if (z->left == nullptr) transplant(z, z->right);
        else if (z->right == nullptr) transplant(z, z->left);
        else {
            TreeNode* y = minimum(z->right);
            if (y->parent != z) {
                transplant(y, y->right);
                y->right = z->right;
                y->right->parent = y;
            }
            transplant(z, y);
            y->left = z->left;
            y->left->parent = y;
        }
        delete z;
        return true;
    }

    void displayAll(TreeNode* node) {
        if (node == nullptr) return;
        displayAll(node->left);
        cout << "\nID: " << node->record.id << " | " << node->record.source
            << " -> " << node->record.destination << " | " << node->record.airline
            << " | Depart: " << node->record.depTime << " | Duration: " << node->record.duration
            << " | Fare: PKR " << node->record.fare << " | Delay: " << node->record.delay
            << " | Status: " << node->record.status << endl;
        displayAll(node->right);
    }

    void searchRoute(TreeNode* node, string from, string to) {
        if (node == nullptr) return;
        searchRoute(node->left, from, to);
        if (node->record.source == from && node->record.destination == to)
            cout << "Flight " << node->record.id << " | " << node->record.airline
            << " | Fare: PKR " << node->record.fare << endl;
        searchRoute(node->right, from, to);
    }

    void saveToFile(TreeNode* node, ofstream& out) {
        if (node == nullptr) return;
        saveToFile(node->left, out);
        Flight f = node->record;
        out << f.id << ',' << f.source << ',' << f.destination << ',' << f.airline << ','
            << f.depTime << ',' << f.arrTime << ',' << f.duration << ',' << f.fare << ','
            << f.status << endl;
        saveToFile(node->right, out);
    }

    void loadFromFile() {
        ifstream in("flights.txt");
        if (!in.is_open()) { cout << "flights.txt not found. Starting with empty BST.\n"; return; }
        Flight f;
        char comma;
        while (in >> f.id >> comma) {
            getline(in, f.source, ',');
            getline(in, f.destination, ',');
            getline(in, f.airline, ',');
            in >> f.depTime >> comma >> f.arrTime >> comma >> f.duration >> comma >> f.fare >> comma;
            getline(in, f.status);
            f.delay = 0;
            f.priority = 0;
            insertFlight(f);
        }
        in.close();
        cout << "BST records loaded.\n";
    }
};

// ============================================================
// MODULE 2: MAX HEAP (1-based indexing)
// ============================================================
struct PriorityHeap {
    Flight arr[101];
    int size;
    PriorityHeap() { size = 0; }

    int findFlightIndex(int id) {
        for (int i = 1; i <= size; i++) if (arr[i].id == id) return i;
        return -1;
    }

    void setPriority(Flight& f) {
        if (f.status == "Emergency") f.priority = 300 + f.delay;
        else if (f.status == "Delayed") f.priority = 200 + f.delay;
        else f.priority = 100 + f.delay;
    }

    bool higher(Flight a, Flight b) {
        if (a.priority != b.priority) return a.priority > b.priority;
        if (a.depTime != b.depTime) return a.depTime < b.depTime;
        return a.id < b.id;
    }

    void swapItems(int i, int j) { Flight t = arr[i]; arr[i] = arr[j]; arr[j] = t; }

    void heapifyUp(int i) {
        while (i > 1 && higher(arr[i], arr[i / 2])) {
            swapItems(i, i / 2); i = i / 2;
        }
    }

    void heapifyDown(int i) {
        while (true) {
            int l = 2 * i, r = 2 * i + 1, largest = i;
            if (l <= size && higher(arr[l], arr[largest])) largest = l;
            if (r <= size && higher(arr[r], arr[largest])) largest = r;
            if (largest == i) break;
            swapItems(i, largest); i = largest;
        }
    }

    bool enqueueFlight(Flight f) {
        if (size == 100) { cout << "Heap is full.\n"; return false; }
        if (findFlightIndex(f.id) != -1) { cout << "Flight already in heap.\n"; return false; }
        setPriority(f); arr[++size] = f; heapifyUp(size);
        return true;
    }

    Flight extractMax() {
        Flight top = arr[1];
        arr[1] = arr[size--];
        if (size > 0) heapifyDown(1);
        return top;
    }

    void removeFromHeap(int id) {
        int i = findFlightIndex(id);
        if (i == -1) return;
        arr[i] = arr[size--];
        if (i <= size) {
            if (i > 1 && higher(arr[i], arr[i / 2])) heapifyUp(i);
            else heapifyDown(i);
        }
    }

    int calcArrival(int dep, int dur, int delay) {
        int depMins = (dep / 100) * 60 + dep % 100;
        int durMins = (dur / 100) * 60 + dur % 100;
        int total = depMins + durMins + delay;
        total %= 1440;
        return (total / 60) * 100 + total % 60;
    }

    void saveHeapFile() {
        if (size == 0) {
            cout << "Heap is empty. priority_flights.txt not overwritten.\n";
            return;
        }
        ofstream out("priority_flights.txt");
        if (!out.is_open()) { cout << "Cannot save priority_flights.txt\n"; return; }
        for (int i = 1; i <= size; i++) {
            Flight f = arr[i];
            out << f.id << ',' << f.source << ',' << f.destination << ',' << f.airline << ','
                << f.depTime << ',' << f.duration << ',' << f.fare << ',' << f.status << ','
                << f.delay << ',' << f.priority << endl;
        }
        out.close();
    }

    void loadHeapFile(FlightBST& bst) {
        ifstream in("priority_flights.txt");
        if (!in.is_open()) { cout << "priority_flights.txt not found. Heap is empty.\n"; return; }
        Flight f;
        char comma;
        while (in >> f.id >> comma) {
            getline(in, f.source, ',');
            getline(in, f.destination, ',');
            getline(in, f.airline, ',');
            in >> f.depTime >> comma >> f.duration >> comma >> f.fare >> comma;
            getline(in, f.status, ',');
            in >> f.delay >> comma >> f.priority;

            TreeNode* master = bst.searchFlight(f.id);
            if (master == nullptr) {
                cout << "Skipped heap Flight ID " << f.id << ": not found in BST.\n";
                continue;
            }
            f = master->record;
            if (size < 100 && findFlightIndex(f.id) == -1) enqueueFlight(f);
            else if (findFlightIndex(f.id) != -1) cout << "Duplicate heap ID skipped: " << f.id << endl;
        }
        in.close();
        cout << "Heap records loaded.\n";
    }

    void printSingle(Flight f) {
        cout << "\nFlight ID: " << f.id << "\nFrom: " << f.source << " To: " << f.destination
            << "\nAirline: " << f.airline << "\nDeparture: " << f.depTime
            << "\nArrival: " << calcArrival(f.depTime, f.duration, f.delay)
            << "\nFare: PKR " << f.fare << "\nStatus: " << f.status
            << "\nPriority: " << f.priority << endl;
    }
};

// ============================================================
// MODULE 3: DIRECTED AIRPORT GRAPH (ADJACENCY LIST)
// ============================================================
struct EdgeNode {
    int toIndex, flightId;
    EdgeNode* next;
    EdgeNode(int to, int id) { toIndex = to; flightId = id; next = nullptr; }
};

struct AirportGraph {
    string airports[100];
    EdgeNode* adj[100];
    int totalAirports;

    AirportGraph() {
        totalAirports = 0;
        for (int i = 0; i < 100; i++) adj[i] = nullptr;
    }

    void clearGraph() {
        for (int i = 0; i < totalAirports; i++) {
            EdgeNode* p = adj[i];
            while (p != nullptr) { EdgeNode* q = p; p = p->next; delete q; }
            adj[i] = nullptr;
        }
        totalAirports = 0;
    }

    int getAirportIndex(string name) {
        for (int i = 0; i < totalAirports; i++) if (airports[i] == name) return i;
        return -1;
    }

    int addAirport(string name) {
        int found = getAirportIndex(name);
        if (found != -1) return found;
        if (totalAirports == 100) return -1;
        airports[totalAirports] = name;
        adj[totalAirports] = nullptr;
        return totalAirports++;
    }

    void addFlightEdge(int u, int v, int id) {
        EdgeNode* node = new EdgeNode(v, id);
        if (adj[u] == nullptr || id < adj[u]->flightId) {
            node->next = adj[u]; adj[u] = node; return;
        }
        EdgeNode* p = adj[u];
        while (p->next != nullptr && p->next->flightId < id) p = p->next;
        node->next = p->next; p->next = node;
    }

    void buildGraph(FlightBST& bst, PriorityHeap& heap) {
        clearGraph();
        cout << "\nRebuilding graph from heap...\n";
        for (int i = 1; i <= heap.size; i++) {
            TreeNode* f = bst.searchFlight(heap.arr[i].id);
            if (f == nullptr) {
                cout << "Skipped Flight ID " << heap.arr[i].id << ": missing from BST.\n";
                continue;
            }
            int u = addAirport(f->record.source);
            int v = addAirport(f->record.destination);
            if (u != -1 && v != -1) addFlightEdge(u, v, f->record.id);
        }
        cout << "Graph ready. Airports: " << totalAirports << ", edges: " << heap.size << " (valid heap records).\n";
    }

    void displayGraph(FlightBST& bst) {
        if (totalAirports == 0) { cout << "Airport network is empty.\n"; return; }
        cout << "\n===== AIRPORT NETWORK =====\n";
        for (int i = 0; i < totalAirports; i++) {
            cout << "\n" << airports[i] << ": ";
            EdgeNode* e = adj[i];
            if (e == nullptr) cout << "No outgoing flights";
            while (e != nullptr) {
                TreeNode* f = bst.searchFlight(e->flightId);
                if (f != nullptr) cout << "[Flight " << e->flightId << " -> " << airports[e->toIndex] << "] ";
                e = e->next;
            }
            cout << endl;
        }
    }

    void reachableAirports(string source) {
        int s = getAirportIndex(source);
        if (s == -1) { cout << "Airport not found.\n"; return; }
        bool visited[100] = { false };
        int q[100], front = 0, rear = 0;
        visited[s] = true; q[rear++] = s;
        cout << "Reachable airports from " << source << ":\n";
        bool any = false;
        while (front < rear) {
            int u = q[front++];
            EdgeNode* e = adj[u];
            while (e != nullptr) {
                int v = e->toIndex;
                if (!visited[v]) { visited[v] = true; q[rear++] = v; cout << airports[v] << endl; any = true; }
                e = e->next;
            }
        }
        if (!any) cout << "No other airport is reachable.\n";
    }

    void fewestLegRoute(string from, string to, FlightBST& bst) {
        int s = getAirportIndex(from), t = getAirportIndex(to);
        if (s == -1 || t == -1) { cout << "Airport not found.\n"; return; }
        bool visited[100] = { false };
        int parent[100], d[100], viaFlight[100];
        for (int i = 0; i < totalAirports; i++) { parent[i] = -1; d[i] = -1; viaFlight[i] = -1; }
        int q[100], front = 0, rear = 0;
        visited[s] = true; d[s] = 0; q[rear++] = s;
        while (front < rear) {
            int u = q[front++];
            EdgeNode* e = adj[u];
            while (e != nullptr) {
                int v = e->toIndex;
                if (!visited[v]) {
                    visited[v] = true; parent[v] = u; d[v] = d[u] + 1;
                    viaFlight[v] = e->flightId; q[rear++] = v;
                }
                e = e->next;
            }
        }
        if (d[t] == -1) { cout << "No route available.\n"; return; }
        int pathA[100], pathF[100], count = 0, curr = t, totalFare = 0;
        pathA[count++] = t;
        while (curr != s) { pathF[count - 1] = viaFlight[curr]; curr = parent[curr]; pathA[count++] = curr; }
        cout << "\n===== FEWEST-LEG ROUTE (BFS) =====\n";
        for (int i = count - 1; i >= 0; i--) {
            cout << airports[pathA[i]];
            if (i > 0) {
                int id = pathF[i - 1]; cout << " --Flight " << id << "--> ";
                TreeNode* f = bst.searchFlight(id); if (f != nullptr) totalFare += f->record.fare;
            }
        }
        cout << "\nNumber of legs: " << d[t] << "\nTotal fare: PKR " << totalFare << endl;
    }

    void printPath(int pathA[], int pathF[], int legs, int fare, bool cheapest) {
        cout << "Airports: ";
        for (int i = 0; i <= legs; i++) {
            cout << airports[pathA[i]];
            if (i < legs) cout << " --Flight " << pathF[i] << "--> ";
        }
        cout << "\nFlight IDs: ";
        for (int i = 0; i < legs; i++) cout << pathF[i] << (i + 1 < legs ? ", " : "");
        cout << "\nLegs: " << legs << " | Total fare: PKR " << fare;
        if (cheapest) cout << "  <--- LOWEST FARE";
        cout << "\n\n";
    }

    void dfs(int u, int dest, int legs, int fare, int pathA[], int pathF[], bool visited[],
        FlightBST& bst, int& routeCount, int& bestFare, int bestA[], int bestF[], int& bestLegs) {
        if (u == dest) {
            routeCount++;
            cout << "Route " << routeCount << ":\n";
            printPath(pathA, pathF, legs, fare, false);
            if (fare < bestFare) {
                bestFare = fare; bestLegs = legs;
                for (int i = 0; i <= legs; i++) bestA[i] = pathA[i];
                for (int i = 0; i < legs; i++) bestF[i] = pathF[i];
            }
            return;
        }
        if (legs == 4) return;
        EdgeNode* e = adj[u];
        while (e != nullptr) {
            int v = e->toIndex;
            if (!visited[v]) {
                TreeNode* f = bst.searchFlight(e->flightId);
                if (f != nullptr) {
                    visited[v] = true; pathA[legs + 1] = v; pathF[legs] = e->flightId;
                    dfs(v, dest, legs + 1, fare + f->record.fare, pathA, pathF, visited,
                        bst, routeCount, bestFare, bestA, bestF, bestLegs);
                    visited[v] = false;
                }
            }
            e = e->next;
        }
    }

    void allRoutes(string from, string to, FlightBST& bst) {
        int s = getAirportIndex(from), t = getAirportIndex(to);
        if (s == -1 || t == -1) { cout << "Airport not found.\n"; return; }
        bool visited[100] = { false };
        int pathA[5], pathF[4], bestA[5], bestF[4];
        int routeCount = 0, bestFare = 2147483647, bestLegs = 0;
        visited[s] = true; pathA[0] = s;
        cout << "\n===== ALL ROUTES (DFS, MAXIMUM 4 LEGS) =====\n";
        dfs(s, t, 0, 0, pathA, pathF, visited, bst, routeCount, bestFare, bestA, bestF, bestLegs);
        if (routeCount == 0) { cout << "No route available.\n"; return; }
        cout << "===== LOWEST-FARE ROUTE =====\n";
        printPath(bestA, bestF, bestLegs, bestFare, true);
        cout << "Total routes found: " << routeCount << endl;
    }

    ~AirportGraph() { clearGraph(); }
};

void saveAllData(FlightBST& bst, PriorityHeap& heap) {
    if (bst.root != nullptr) {
        ofstream out("flights.txt");
        if (!out.is_open()) { cout << "Cannot open flights.txt\n"; return; }
        bst.saveToFile(bst.root, out);
        out.close();
    }
    else {
        cout << "BST is empty. flights.txt not overwritten.\n";
    }
    heap.saveHeapFile();
    cout << "Save process completed.\n";
}

//main
int main() {
    FlightBST bst;
    PriorityHeap heap;
    AirportGraph graph;

    // Startup order required by Phase 3: BST, heap, then graph.
    bst.loadFromFile();
    heap.loadHeapFile(bst);
    graph.buildGraph(bst, heap);

    int choice;
    do {
        cout << "\n======FLIGHT MANAGEMENT SYSTEM============\n"
            << "--- MODULE 1: BST ---\n"
            << "1. Add flight record\n2. Search flight by ID\n3. Delete flight record\n"
            << "4. Display all flights\n5. Calculate arrival time\n6. Search route\n7. Save records\n"
            << "--- MODULE 2: MAX HEAP ---\n"
            << "8. Register flight in heap\n9. View next flight\n10. Clear flight from heap (depart)\n"
            << "11. Declare emergency\n12. Report flight delay\n13. Display departure board\n"
            << "--- MODULE 3: GRAPH ---\n"
            << "14. Display airport network\n15. Reachable airports (BFS)\n"
            << "16. Fewest-leg route (BFS)\n17. All routes (DFS) and lowest fare\n"
            << "18. Cancel flight\n0. Save and exit\nEnter choice: ";
        cin >> choice;

        if (choice == 1) {
            Flight f;
            cout << "Flight ID: "; cin >> f.id;
            if (bst.searchFlight(f.id) != nullptr) cout << "Flight ID already exists.\n";
            else {
                cin.ignore(10000, '\n');
                cout << "Source: "; getline(cin, f.source);
                cout << "Destination: "; getline(cin, f.destination);
                cout << "Airline: "; getline(cin, f.airline);
                cout << "Departure time (HHMM): "; cin >> f.depTime;
                cout << "Duration (HHMM): "; cin >> f.duration;
                cout << "Fare (PKR): "; cin >> f.fare;
                f.delay = 0; f.arrTime = 0; f.priority = 0; f.status = "Scheduled";
                if (f.fare < 0) cout << "Fare cannot be negative.\n";
                else if (bst.insertFlight(f)) cout << "Flight record added to BST. Register it in heap separately.\n";
            }
        }
        else if (choice == 2) {
            int id; cout << "Flight ID: "; cin >> id;
            TreeNode* f = bst.searchFlight(id);
            if (f == nullptr) cout << "Flight not found.\n";
            else cout << "Flight found: " << f->record.source << " -> " << f->record.destination << endl;
        }
        else if (choice == 3 || choice == 18) {
            int id; cout << "Flight ID to delete/cancel: "; cin >> id;
            if (bst.searchFlight(id) == nullptr) cout << "Flight record not found.\n";
            else {
                heap.removeFromHeap(id); bst.deleteFlight(id); graph.buildGraph(bst, heap);
                cout << "Flight removed from BST, heap (if present), and graph.\n";
            }
        }
        else if (choice == 4) {
            if (bst.root == nullptr) cout << "No flight records.\n";
            else bst.displayAll(bst.root);
        }
        else if (choice == 5) {
            int id; cout << "Flight ID: "; cin >> id;
            TreeNode* f = bst.searchFlight(id);
            if (f == nullptr) cout << "Flight not found.\n";
            else {
                f->record.arrTime = heap.calcArrival(f->record.depTime, f->record.duration, f->record.delay);
                cout << "Arrival time: " << f->record.arrTime << endl;
                int idx = heap.findFlightIndex(id);
                if (idx != -1) heap.arr[idx].arrTime = f->record.arrTime;
            }
        }
        else if (choice == 6) {
            string from, to; cin.ignore(10000, '\n');
            cout << "From: "; getline(cin, from); cout << "To: "; getline(cin, to);
            bst.searchRoute(bst.root, from, to);
        }
        else if (choice == 7) saveAllData(bst, heap);
        else if (choice == 8) {
            int id; cout << "Flight ID to register: "; cin >> id;
            TreeNode* f = bst.searchFlight(id);
            if (f == nullptr) cout << "Registration rejected: Flight ID is not in BST.\n";
            else if (heap.findFlightIndex(id) != -1) cout << "Registration rejected: Flight is already in heap.\n";
            else if (heap.enqueueFlight(f->record)) { graph.buildGraph(bst, heap); cout << "Flight registered; graph edge added.\n"; }
        }
        else if (choice == 9) {
            if (heap.size == 0) cout << "No waiting flights.\n";
            else heap.printSingle(heap.arr[1]);
        }
        else if (choice == 10) {
            int id; cout << "Flight ID to clear/depart: "; cin >> id;
            if (heap.findFlightIndex(id) == -1) cout << "Flight is not in heap.\n";
            else { heap.removeFromHeap(id); graph.buildGraph(bst, heap); cout << "Flight cleared from heap and graph; BST record retained.\n"; }
        }
        else if (choice == 11) {
            int id; cout << "Flight ID: "; cin >> id;
            int idx = heap.findFlightIndex(id);
            if (idx == -1) cout << "Flight not in heap.\n";
            else {
                heap.arr[idx].status = "Emergency"; heap.setPriority(heap.arr[idx]); heap.heapifyUp(idx);
                TreeNode* f = bst.searchFlight(id);
                if (f != nullptr) f->record.status = "Emergency";
                cout << "Emergency status updated.\n";
            }
        }
        else if (choice == 12) {
            int id, delay; cout << "Flight ID: "; cin >> id;
            int idx = heap.findFlightIndex(id);
            if (idx == -1) cout << "Flight not in heap.\n";
            else {
                cout << "Additional delay in minutes: "; cin >> delay;
                if (delay < 0) cout << "Delay cannot be negative.\n";
                else {
                    heap.arr[idx].delay += delay;
                    if (heap.arr[idx].status != "Emergency") heap.arr[idx].status = "Delayed";
                    heap.setPriority(heap.arr[idx]); heap.heapifyUp(idx);
                    TreeNode* f = bst.searchFlight(id);
                    if (f != nullptr) { f->record.delay = heap.arr[heap.findFlightIndex(id)].delay; f->record.status = heap.arr[heap.findFlightIndex(id)].status; }
                    cout << "Delay updated.\n";
                }
            }
        }
        else if (choice == 13) {
            if (heap.size == 0) cout << "No flights available.\n";
            else {
                PriorityHeap temp = heap;
                while (temp.size > 0) { Flight f = temp.extractMax(); temp.printSingle(f); }
            }
        }
        else if (choice == 14) graph.displayGraph(bst);
        else if (choice == 15) {
            string from; cin.ignore(10000, '\n'); cout << "Source airport: "; getline(cin, from);
            graph.reachableAirports(from);
        }
        else if (choice == 16 || choice == 17) {
            string from, to; cin.ignore(10000, '\n');
            cout << "Source airport: "; getline(cin, from); cout << "Destination airport: "; getline(cin, to);
            if (choice == 16) graph.fewestLegRoute(from, to, bst);
            else graph.allRoutes(from, to, bst);
        }
        else if (choice == 0) { saveAllData(bst, heap); cout << "Program closed.\n"; }
        else cout << "Invalid choice.\n";

    } while (choice != 0);
    return 0;
}
