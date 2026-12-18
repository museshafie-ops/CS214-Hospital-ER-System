#include <iostream>
#include <fstream>
#include <string>

using namespace std;

const int MAX_SIZE = 100;

struct Patient {
    int id;
    string name;
    int severity;   // 1 to 10 (6-10 goes to Priority Queue, 1-5 goes to Regular Queue)
    string condition;
};

// ==========================================
// 1. COVERED STRUCTURE: QUEUE (Regular FIFO)
// ==========================================
class PatientQueue {
private:
    Patient arr[MAX_SIZE];
    int front;
    int rear;
    int count;

public:
    PatientQueue() {
        front = 0;
        rear = -1;
        count = 0;
    }

    bool isEmpty() { return count == 0; }
    bool isFull() { return count == MAX_SIZE; }
    int size() { return count; }

    void enqueue(Patient p) {
        if (isFull()) {
            cout << "Regular Queue is full!\n";
            return;
        }
        rear = (rear + 1) % MAX_SIZE;
        arr[rear] = p;
        count++;
    }

    Patient dequeue() {
        Patient empty = {-1, "", 0, ""};
        if (isEmpty()) return empty;
        Patient p = arr[front];
        front = (front + 1) % MAX_SIZE;
        count--;
        return p;
    }

    Patient* searchById(int id) {
        for (int i = 0; i < count; i++) {
            int idx = (front + i) % MAX_SIZE;
            if (arr[idx].id == id) return &arr[idx];
        }
        return NULL;
    }

    bool deleteById(int id) {
        if (isEmpty()) return false;
        int foundIndex = -1;
        for (int i = 0; i < count; i++) {
            int idx = (front + i) % MAX_SIZE;
            if (arr[idx].id == id) {
                foundIndex = i;
                break;
            }
        }
        if (foundIndex == -1) return false;

        for (int i = foundIndex; i < count - 1; i++) {
            int curr = (front + i) % MAX_SIZE;
            int next = (front + i + 1) % MAX_SIZE;
            arr[curr] = arr[next];
        }
        rear = (rear - 1 + MAX_SIZE) % MAX_SIZE;
        count--;
        return true;
    }

    void display() {
        if (isEmpty()) {
            cout << "  [No regular patients waiting]\n";
            return;
        }
        for (int i = 0; i < count; i++) {
            int idx = (front + i) % MAX_SIZE;
            cout << "  ID: " << arr[idx].id
                 << " | Name: " << arr[idx].name
                 << " | Severity: " << arr[idx].severity
                 << " | Condition: " << arr[idx].condition << "\n";
        }
    }

    Patient getAt(int i) {
        return arr[(front + i) % MAX_SIZE];
    }

    void clear() {
        front = 0;
        rear = -1;
        count = 0;
    }
};

// ==========================================
// 2. COVERED STRUCTURE: STACK (Undo History)
// ==========================================
class DischargeStack {
private:
    Patient arr[MAX_SIZE];
    int top;

public:
    DischargeStack() {
        top = -1;
    }

    bool isEmpty() { return top == -1; }
    bool isFull() { return top == MAX_SIZE - 1; }

    void push(Patient p) {
        if (isFull()) {
            cout << "Discharge history stack is full!\n";
            return;
        }
        arr[++top] = p;
    }

    Patient pop() {
        Patient empty = {-1, "", 0, ""};
        if (isEmpty()) return empty;
        return arr[top--];
    }

    void display() {
        if (isEmpty()) {
            cout << "  [No discharged patients in history]\n";
            return;
        }
        for (int i = top; i >= 0; i--) {
            cout << "  ID: " << arr[i].id
                 << " | Name: " << arr[i].name
                 << " | Severity: " << arr[i].severity
                 << " | Condition: " << arr[i].condition << "\n";
        }
    }
};

// ======================================================
// 3. NEW STRUCTURE: PRIORITY QUEUE (Custom Max-Heap)
// ======================================================
class EmergencyPriorityQueue {
private:
    Patient heap[MAX_SIZE];
    int heapSize;

    void heapifyUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;
            if (heap[index].severity > heap[parent].severity) {
                Patient temp = heap[index];
                heap[index] = heap[parent];
                heap[parent] = temp;
                index = parent;
            } else {
                break;
            }
        }
    }

    void heapifyDown(int index) {
        while (true) {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int largest = index;

            if (left < heapSize && heap[left].severity > heap[largest].severity)
                largest = left;
            if (right < heapSize && heap[right].severity > heap[largest].severity)
                largest = right;

            if (largest != index) {
                Patient temp = heap[index];
                heap[index] = heap[largest];
                heap[largest] = temp;
                index = largest;
            } else {
                break;
            }
        }
    }

