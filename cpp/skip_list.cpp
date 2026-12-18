#include <iostream>
#include <vector>
#include <random>
#include <limits>
#include <string>

using namespace std;

class SkipList {
private:
    struct Node {
        int key;
        vector<Node*> forward; // forward[lvl] points to next node at level lvl
        Node(int k, int level) : key(k), forward(level + 1, nullptr) {}
    };

    int maxLevel;
    double prob;
    int currentLevel;
    Node* head;
    mt19937 rng;
    uniform_real_distribution<double> dist;

    // Generates a geometric level in [0, maxLevel] with promotion probability prob.
    int randomLevel() {
        int lvl = 0;
        while (dist(rng) < prob && lvl < maxLevel) {
            ++lvl;
        }
        return lvl;
    }

public:
    SkipList(int maxLvl = 16, double p = 0.5, unsigned int seed = 42)
        : maxLevel(maxLvl), prob(p), currentLevel(0), rng(seed), dist(0.0, 1.0) {
        head = new Node(numeric_limits<int>::min(), maxLevel);
    }

    ~SkipList() {
        Node* curr = head;
        while (curr != nullptr) {
            Node* nxt = curr->forward[0];
            delete curr;
            curr = nxt;
        }
    }

    // Searches for key; optionally records comparison steps.
    bool search(int key, int* comparisons = nullptr) const {
        Node* curr = head;
        int steps = 0;
        for (int lvl = currentLevel; lvl >= 0; --lvl) {
            while (curr->forward[lvl] != nullptr && curr->forward[lvl]->key < key) {
                curr = curr->forward[lvl];
                ++steps;
            }
        }
        curr = curr->forward[0];
        ++steps;
        if (comparisons) *comparisons = steps;
        return curr != nullptr && curr->key == key;
    }

    // Inserts key if absent; returns false on duplicate key.
    bool insert(int key) {
        vector<Node*> update(maxLevel + 1, nullptr);
        Node* curr = head;

        for (int lvl = currentLevel; lvl >= 0; --lvl) {
            while (curr->forward[lvl] != nullptr && curr->forward[lvl]->key < key) {
                curr = curr->forward[lvl];
            }
            update[lvl] = curr;
        }

        curr = curr->forward[0];
        if (curr != nullptr && curr->key == key) {
            return false; // Duplicate policy: reject duplicate keys.
        }

        int newLvl = randomLevel();
        if (newLvl > currentLevel) {
            for (int lvl = currentLevel + 1; lvl <= newLvl; ++lvl) {
                update[lvl] = head;
            }
            currentLevel = newLvl;
        }

        Node* newNode = new Node(key, newLvl);
        for (int lvl = 0; lvl <= newLvl; ++lvl) {
            newNode->forward[lvl] = update[lvl]->forward[lvl];
            update[lvl]->forward[lvl] = newNode;
        }
        return true;
    }

    // Removes key if present; shrinks currentLevel when top lanes become empty.
    bool remove(int key) {
        vector<Node*> update(maxLevel + 1, nullptr);
        Node* curr = head;

        for (int lvl = currentLevel; lvl >= 0; --lvl) {
            while (curr->forward[lvl] != nullptr && curr->forward[lvl]->key < key) {
                curr = curr->forward[lvl];
            }
            update[lvl] = curr;
        }

        curr = curr->forward[0];
        if (curr == nullptr || curr->key != key) {
            return false;
        }

        for (int lvl = 0; lvl <= currentLevel; ++lvl) {
            if (update[lvl]->forward[lvl] != curr) break;
            update[lvl]->forward[lvl] = curr->forward[lvl];
        }
        delete curr;

        while (currentLevel > 0 && head->forward[currentLevel] == nullptr) {
            --currentLevel;
        }
        return true;
    }

    void displayLevels() const {
        for (int lvl = currentLevel; lvl >= 0; --lvl) {
            cout << "Level " << lvl << ": head -> ";
            Node* curr = head->forward[lvl];
            while (curr != nullptr) {
                cout << curr->key << " -> ";
                curr = curr->forward[lvl];
            }
            cout << "NULL\n";
        }
    }
};

int main() {
    SkipList sl(8, 0.5, 42);
    int ops;
    cout << "Enter number of operations (I x / S x / D x / P): ";
    if (!(cin >> ops)) return 0;

    while (ops--) {
        char cmd;
        cin >> cmd;
        if (cmd == 'I') {
            int x; cin >> x;
            cout << "Insert " << x << ": " << (sl.insert(x) ? "inserted" : "duplicate") << "\n";
        } else if (cmd == 'S') {
            int x; cin >> x;
            cout << "Search " << x << ": " << (sl.search(x) ? "found" : "not found") << "\n";
        } else if (cmd == 'D') {
            int x; cin >> x;
            cout << "Delete " << x << ": " << (sl.remove(x) ? "deleted" : "absent") << "\n";
        } else if (cmd == 'P') {
            sl.displayLevels();
        }
    }
    return 0;
}
