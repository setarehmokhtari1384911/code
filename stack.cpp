#include <iostream>
#include <limits>
using namespace std;

class IntStack {
private:
    int capacity;
    int top;
    int* stack;

public:
    IntStack(int cap = 10) {
        capacity = cap;
        top = -1;
        stack = new int[capacity];
    }

    ~IntStack() {
        delete[] stack;
    }

    void push(int item) {
        if (isFull()) {
            cout << "Error: Stack is full! "<< endl;
            return;
        }
        stack[++top] = item;
    }

    int pop() {
        if (isEmpty()) {
            cout << "Error: Stack is empty!" << endl;
            return -1;
        }
        int item = stack[top--];
    }

    int peek() {
        if (isEmpty()) {
            cout << "Stack is empty! No top element." << endl;
            return -1;
        }
        return stack[top];
    }

    bool isEmpty() {
        return top == -1;
    }

    bool isFull() {
        return top == capacity - 1;
    }

    int getSize() {
        return top + 1;
    }

    int getCapacity() {
        return capacity;
    }

    void display() {
        if (isEmpty()) {
            cout << "Stack: [] (Empty)" << endl;
            return;
        }

        cout << "\nStack (Top to Bottom):" << endl;
        cout << "+-----+" << endl;
        for (int i = top; i >= 0; i--) {
            cout << "| ";
            if (stack[i] < 10) cout << " ";
            cout << stack[i] << "  |";
            if (i == top) cout << " <-- TOP";
            cout << endl;
            cout << "+-----+" << endl;
        }
        cout << "Size: " << getSize() << "/" << capacity << endl;
    }

    void displaySimple() {
        if (isEmpty()) {
            cout << "Stack: []" << endl;
            return;
        }
        cout << "Stack: [";
        for (int i = 0; i <= top; i++) {
            cout << stack[i];
            if (i < top) cout << ", ";
        }
        cout << "]" << endl;
    }

    void clear() {
        top = -1;
        cout << "Stack cleared!" << endl;
    }

    int search(int item) {
        for (int i = top; i >= 0; i--) {
            if (stack[i] == item) {
                return top - i + 1;
            }
        }
        return -1;
    }
};

void clearInput() {
    cin.clear();
    cin.ignore(1000, '\n');
}

void displayMenu() {
    cout << "\n=================================" << endl;
    cout << "        STACK OPERATIONS         " << endl;
    cout << "=================================" << endl;
    cout << "1. Push (Add element)" << endl;
    cout << "2. Pop (Remove top element)" << endl;
    cout << "3. Peek (View top element)" << endl;
    cout << "4. Display stack (Visual)" << endl;
    cout << "5. Display stack (Simple)" << endl;
    cout << "6. Check if empty" << endl;
    cout << "7. Check if full" << endl;
    cout << "8. Get current size" << endl;
    cout << "9. Get capacity" << endl;
    cout << "10. Search for element" << endl;
    cout << "11. Clear stack" << endl;
    cout << "12. Exit" << endl;
    cout << "=================================" << endl;
    cout << "Enter your choice (1-12): ";
}

int main() {
    cout << "=================================" << endl;
    cout << "   STACK IMPLEMENTATION PROGRAM  " << endl;
    cout << "=================================" << endl;

    int capacity;

    while (true) {
        cout << "\nEnter stack capacity (1-50): ";
        cin >> capacity;

        if (cin.fail() || capacity <= 0 || capacity > 50) {
            cout << "Invalid! Enter a number 1-50." << endl;
            clearInput();
        } else {
            break;
        }
    }

    IntStack myStack(capacity);
    cout << "\nStack created with capacity " << capacity << "!\n" << endl;

    int choice;
    bool running = true;

    while (running) {
        displayMenu();

        if (!(cin >> choice)) {
            cout << "Invalid input! Enter a number 1-12." << endl;
            clearInput();
            continue;
        }

        switch (choice) {
            case 1: {
                int value;
                cout << "Enter value to push: ";
                if (!(cin >> value)) {
                    cout << "Invalid input!" << endl;
                    clearInput();
                } else {
                    myStack.push(value);
                }
                break;
            }

            case 2: {
                int popped = myStack.pop();
                if (popped != -1) {
                    cout << "Popped value: " << popped << endl;
                }
                break;
            }

            case 3: {
                if (!myStack.isEmpty()) {
                    cout << "Top element: " << myStack.peek() << endl;
                }
                break;
            }

            case 4:
                myStack.display();
                break;

            case 5:
                myStack.displaySimple();
                break;

            case 6:
                if (myStack.isEmpty()) {
                    cout << "Stack is EMPTY." << endl;
                } else {
                    cout << "Stack is NOT empty." << endl;
                }
                break;

            case 7:
                if (myStack.isFull()) {
                    cout << "Stack is FULL." << endl;
                } else {
                    cout << "Stack is NOT full." << endl;
                }
                break;

            case 8:
                cout << "Current size: " << myStack.getSize() << endl;
                break;

            case 9:
                cout << "Stack capacity: " << myStack.getCapacity() << endl;
                break;

            case 10: {
                if (myStack.isEmpty()) {
                    cout << "Stack is empty! Cannot search." << endl;
                    break;
                }

                int value;
                cout << "Enter value to search: ";
                if (!(cin >> value)) {
                    cout << "Invalid input!" << endl;
                    clearInput();
                    break;
                }

                int pos = myStack.search(value);
                if (pos != -1) {
                    cout << "Found at position " << pos << " from top" << endl;
                } else {
                    cout << "Not found in stack" << endl;
                }
                break;
            }

            case 11:
                myStack.clear();
                break;

            case 12:
                cout << "\nThank you for using Stack Program!" << endl;
                cout << "Goodbye!" << endl;
                running = false;
                break;

            default:
                cout << "Invalid choice! Enter 1-12." << endl;
                break;
        }

        if (running && choice >= 1 && choice <= 3) {
            cout << "\nCurrent stack status:" << endl;
            myStack.displaySimple();
        }
    }

    return 0;
}
