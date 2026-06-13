#include <iostream>
#include <fstream>
#include <ctime>
using namespace std;

// =======================================================
// NODE CLASS
// Represents a single element in the linked list
// =======================================================
class Node {
public:
    int data;        // stores integer value
    Node* next;      // pointer to next node

    Node(int value) {
        data = value;
        next = nullptr;
    }
};

// =======================================================
// LINKED LIST CLASS
// Handles list operations like insert, print, size, clear
// =======================================================
class LinkedList {
public:
    Node* head;   // pointer to first node in list

    LinkedList() {
        head = nullptr;
    }

    // Deletes all nodes to prevent memory leaks
    void clear() {
        Node* temp;
        while (head != nullptr) {
            temp = head;
            head = head->next;
            delete temp;
        }
    }

    // Adds a node to the end of the list
    void pushBack(int value) {
        Node* newNode = new Node(value);

        // If list is empty, new node becomes head
        if (!head) {
            head = newNode;
            return;
        }

        // Traverse to end of list
        Node* temp = head;
        while (temp->next != nullptr) {
            temp = temp->next;
        }

        // Attach new node at end
        temp->next = newNode;
    }

    // Returns number of elements in list
    int size() {
        int count = 0;
        Node* temp = head;

        while (temp != nullptr) {
            count++;
            temp = temp->next;
        }

        return count;
    }

    // Prints all elements in the list
    void print() {
        Node* temp = head;

        while (temp != nullptr) {
            cout << temp->data << " ";
            temp = temp->next;
        }

        cout << endl;
    }
};

// =======================================================
// INSERTION SORT (LINKED LIST VERSION)
// Builds a new sorted list by inserting nodes in order
// Time Complexity: O(n²)
// =======================================================
Node* insertionSort(Node* head) {
    Node* sorted = nullptr; // new sorted list

    while (head != nullptr) {
        Node* current = head;   // take first node
        head = head->next;      // move head forward

        // insert at beginning if needed
        if (!sorted || sorted->data >= current->data) {
            current->next = sorted;
            sorted = current;
        }
        else {
            // find correct position in sorted list
            Node* temp = sorted;

            while (temp->next && temp->next->data < current->data) {
                temp = temp->next;
            }

            // insert node in correct position
            current->next = temp->next;
            temp->next = current;
        }
    }

    return sorted;
}

// =======================================================
// MERGE SORT HELPERS
// =======================================================

// Splits list into two halves
Node* split(Node* head) {
    Node* slow = head;
    Node* fast = head->next;

    // fast moves twice as fast as slow
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }

    // mid point
    Node* mid = slow->next;
    slow->next = nullptr; // break list

    return mid;
}

// Merges two sorted linked lists
Node* merge(Node* a, Node* b) {
    if (!a) return b;
    if (!b) return a;

    if (a->data < b->data) {
        a->next = merge(a->next, b);
        return a;
    }
    else {
        b->next = merge(a, b->next);
        return b;
    }
}

// Recursive merge sort
// Time Complexity: O(n log n)
Node* mergeSort(Node* head) {
    if (!head || !head->next)
        return head;

    Node* mid = split(head);

    Node* left = mergeSort(head);
    Node* right = mergeSort(mid);

    return merge(left, right);
}

// =======================================================
// LOAD FILE INTO LINKED LIST
// Reads integers from file (one per line)
// =======================================================
bool loadFile(LinkedList& list, string filename) {
    ifstream file(filename);

    // file error check
    if (!file) {
        cout << "Error: Cannot open file.\n";
        return false;
    }

    // clear old data before loading new file
    list.clear();

    int value;

    // read integers until end of file
    while (file >> value) {
        list.pushBack(value);
    }

    file.close();
    return true;
}

// =======================================================
// MAIN PROGRAM (MENU SYSTEM)
// =======================================================
int main() {
    LinkedList list;
    int choice;
    string filename;

    while (true) {
        // display menu
        cout << "\n=============================\n";
        cout << " LINKED LIST SORTING MENU\n";
        cout << "=============================\n";
        cout << "1. Load file\n";
        cout << "2. Insertion Sort\n";
        cout << "3. Merge Sort\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        // exit program
        if (choice == 4) {
            cout << "Exiting program...\n";
            break;
        }

        // ================= LOAD FILE =================
        if (choice == 1) {
            cout << "Enter filename: ";
            cin >> filename;

            if (loadFile(list, filename)) {
                cout << "File loaded successfully.\n";
                cout << "Number of elements: " << list.size() << endl;
            }
        }

        // ================= SORTING OPTIONS =================
        else if (choice == 2 || choice == 3) {

            // ensure data exists
            if (list.head == nullptr) {
                cout << "Please load a file first.\n";
                continue;
            }

            int n = list.size();

            // start timing ONLY sorting
            clock_t start = clock();

            if (choice == 2) {
                list.head = insertionSort(list.head);
                cout << "Using Insertion Sort...\n";
            }
            else {
                list.head = mergeSort(list.head);
                cout << "Using Merge Sort...\n";
            }

            clock_t end = clock();

            // compute time in seconds
            double timeTaken = double(end - start) / CLOCKS_PER_SEC;

            cout << "Time taken: " << timeTaken << " seconds\n";

            // print only small datasets (<100)
            if (n < 100) {
                cout << "Sorted list:\n";
                list.print();
            }
        }
        else {
            cout << "Invalid choice.\n";
        }
    }

    return 0;
}