public:
    EmergencyPriorityQueue() {
        heapSize = 0;
    }

    bool isEmpty() { return heapSize == 0; }
    int size() { return heapSize; }

    void insert(Patient p) {
        if (heapSize >= MAX_SIZE) {
            cout << "Emergency Priority Queue is full!\n";
            return;
        }
        heap[heapSize] = p;
        heapifyUp(heapSize);
        heapSize++;
    }

    Patient extractMax() {
        Patient empty = {-1, "", 0, ""};
        if (isEmpty()) return empty;
        Patient maxPatient = heap[0];
        heap[0] = heap[heapSize - 1];
        heapSize--;
        heapifyDown(0);
        return maxPatient;
    }

    Patient* searchById(int id) {
        for (int i = 0; i < heapSize; i++) {
            if (heap[i].id == id) return &heap[i];
        }
        return NULL;
    }

    bool deleteById(int id) {
        int index = -1;
        for (int i = 0; i < heapSize; i++) {
            if (heap[i].id == id) {
                index = i;
                break;
            }
        }
        if (index == -1) return false;

        heap[index] = heap[heapSize - 1];
        heapSize--;
        heapifyDown(index);
        heapifyUp(index);
        return true;
    }

    void rebuildHeap() {
        for (int i = (heapSize / 2) - 1; i >= 0; i--) {
            heapifyDown(i);
        }
    }

    void display() {
        if (isEmpty()) {
            cout << "  [No critical emergency patients]\n";
            return;
        }
        for (int i = 0; i < heapSize; i++) {
            cout << "  ID: " << heap[i].id
                 << " | Name: " << heap[i].name
                 << " | Severity: " << heap[i].severity
                 << " | Condition: " << heap[i].condition << "\n";
        }
    }

    Patient getAt(int i) { return heap[i]; }
    void clear() { heapSize = 0; }
};

// ==========================================
// FILE HANDLING & SYSTEM CONTROLLER
// ==========================================
class HospitalERSystem {
private:
    EmergencyPriorityQueue criticalPQ;
    PatientQueue regularQueue;
    DischargeStack historyStack;
    const string filename = "er_patients.txt";

public:
    void saveToFile() {
        ofstream outFile(filename);
        if (!outFile) {
            cout << "Error opening file for saving!\n";
            return;
        }
        for (int i = 0; i < criticalPQ.size(); i++) {
            Patient p = criticalPQ.getAt(i);
            outFile << p.id << "|" << p.name << "|" << p.severity << "|" << p.condition << "\n";
        }
        for (int i = 0; i < regularQueue.size(); i++) {
            Patient p = regularQueue.getAt(i);
            outFile << p.id << "|" << p.name << "|" << p.severity << "|" << p.condition << "\n";
        }
        outFile.close();
    }

    void loadFromFile() {
        ifstream inFile(filename);
        if (!inFile) return; // File does not exist yet on first run

        criticalPQ.clear();
        regularQueue.clear();

        string line;
        while (getline(inFile, line)) {
            if (line.empty()) continue;
            size_t p1 = line.find('|');
            size_t p2 = line.find('|', p1 + 1);
            size_t p3 = line.find('|', p2 + 1);

            Patient p;
            p.id = stoi(line.substr(0, p1));
            p.name = line.substr(p1 + 1, p2 - p1 - 1);
            p.severity = stoi(line.substr(p2 + 1, p3 - p2 - 1));
            p.condition = line.substr(p3 + 1);

            if (p.severity >= 6) criticalPQ.insert(p);
            else regularQueue.enqueue(p);
        }
        inFile.close();
    }

    void addPatient() {
        Patient p;
        cout << "Enter Patient ID: ";
        cin >> p.id;

        if (criticalPQ.searchById(p.id) != NULL || regularQueue.searchById(p.id) != NULL) {
            cout << "Error: Patient with ID " << p.id << " already exists!\n";
            return;
        }

        cin.ignore();
        cout << "Enter Patient Name: ";
        getline(cin, p.name);
        cout << "Enter Severity (1-5 Regular, 6-10 Critical): ";
        cin >> p.severity;
        cin.ignore();
        cout << "Enter Condition: ";
        getline(cin, p.condition);

        if (p.severity >= 6) {
            criticalPQ.insert(p);
            cout << "Added to Emergency Priority Queue.\n";
        } else {
            regularQueue.enqueue(p);
            cout << "Added to Regular Waiting Queue.\n";
        }
        saveToFile();
    }

