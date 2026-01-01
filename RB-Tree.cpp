#include <iostream>
#include <limits>
using namespace std;

enum Color { RED, BLACK };

struct Node {
    int data;
    Color color;
    Node *left, *right, *parent;

    Node(int value) {
        data = value;
        color = RED;  // نود جدید همیشه قرمز است
        left = right = parent = nullptr;
    }
};

class RedBlackTree {
private:
    Node* root;
    Node* TNULL;  // نود تهی (NULL)

    void initializeNULLNode(Node* node, Node* parent) {
        node->data = 0;
        node->color = BLACK;
        node->parent = parent;
        node->left = nullptr;
        node->right = nullptr;
    }

    void leftRotate(Node* x) {
        Node* y = x->right;
        x->right = y->left;

        if (y->left != TNULL) {
            y->left->parent = x;
        }

        y->parent = x->parent;

        if (x->parent == nullptr) {
            root = y;
        } else if (x == x->parent->left) {
            x->parent->left = y;
        } else {
            x->parent->right = y;
        }

        y->left = x;
        x->parent = y;
    }

    void rightRotate(Node* x) {
        Node* y = x->left;
        x->left = y->right;

        if (y->right != TNULL) {
            y->right->parent = x;
        }

        y->parent = x->parent;

        if (x->parent == nullptr) {
            root = y;
        } else if (x == x->parent->right) {
            x->parent->right = y;
        } else {
            x->parent->left = y;
        }

        y->right = x;
        x->parent = y;
    }

    void fixInsert(Node* k) {
        Node* u;
        while (k->parent != nullptr && k->parent->color == RED) {
            if (k->parent == k->parent->parent->right) {
                u = k->parent->parent->left;
                if (u->color == RED) {
                    u->color = BLACK;
                    k->parent->color = BLACK;
                    k->parent->parent->color = RED;
                    k = k->parent->parent;
                } else {
                    if (k == k->parent->left) {
                        k = k->parent;
                        rightRotate(k);
                    }
                    k->parent->color = BLACK;
                    k->parent->parent->color = RED;
                    leftRotate(k->parent->parent);
                }
            } else {
                u = k->parent->parent->right;
                if (u->color == RED) {
                    u->color = BLACK;
                    k->parent->color = BLACK;
                    k->parent->parent->color = RED;
                    k = k->parent->parent;
                } else {
                    if (k == k->parent->right) {
                        k = k->parent;
                        leftRotate(k);
                    }
                    k->parent->color = BLACK;
                    k->parent->parent->color = RED;
                    rightRotate(k->parent->parent);
                }
            }
            if (k == root) break;
        }
        root->color = BLACK;
    }

    void fixDelete(Node* x) {
        Node* s;
        while (x != root && x->color == BLACK) {
            if (x == x->parent->left) {
                s = x->parent->right;
                if (s->color == RED) {
                    s->color = BLACK;
                    x->parent->color = RED;
                    leftRotate(x->parent);
                    s = x->parent->right;
                }

                if (s->left->color == BLACK && s->right->color == BLACK) {
                    s->color = RED;
                    x = x->parent;
                } else {
                    if (s->right->color == BLACK) {
                        s->left->color = BLACK;
                        s->color = RED;
                        rightRotate(s);
                        s = x->parent->right;
                    }
                    s->color = x->parent->color;
                    x->parent->color = BLACK;
                    s->right->color = BLACK;
                    leftRotate(x->parent);
                    x = root;
                }
            } else {
                s = x->parent->left;
                if (s->color == RED) {
                    s->color = BLACK;
                    x->parent->color = RED;
                    rightRotate(x->parent);
                    s = x->parent->left;
                }

                if (s->right->color == BLACK && s->left->color == BLACK) {
                    s->color = RED;
                    x = x->parent;
                } else {
                    if (s->left->color == BLACK) {
                        s->right->color = BLACK;
                        s->color = RED;
                        leftRotate(s);
                        s = x->parent->left;
                    }
                    s->color = x->parent->color;
                    x->parent->color = BLACK;
                    s->left->color = BLACK;
                    rightRotate(x->parent);
                    x = root;
                }
            }
        }
        x->color = BLACK;
    }

