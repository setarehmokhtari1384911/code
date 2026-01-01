#include <iostream>
#include <limits>
#include <iomanip>
using namespace std;

class MaxHeap {
private:
    int* heapArray;
    int capacity;
    int heapSize;
    void swap(int& a, int& b) {
        int temp = a;
        a = b;
        b = temp;
    }

    void heapifyUp(int index) {
        int parent = (index - 1) / 2;

        while (index > 0 && heapArray[index] > heapArray[parent]) {
            swap(heapArray[index], heapArray[parent]);
            index = parent;
            parent = (index - 1) / 2;
        }
    }
    void heapifyDown(int index) {
        int largest = index;
        int leftChild = 2 * index + 1;
        int rightChild = 2 * index + 2;

        if (leftChild < heapSize && heapArray[leftChild] > heapArray[largest]) {
            largest = leftChild;
        }
        if (rightChild < heapSize && heapArray[rightChild] > heapArray[largest]) {
            largest = rightChild;
        }
        if (largest != index) {
            swap(heapArray[index], heapArray[largest]);
            heapifyDown(largest);
        }
    }
    void printHeapTree(int index, int level, int spaces) {
        if (index >= heapSize) return;
        printHeapTree(2 * index + 2, level + 1, spaces);
        cout << endl;
        for (int i = 0; i < level * spaces; i++) {
            cout << " ";
        }
        cout << heapArray[index];
        printHeapTree(2 * index + 1, level + 1, spaces);
    }
public:
    MaxHeap(int cap = 20) {
        capacity = cap;
        heapSize = 0;
        heapArray = new int[capacity];
    }
    ~MaxHeap() {
        delete[] heapArray;
    }
    void insert(int value) {
        if (heapSize == capacity) {
            cout << "Heap is full! Cannot insert " << value << endl;
            return;
        }
        heapArray[heapSize] = value;
        heapifyUp(heapSize);
        heapSize++;
        cout << value << " inserted into heap." << endl;
    }
    int extractMax() {
        if (heapSize <= 0) {
            cout << "Heap is empty!" << endl;
            return -1;
        }

        if (heapSize == 1) {
            heapSize--;
            return heapArray[0];
        }

        int root = heapArray[0];
        heapArray[0] = heapArray[heapSize - 1];
        heapSize--;
        heapifyDown(0);

        return root;
    }
    int getMax() {
        if (heapSize <= 0) {
            cout << "Heap is empty!" << endl;
            return -1;
        }
        return heapArray[0];
    }
    bool isEmpty() {
        return heapSize == 0;
    }
    int getSize() {
        return heapSize;
    }
    int getCapacity() {
        return capacity;
    }
    bool search(int value) {
        for (int i = 0; i < heapSize; i++) {
            if (heapArray[i] == value) {
                return true;
            }
        }
        return false;
    }
    void displayArray() {
        if (heapSize == 0) {
            cout << "Heap: [] (Empty)" << endl;
            return;
        }
        cout << "Heap array: [";
        for (int i = 0; i < heapSize; i++) {
            cout << heapArray[i];
            if (i < heapSize - 1) cout << ", ";
        }
        cout << "]" << endl;

        cout << "Heap size: " << heapSize << "/" << capacity << endl;
    }
    void displayTree() {
        if (heapSize == 0) {
            cout << "Heap is empty!" << endl;
            return;
        }
        cout << "\nHeap Tree Structure (Max Heap):" << endl;
        cout << "===============================" << endl;
        int levels = 0;
        int temp = heapSize;
        while (temp > 0) {
            temp /= 2;
            levels++;
        }
        int index = 0;
        for (int level = 0; level < levels && index < heapSize; level++) {
            int nodesInLevel = 1 << level; // 2^level
            int spaces = (1 << (levels - level)) - 1;
            for (int i = 0; i < spaces / 2; i++) {
                cout << "   ";
            }
            for (int i = 0; i < nodesInLevel && index < heapSize; i++) {
                cout << setw(3) << heapArray[index++];
                if (i < nodesInLevel - 1 && index < heapSize) {
                    for (int j = 0; j < spaces; j++) {
                        cout << "   ";
                    }
                }
            }
            cout << endl << endl;
        }
        cout << "===============================" << endl;
    }
    void displaySimpleTree() {
        if (heapSize == 0) {
            cout << "Heap is empty!" << endl;
            return;
        }
        cout << "\nHeap Tree:" << endl;
        printHeapTree(0, 0, 4);
        cout << endl << endl;
    }
    void heapSort() {
        if (heapSize == 0) {
            cout << "Heap is empty!" << endl;
            return;
        }
        cout << "Heap Sort (Ascending Order):" << endl;
        cout << "Original heap: ";
        displayArray();

        int* tempArray = new int[heapSize];
        for (int i = 0; i < heapSize; i++) {
            tempArray[i] = heapArray[i];
        }
        int tempSize = heapSize;

        cout << "Sorted array: [";
        for (int i = 0; i < tempSize; i++) {
            cout << extractMax();
            if (i < tempSize - 1) cout << ", ";
        }
        cout << "]" << endl;

        for (int i = 0; i < tempSize; i++) {
            heapArray[i] = tempArray[i];
        }
        heapSize = tempSize;
        delete[] tempArray;

        for (int i = (heapSize / 2) - 1; i >= 0; i--) {
            heapifyDown(i);
        }
    }
    void clear() {
        heapSize = 0;
        cout << "Heap cleared!" << endl;
    }
};

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void displayMenu() {
    cout << "\n==========================================" << endl;
    cout << "           MAX HEAP OPERATIONS            " << endl;
    cout << "==========================================" << endl;
    cout << "1.  Insert element" << endl;
    cout << "2.  Extract maximum element" << endl;
    cout << "3.  Get maximum element (peek)" << endl;
    cout << "4.  Display heap as array" << endl;
    cout << "5.  Display heap as tree" << endl;
    cout << "6.  Check if heap is empty" << endl;
    cout << "7.  Get current heap size" << endl;
    cout << "8. Search for element" << endl;
    cout << "9. Perform Heap Sort" << endl;
    cout << "10. Clear heap" << endl;
    cout << "11. Exit" << endl;
    cout << "==========================================" << endl;
    cout << "Enter your choice (1-11): ";
}
int main() {
    cout << "==========================================" << endl;
    cout << "       MAX HEAP IMPLEMENTATION            " << endl;
    cout << "==========================================" << endl;

    int capacity;
    do {
    cout << "\nEnter heap capacity (5-50): ";
    if (!(cin >> capacity) || capacity < 5 || capacity > 50) {
        cout << "Invalid input! Enter 5-50." << endl;
        clearInput();
    } else {
        break;
    }
} while (true);
clearInput();

    MaxHeap heap(capacity);
    cout << "\nMax Heap created with capacity " << capacity << "!" << endl;
    cout << "Properties: Each parent node is greater than or equal to its children." << endl;

    int choice, value;
    bool running = true;

    while (running) {
        displayMenu();
        if (!(cin >> choice)) {
            cout << "Invalid input! Please enter a number between 1 and 13." << endl;
            clearInput();
            continue;
        }
        clearInput();
        switch (choice) {
            case 1: {
                cout << "Enter value to insert: ";
                if (!(cin >> value)) {
                    cout << "Invalid input! Please enter a number." << endl;
                    clearInput();
                } else {
                    heap.insert(value);
                }
                break;
            }

            case 2: {
                int maxValue = heap.extractMax();
                if (maxValue != -1) {
                    cout << "Maximum element extracted: " << maxValue << endl;
                }
                break;
            }

            case 3: {
                int maxValue = heap.getMax();
                if (maxValue != -1) {
                    cout << "Maximum element: " << maxValue << endl;
                }
                break;
            }

            case 4:
                heap.displayArray();
                break;

            case 5:
                heap.displayTree();
                break;

            case 6:
                if (heap.isEmpty()) {
                    cout << "Heap is EMPTY." << endl;
                } else {
                    cout << "Heap is NOT empty." << endl;
                }
                break;

            case 7:
                cout << "Current heap size: " << heap.getSize() << endl;
                break;

            case 8: {
                if (heap.isEmpty()) {
                    cout << "Heap is empty! Cannot search." << endl;
                    break;
                }
                cout << "Enter value to search: ";
                if (!(cin >> value)) {
                    cout << "Invalid input!" << endl;
                    clearInput();
                    break;
                }
                if (heap.search(value)) {
                    cout << value << " found in heap." << endl;
                } else {
                    cout << value << " not found in heap." << endl;
                }
                break;
            }

            case 9:
                heap.heapSort();
                break;

            case 10:
                heap.clear();
                break;

            case 11:
                cout << "\nThank you for using Max Heap Program!" << endl;
                cout << "Exiting..." << endl;
                running = false;
                break;

            default:
                cout << "Invalid choice! Please enter a number between 1 and 13." << endl;
                break;
        }
        if (running && choice >= 1 && choice <= 3 && !heap.isEmpty()) {
            cout << "\nCurrent heap status:" << endl;
            heap.displayArray();
        }
    }
    return 0;
}