    void searchPatient() {
        int id;
        cout << "Enter Patient ID to search: ";
        cin >> id;

        Patient* p = criticalPQ.searchById(id);
        if (p != NULL) {
            cout << "Found in Critical Priority Queue -> Name: " << p->name
                 << " | Severity: " << p->severity << " | Condition: " << p->condition << "\n";
            return;
        }

        p = regularQueue.searchById(id);
        if (p != NULL) {
            cout << "Found in Regular Queue -> Name: " << p->name
            << " | Severity: " << p->severity << " | Condition: " << p->condition << "\n";
return;
}
cout << "Patient with ID " << id << " not found.\n";
}
void editPatient() {
int id;
cout << "Enter Patient ID to edit: ";
cin >> id;
Patient* p = criticalPQ.searchById(id);
bool wasCritical = true;
if (p == NULL) {
p = regularQueue.searchById(id);
wasCritical = false;
}
if (p == NULL) {
cout << "Patient not found.\n";
return;
}
Patient updated = *p;
cin.ignore();
cout << "Enter New Name (current: " << updated.name << "): ";
getline(cin, updated.name);
cout << "Enter New Severity (1-10, current: " << updated.severity << "): ";
cin >> updated.severity;
cin.ignore();
cout << "Enter New Condition (current: " << updated.condition << "): ";
getline(cin, updated.condition);
// Remove old record and re-insert into proper structure based on updated severity
if (wasCritical) criticalPQ.deleteById(id);
else regularQueue.deleteById(id);
if (updated.severity >= 6) criticalPQ.insert(updated);
else regularQueue.enqueue(updated);
saveToFile();
cout << "Patient record updated successfully.\n";
}
void deletePatient() {
int id;
cout << "Enter Patient ID to delete: ";
cin >> id;
if (criticalPQ.deleteById(id) || regularQueue.deleteById(id)) {
saveToFile();
cout << "Patient deleted successfully.\n";
} else {
cout << "Patient ID not found.\n";
}
}
void treatNextPatient() {
Patient treated;
if (!criticalPQ.isEmpty()) {
treated = criticalPQ.extractMax();
cout << "Treating CRITICAL Patient -> ID: " << treated.id << " (" << treated.name << ")\n";
} else if (!regularQueue.isEmpty()) {
treated = regularQueue.dequeue();
cout << "Treating REGULAR Patient -> ID: " << treated.id << " (" << treated.name << ")\n";
} else {
cout << "No patients waiting in either queue.\n";
return;
}
historyStack.push(treated);
saveToFile();
}
void undoLastDischarge() {
if (historyStack.isEmpty()) {
cout << "Nothing to undo.\n";
return;
}
Patient restored = historyStack.pop();
if (restored.severity >= 6) criticalPQ.insert(restored);
else regularQueue.enqueue(restored);
saveToFile();
cout << "Restored Patient ID " << restored.id << " (" << restored.name << ") back to waiting list.\n";
}
void printAll() {
cout << "\n--- CRITICAL PATIENTS (Priority Queue - Max Heap) ---\n";
criticalPQ.display();
cout << "\n--- REGULAR PATIENTS (Standard FIFO Queue) ---\n";
regularQueue.display();
cout << "\n--- RECENTLY DISCHARGED (LIFO Stack) ---\n";
historyStack.display();
}
};
int main() {
HospitalERSystem er;
er.loadFromFile();
int choice = 0;
while (choice != 8) {
cout << "\n========================================\n";
cout << "   HOSPITAL ER MANAGEMENT SYSTEM\n";
cout << "========================================\n";
cout << "1. Add Patient\n";
cout << "2. Edit Patient\n";
cout << "3. Delete Patient\n";
cout << "4. Search Patient\n";
cout << "5. Print All Lists (PQ, Queue, Stack)\n";
cout << "6. Treat / Discharge Next Patient\n";
cout << "7. Undo Last Discharge (Stack Pop)\n";
cout << "8. Exit\n";
cout << "Enter choice: ";
cin >> choice;
switch (choice) {
case 1: er.addPatient(); break;
case 2: er.editPatient(); break;
case 3: er.deletePatient(); break;
case 4: er.searchPatient(); break;
case 5: er.printAll(); break;
case 6: er.treatNextPatient(); break;
case 7: er.undoLastDischarge(); break;
case 8:
er.saveToFile();
cout << "Data saved to er_patients.txt. Exiting...\n";
break;
default:
cout << "Invalid choice. Try again.\n";
}
}
return 0;
}
