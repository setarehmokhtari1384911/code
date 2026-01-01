#include <iostream>
#include <limits>
using namespace std;

class Queue {
private:
    int capacity;
    int* queue;
    int front;
    int rear;
    int size;

public:
    Queue(int cap = 10) {
        capacity = cap;
        queue = new int[capacity];
        front = 0;
        rear = -1;
        size = 0;
    }

    ~Queue() {
        delete[] queue;
    }

    void enqueue(int item) {
        if (isFull()) {
            cout << "Queue is full! Cannot enqueue " << item << endl;
            return;
        }
        rear = (rear + 1) % capacity;
        queue[rear] = item;
        size++;
        cout << "Added " << item << " to queue." << endl;
    }

    int dequeue() {
        if (isEmpty()) {
            cout << "Queue is empty! Cannot dequeue." << endl;
            return -1;
        }
        int item = queue[front];
        front = (front + 1) % capacity;
        size--;
        cout << "Removed " << item << " from queue." << endl;
        return item;
    }

    int peek() {
        if (isEmpty()) {
            cout << "Queue is empty! No front element." << endl;
            return -1;
        }
        return queue[front];
    }

    bool isEmpty() {
        return size == 0;
    }

    bool isFull() {
        return size == capacity;
    }

    int getSize() {
        return size;
    }

    int getCapacity() {
        return capacity;
    }

    void display() {
        if (isEmpty()) {
            cout << "Queue: [] (Empty)" << endl;
            return;
        }
        cout << "Queue: [";
        for (int i = 0; i < size; i++) {
            int index = (front + i) % capacity;
            cout << queue[index];
            if (i < size - 1) cout << ", ";
        }
        cout << "]" << endl;
        cout << "Size: " << size << "/" << capacity << endl;
        cout << "Front: " << front << ", Rear: " << rear << endl;
    }
};

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void displayMenu() {
    cout << "\n========== QUEUE MENU ==========" << endl;
    cout << "1. Enqueue (Add element)" << endl;
    cout << "2. Dequeue (Remove element)" << endl;
    cout << "3. Peek (View front element)" << endl;
    cout << "4. Display queue" << endl;
    cout << "5. Check if empty" << endl;
    cout << "6. Check if full" << endl;
    cout << "7. Get current size" << endl;
    cout << "8. Get capacity" << endl;
    cout << "9. Exit" << endl;
    cout << "===============================" << endl;
    cout << "Enter your choice (1-9): ";
}

int main() {
    int capacity;

    cout << "====================================" << endl;
    cout << "    CIRCULAR QUEUE IMPLEMENTATION   " << endl;
    cout << "====================================" << endl;

    while (true) {
        cout << "\nEnter the capacity of the queue (1-100): ";
        cin >> capacity;

        if (cin.fail() || capacity <= 0 || capacity > 100) {
            cout << "Invalid input! Please enter a number between 1 and 100." << endl;
            clearInput();
        } else {
            clearInput();
            break;
        }
    }

    Queue q(capacity);

    cout << "\nQueue created with capacity " << capacity << "!" << endl;
    cout << "Queue operations are now circular." << endl;

    bool running = true;

    while (running) {
        displayMenu();

        int choice;
        cin >> choice;

        if (cin.fail()) {
            cout << "Invalid input! Please enter a number." << endl;
            clearInput();
            continue;
        }

        clearInput();

        switch (choice) {
            case 1: {
                int value;
                cout << "Enter value to enqueue: ";
                cin >> value;

                if (cin.fail()) {
                    cout << "Invalid input! Please enter a number." << endl;
                    clearInput();
                } else {
                    q.enqueue(value);
                }
                break;
            }

            case 2: {
                int dequeuedValue = q.dequeue();
                if (dequeuedValue != -1) {
                    cout << "Dequeued value: " << dequeuedValue << endl;
                }
                break;
            }

            case 3: {
                int frontValue = q.peek();
                if (frontValue != -1) {
                    cout << "Front element: " << frontValue << endl;
                }
                break;
            }

            case 4: {

                q.display();
                break;
            }

            case 5: {

                if (q.isEmpty()) {
                    cout << "Queue is EMPTY." << endl;
                } else {
                    cout << "Queue is NOT empty." << endl;
                }
                break;
            }

            case 6: {
                if (q.isFull()) {
                    cout << "Queue is FULL." << endl;
                } else {
                    cout << "Queue is NOT full." << endl;
                }
                break;
            }

            case 7: {
                cout << "Current size: " << q.getSize() << endl;
                break;
            }

            case 8: {
                cout << "Queue capacity: " << q.getCapacity() << endl;
                break;
            }

            case 9: {
                cout << "\nThank you for using the Queue program!" << endl;
                cout << "Exiting..." << endl;
                running = false;
                break;
            }

            default: {
                cout << "Invalid choice! Please enter a number between 1 and 9." << endl;
                break;
            }
        }

        if (running && choice != 4) {
            q.display();
        }

        cout << "\nPress Enter to continue...";
        cin.get(); //
    }

    return 0;
}
