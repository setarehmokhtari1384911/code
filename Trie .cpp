#include <iostream>
#include <string>
#include <cctype>
#include <limits>

using namespace std;

const int ALPHABET_SIZE = 26;

class TrieNode {
public:
    TrieNode* children[ALPHABET_SIZE];
    bool isEndOfWord;

    TrieNode() {
        isEndOfWord = false;
        for (int i = 0; i < ALPHABET_SIZE; ++i) {
            children[i] = nullptr;
        }
    }
};

class Trie {
private:
    TrieNode* root;

    TrieNode* removeHelper(TrieNode* node, const string& key, int depth) {
        if (node == nullptr) return nullptr;

        if (depth == key.length()) {
            if (node->isEndOfWord) {
                node->isEndOfWord = false;
            }

            bool hasChildren = false;
            for (int i = 0; i < ALPHABET_SIZE; ++i) {
                if (node->children[i] != nullptr) {
                    hasChildren = true;
                    break;
                }
            }

            if (!hasChildren) {
                delete node;
                return nullptr;
            }
            return node;
        }

        int index = key[depth] - 'a';
        node->children[index] = removeHelper(node->children[index], key, depth + 1);

        bool hasChildren = false;
        for (int i = 0; i < ALPHABET_SIZE; ++i) {
            if (node->children[i] != nullptr) {
                hasChildren = true;
                break;
            }
        }

        if (!hasChildren && !node->isEndOfWord) {
            delete node;
            return nullptr;
        }

        return node;
    }

    void displayTreeHelper(TrieNode* node, int level, char ch) const {
        if (node == nullptr) return;

        for (int i = 0; i < level; ++i) cout << "  ";
        if (level > 0) cout << "|-- ";

        if (ch != '\0') {
            cout << ch;
            if (node->isEndOfWord) cout << " (*)";
        } else {
            cout << "ROOT";
        }
        cout << endl;

        for (int i = 0; i < ALPHABET_SIZE; ++i) {
            if (node->children[i] != nullptr) {
                displayTreeHelper(node->children[i], level + 1, 'a' + i);
            }
        }
    }

public:
    Trie() {
        root = new TrieNode();
    }

    void insert(const string& word) {
        TrieNode* current = root;
        for (char ch : word) {
            int index = ch - 'a';
            if (index < 0 || index >= ALPHABET_SIZE) continue;

            if (current->children[index] == nullptr) {
                current->children[index] = new TrieNode();
            }
            current = current->children[index];
        }
        current->isEndOfWord = true;
    }

    bool search(const string& word) const {
        TrieNode* current = root;
        for (char ch : word) {
            int index = ch - 'a';
            if (index < 0 || index >= ALPHABET_SIZE || current->children[index] == nullptr) {
                return false;
            }
            current = current->children[index];
        }
        return current->isEndOfWord;
    }

    bool startsWith(const string& prefix) const {
        TrieNode* current = root;
        for (char ch : prefix) {
            int index = ch - 'a';
            if (index < 0 || index >= ALPHABET_SIZE || current->children[index] == nullptr) {
                return false;
            }
            current = current->children[index];
        }
        return true;
    }

    void remove(const string& word) {
        root = removeHelper(root, word, 0);
    }

    void displayTree() const {
        displayTreeHelper(root, 0, '\0');
    }
};

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

string toLowerCase(const string& str) {
    string result = str;
    for (char &c : result) {
        c = tolower(c);
    }
    return result;
}

bool isAlphabetic(const string& str) {
    for (char c : str) {
        if (!isalpha(c)) return false;
    }
    return true;
}

void displayMenu() {
    cout << "\n========== TRIE MENU ==========" << endl;
    cout << "1. Insert word" << endl;
    cout << "2. Search word" << endl;
    cout << "3. Check prefix" << endl;
    cout << "4. Remove word" << endl;
    cout << "5. Display tree structure" << endl;
    cout << "6. Exit" << endl;
    cout << "===============================" << endl;
    cout << "Enter your choice (1-6): ";
}

int main() {
    Trie trie;
    bool running = true;

    cout << "====================================" << endl;
    cout << "    TRIE DATA STRUCTURE PROGRAM     " << endl;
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

        string word;

        switch (choice) {
            case 1: {
                cout << "\nINSERT WORD" << endl;
                cout << "Enter word to insert (letters only): ";
                getline(cin, word);
                word = toLowerCase(word);

                if (word.empty()) {
                    cout << "Error: Empty word not allowed!" << endl;
                } else if (!isAlphabetic(word)) {
                    cout << "Error: Only alphabetic characters allowed!" << endl;
                } else {
                    trie.insert(word);
                    cout << "Success: Word \"" << word << "\" inserted!" << endl;
                }
                break;
            }

            case 2: {
                cout << "\nSEARCH WORD" << endl;
                cout << "Enter word to search: ";
                getline(cin, word);
                word = toLowerCase(word);

                if (word.empty()) {
                    cout << "Error: Please enter a word!" << endl;
                } else if (!isAlphabetic(word)) {
                    cout << "Error: Only alphabetic characters allowed!" << endl;
                } else {
                    bool found = trie.search(word);
                    cout << "Result: Word \"" << word << "\" is "
                         << (found ? "FOUND" : "NOT FOUND") << endl;
                }
                break;
            }

            case 3: {
                cout << "\nCHECK PREFIX" << endl;
                cout << "Enter prefix to check: ";
                getline(cin, word);
                word = toLowerCase(word);

                if (word.empty()) {
                    cout << "Error: Please enter a prefix!" << endl;
                } else if (!isAlphabetic(word)) {
                    cout << "Error: Only alphabetic characters allowed!" << endl;
                } else {
                    bool exists = trie.startsWith(word);
                    cout << "Result: Prefix \"" << word << "\" "
                         << (exists ? "EXISTS" : "DOES NOT EXIST") << endl;
                }
                break;
            }

            case 4: {
                cout << "\nREMOVE WORD" << endl;
                cout << "Enter word to remove: ";
                getline(cin, word);
                word = toLowerCase(word);

                if (word.empty()) {
                    cout << "Error: Please enter a word!" << endl;
                } else if (!isAlphabetic(word)) {
                    cout << "Error: Only alphabetic characters allowed!" << endl;
                } else {
                    if (trie.search(word)) {
                        trie.remove(word);
                        cout << "Success: Word \"" << word << "\" removed!" << endl;
                    } else {
                        cout << "Error: Word \"" << word << "\" not found!" << endl;
                    }
                }
                break;
            }

            case 5: {
                cout << "\nTRIE TREE STRUCTURE:" << endl;
                cout << "===================" << endl;
                trie.displayTree();
                cout << "===================" << endl;
                cout << "(*) indicates end of word" << endl;
                break;
            }

            case 6: {
                cout << "\nThank you for using the Trie program!" << endl;
                cout << "Exiting..." << endl;
                running = false;
                break;
            }

            default: {
                cout << "Invalid choice! Please enter a number between 1 and 6." << endl;
                break;
            }
        }
    }

    return 0;
}