    void transplant(Node* u, Node* v) {
        if (u->parent == nullptr) {
            root = v;
        } else if (u == u->parent->left) {
            u->parent->left = v;
        } else {
            u->parent->right = v;
        }
        v->parent = u->parent;
    }

    Node* minimum(Node* node) {
        while (node->left != TNULL) {
            node = node->left;
        }
        return node;
    }

    void deleteNodeHelper(Node* node, int key) {
        Node* z = TNULL;
        Node* x, *y;

        while (node != TNULL) {
            if (node->data == key) {
                z = node;
            }
            if (node->data <= key) {
                node = node->right;
            } else {
                node = node->left;
            }
        }

        if (z == TNULL) {
            cout << "Key not found in the tree" << endl;
            return;
        }

        y = z;
        Color y_original_color = y->color;
        if (z->left == TNULL) {
            x = z->right;
            transplant(z, z->right);
        } else if (z->right == TNULL) {
            x = z->left;
            transplant(z, z->left);
        } else {
            y = minimum(z->right);
            y_original_color = y->color;
            x = y->right;
            if (y->parent == z) {
                x->parent = y;
            } else {
                transplant(y, y->right);
                y->right = z->right;
                y->right->parent = y;
            }
            transplant(z, y);
            y->left = z->left;
            y->left->parent = y;
            y->color = z->color;
        }
        delete z;
        if (y_original_color == BLACK) {
            fixDelete(x);
        }
    }

    void printTreeHelper(Node* root, string indent, bool last) {
        if (root != TNULL) {
            cout << indent;
            if (last) {
                cout << "R----";
                indent += "   ";
            } else {
                cout << "L----";
                indent += "|  ";
            }

            string sColor = (root->color == RED) ? "RED" : "BLACK";
            cout << root->data << "(" << sColor << ")" << endl;
            printTreeHelper(root->left, indent, false);
            printTreeHelper(root->right, indent, true);
        }
    }

    bool searchHelper(Node* node, int key) {
        if (node == TNULL) return false;
        if (key == node->data) return true;
        if (key < node->data) return searchHelper(node->left, key);
        return searchHelper(node->right, key);
    }

    int getHeightHelper(Node* node) {
        if (node == TNULL) return 0;
        int leftHeight = getHeightHelper(node->left);
        int rightHeight = getHeightHelper(node->right);
        return (leftHeight > rightHeight ? leftHeight : rightHeight) + 1;
    }

    int countNodesHelper(Node* node) {
        if (node == TNULL) return 0;
        return 1 + countNodesHelper(node->left) + countNodesHelper(node->right);
    }

public:
    RedBlackTree() {
        TNULL = new Node(0);
        TNULL->color = BLACK;
        TNULL->left = nullptr;
        TNULL->right = nullptr;
        root = TNULL;
    }

    void insert(int key) {
        Node* node = new Node(key);
        node->left = TNULL;
        node->right = TNULL;

        Node* y = nullptr;
        Node* x = this->root;

        while (x != TNULL) {
            y = x;
            if (node->data < x->data) {
                x = x->left;
            } else {
                x = x->right;
            }
        }

        node->parent = y;
        if (y == nullptr) {
            root = node;
        } else if (node->data < y->data) {
            y->left = node;
        } else {
            y->right = node;
        }

        if (node->parent == nullptr) {
            node->color = BLACK;
            return;
        }

        if (node->parent->parent == nullptr) {
            return;
        }

        fixInsert(node);
    }

    void remove(int data) {
        deleteNodeHelper(this->root, data);
    }

    bool search(int key) {
        return searchHelper(root, key);
    }

    void printTree() {
        if (root == TNULL) {
            cout << "Tree is empty!" << endl;
            return;
        }
        printTreeHelper(root, "", true);
    }

    int getHeight() {
        return getHeightHelper(root);
    }

    int countNodes() {
        return countNodesHelper(root);
    }

    bool isEmpty() {
        return root == TNULL;
    }

    int findMin() {
        if (isEmpty()) {
            cout << "Tree is empty!" << endl;
            return -1;
        }
        Node* current = root;
        while (current->left != TNULL) {
            current = current->left;
        }
        return current->data;
    }

