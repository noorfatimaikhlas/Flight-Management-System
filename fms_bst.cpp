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

    // Special Feature: Search by Source or Destination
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

int main() {
    FlightBST bst;
    bst.loadFromFile();

    int choice;
    do {
        cout << "\n========== FLIGHT MANAGEMENT SYSTEM ==========\n"
            << "1. Add New Flight\n"
            << "2. Search Flight by ID\n"
            << "3. Delete Flight by ID\n"
            << "4. Display All Flights (Ascending Flight ID)\n"
            << "5. Calculate Flight Duration and ETA\n"
            << "6. Flight Classification\n"
            << "7. Save Flights to File\n"
            << "8. Load Flights from File\n"
            << "9. Update Flight Status\n"
            << "0. Exit\n"
            << "==============================================\n"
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
                    cout << "Flight added with status: Scheduled.\n";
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
            cout << "Enter Flight ID to delete: ";
            cin >> id;
            if (bst.deleteFlight(id))
                cout << "Flight deleted.\n";
            else
                cout << "Flight ID not found.\n";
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
            ofstream out("flights.txt");
            if (!out.is_open()) {
                cout << "Cannot open flights.txt for writing.\n";
            }
            else {
                bst.saveToFile(bst.root, out);
                out.close();
                cout << "Flights saved to flights.txt.\n";
            }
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
        else if (choice == 0) {
            cout << "Exiting program.\n";
        }
        else {
            cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    return 0;
}