    int findMax() {
        if (isEmpty()) {
            cout << "Tree is empty!" << endl;
            return -1;
        }
        Node* current = root;
        while (current->right != TNULL) {
            current = current->right;
        }
        return current->data;
    }
};

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void displayMenu() {
    cout << "\n========== RED-BLACK TREE MENU ==========" << endl;
    cout << "1. Insert node" << endl;
    cout << "2. Delete node" << endl;
    cout << "3. Search node" << endl;
    cout << "4. Display tree" << endl;
    cout << "5. Tree height" << endl;
    cout << "6. Node count" << endl;
    cout << "7. Find minimum" << endl;
    cout << "8. Find maximum" << endl;
    cout << "9. Check if empty" << endl;
    cout << "10. Exit" << endl;
    cout << "=========================================" << endl;
    cout << "Enter your choice (1-10): ";
}

int main() {
    RedBlackTree rbt;
    bool running = true;

    cout << "====================================" << endl;
    cout << "    RED-BLACK TREE IMPLEMENTATION   " << endl;
    cout << "====================================" << endl;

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

        int value;

        switch (choice) {
            case 1: {
                cout << "\nINSERT NODE" << endl;
                cout << "Enter value to insert: ";
                cin >> value;

                if (cin.fail()) {
                    cout << "Error: Invalid input!" << endl;
                    clearInput();
                } else {
                    rbt.insert(value);
                    cout << "Success: Value " << value << " inserted!" << endl;
                }
                break;
            }

            case 2: {
                cout << "\nDELETE NODE" << endl;
                cout << "Enter value to delete: ";
                cin >> value;

                if (cin.fail()) {
                    cout << "Error: Invalid input!" << endl;
                    clearInput();
                } else {
                    if (rbt.search(value)) {
                        rbt.remove(value);
                        cout << "Success: Value " << value << " deleted!" << endl;
                    } else {
                        cout << "Error: Value " << value << " not found!" << endl;
                    }
                }
                break;
            }

            case 3: {
                cout << "\nSEARCH NODE" << endl;
                cout << "Enter value to search: ";
                cin >> value;

                if (cin.fail()) {
                    cout << "Error: Invalid input!" << endl;
                    clearInput();
                } else {
                    bool found = rbt.search(value);
                    cout << "Result: Value " << value << " is "
                         << (found ? "FOUND" : "NOT FOUND") << endl;
                }
                break;
            }

            case 4: {
                cout << "\nRED-BLACK TREE STRUCTURE:" << endl;
                cout << "========================" << endl;
                rbt.printTree();
                cout << "========================" << endl;
                cout << "RED: Red node, BLACK: Black node" << endl;
                break;
            }

            case 5: {
                cout << "\nTREE HEIGHT" << endl;
                int height = rbt.getHeight();
                cout << "Tree height: " << height << endl;
                break;
            }

            case 6: {
                cout << "\nNODE COUNT" << endl;
                int count = rbt.countNodes();
                cout << "Total nodes: " << count << endl;
                break;
            }

            case 7: {
                cout << "\nFIND MINIMUM" << endl;
                int min = rbt.findMin();
                if (min != -1) {
                    cout << "Minimum value: " << min << endl;
                }
                break;
            }

            case 8: {
                cout << "\nFIND MAXIMUM" << endl;
                int max = rbt.findMax();
                if (max != -1) {
                    cout << "Maximum value: " << max << endl;
                }
                break;
            }

            case 9: {
                cout << "\nCHECK IF EMPTY" << endl;
                if (rbt.isEmpty()) {
                    cout << "Tree is EMPTY." << endl;
                } else {
                    cout << "Tree is NOT empty." << endl;
                }
                break;
            }

            case 10: {
                cout << "\nThank you for using the Red-Black Tree program!" << endl;
                cout << "Exiting..." << endl;
                running = false;
                break;
            }

            default: {
                cout << "Invalid choice! Please enter a number between 1 and 10." << endl;
                break;
            }
        }

        if (running) {
            cout << "\nPress Enter to continue...";
            cin.get();
        }
    }

    return 0;
}
