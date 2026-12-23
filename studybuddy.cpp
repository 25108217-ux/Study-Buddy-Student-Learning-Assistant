#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <queue>
#include <cctype>

using namespace std;

string esc(const string& s) {
    string o;
    for (size_t i = 0; i < s.size(); ++i) {
        char c = s[i];
        if (c == '\\' || c == '"') { o += '\\'; o += c; }
        else if (c == '\n') o += "\\n";
        else if (c == '\r') {}
        else if (c == '\t') o += "\\t";
        else o += c;
    }
    return o;
}

string lowerText(string s) {
    for (size_t i = 0; i < s.size(); ++i)
        s[i] = (char)tolower((unsigned char)s[i]);
    return s;
}

void output(const string& s) {
    cout << "{\"result\":\"" << esc(s) << "\"}";
}

// ABSTRACT BASE CLASS
class SortingAlgorithm {
public:
    virtual void sort(vector<int>& values) = 0;
    virtual string getName() const = 0;
    virtual ~SortingAlgorithm() {}
};

// INHERITANCE: sorting classes inherit from SortingAlgorithm.
class BubbleSort : public SortingAlgorithm {
public:
    virtual void sort(vector<int>& a) {
        for (size_t i = 0; i < a.size(); ++i)
            for (size_t j = 0; j + 1 < a.size() - i; ++j)
                if (a[j] > a[j + 1]) swap(a[j], a[j + 1]);
    }
    virtual string getName() const { return "Bubble Sort"; }
};

class SelectionSort : public SortingAlgorithm {
public:
    virtual void sort(vector<int>& a) {
        for (size_t i = 0; i < a.size(); ++i) {
            size_t m = i;
            for (size_t j = i + 1; j < a.size(); ++j)
                if (a[j] < a[m]) m = j;
            swap(a[i], a[m]);
        }
    }
    virtual string getName() const { return "Selection Sort"; }
};

class InsertionSort : public SortingAlgorithm {
public:
    virtual void sort(vector<int>& a) {
        for (size_t i = 1; i < a.size(); ++i) {
            int x = a[i];
            int j = (int)i - 1;
            while (j >= 0 && a[j] > x) {
                a[j + 1] = a[j];
                --j;
            }
            a[j + 1] = x;
        }
    }
    virtual string getName() const { return "Insertion Sort"; }
};

void mergeSortValues(vector<int>& a, int l, int r) {
    if (l >= r) return;
    int m = (l + r) / 2;
    mergeSortValues(a, l, m);
    mergeSortValues(a, m + 1, r);

    vector<int> temp;
    int i = l, j = m + 1;
    while (i <= m && j <= r) {
        if (a[i] <= a[j]) temp.push_back(a[i++]);
        else temp.push_back(a[j++]);
    }
    while (i <= m) temp.push_back(a[i++]);
    while (j <= r) temp.push_back(a[j++]);

    for (int k = 0; k < (int)temp.size(); ++k)
        a[l + k] = temp[k];
}

class MergeSort : public SortingAlgorithm {
public:
    virtual void sort(vector<int>& a) {
        if (!a.empty()) mergeSortValues(a, 0, (int)a.size() - 1);
    }
    virtual string getName() const { return "Merge Sort"; }
};

int partitionQuick(vector<int>& a, int l, int r) {
    int pivot = a[r], i = l - 1;
    for (int j = l; j < r; ++j)
        if (a[j] <= pivot) {
            ++i;
            swap(a[i], a[j]);
        }
    swap(a[i + 1], a[r]);
    return i + 1;
}

void quickSortValues(vector<int>& a, int l, int r) {
    if (l < r) {
        int p = partitionQuick(a, l, r);
        quickSortValues(a, l, p - 1);
        quickSortValues(a, p + 1, r);
    }
}

class QuickSort : public SortingAlgorithm {
public:
    virtual void sort(vector<int>& a) {
        if (!a.empty()) quickSortValues(a, 0, (int)a.size() - 1);
    }
    virtual string getName() const { return "Quick Sort"; }
};

// Encapsulation and runtime polymorphism.
class SortingManager {
private:
    SortingAlgorithm* algorithm;

public:
    SortingManager() : algorithm(NULL) {}

    ~SortingManager() {
        delete algorithm;
    }

    bool chooseAlgorithm(const string& name) {
        delete algorithm;
        algorithm = NULL;

        string choice = lowerText(name);
        if (choice == "bubble") algorithm = new BubbleSort();
        else if (choice == "selection") algorithm = new SelectionSort();
        else if (choice == "insertion") algorithm = new InsertionSort();
        else if (choice == "merge") algorithm = new MergeSort();
        else if (choice == "quick") algorithm = new QuickSort();
        else return false;

        return true;
    }

    bool performSort(vector<int>& values) {
        if (algorithm == NULL) return false;
        algorithm->sort(values); // Runtime polymorphism
        return true;
    }

    string selectedAlgorithm() const {
        if (algorithm == NULL) return "No algorithm selected";
        return algorithm->getName();
    }
};

int factorial(int n) {
    return n <= 1 ? 1 : n * factorial(n - 1);
}

// LINKED LIST CLASS: private data with public methods.
class LinkedList {
private:
    struct Node {
        int value;
        Node* next;
        Node(int v) : value(v), next(NULL) {}
    };
    Node* head;

public:
    LinkedList() : head(NULL) {}

    void addLast(int value) {
        Node* newNode = new Node(value);
        if (head == NULL) {
            head = newNode;
            return;
        }
        Node* current = head;
        while (current->next != NULL) current = current->next;
        current->next = newNode;
    }

    void insertAfterValue(int target, int newValue) {
        Node* current = head;
        while (current != NULL && current->value != target)
            current = current->next;

        if (current != NULL) {
            Node* newNode = new Node(newValue);
            newNode->next = current->next;
            current->next = newNode;
        }
    }

    string display() const {
        ostringstream s;
        Node* current = head;
        while (current != NULL) {
            s << current->value;
            if (current->next != NULL) s << " -> ";
            current = current->next;
        }
        return s.str();
    }

    ~LinkedList() {
        while (head != NULL) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

// BINARY TREE CLASS
class BinaryTree {
private:
    struct Node {
        int value;
        Node* left;
        Node* right;
        Node(int v) : value(v), left(NULL), right(NULL) {}
    };
    Node* root;

    void inorder(Node* node, ostringstream& s) const {
        if (node == NULL) return;
        inorder(node->left, s);
        s << node->value << " ";
        inorder(node->right, s);
    }

    void preorder(Node* node, ostringstream& s) const {
        if (node == NULL) return;
        s << node->value << " ";
        preorder(node->left, s);
        preorder(node->right, s);
    }

    void postorder(Node* node, ostringstream& s) const {
        if (node == NULL) return;
        postorder(node->left, s);
        postorder(node->right, s);
        s << node->value << " ";
    }

    void clear(Node* node) {
        if (node == NULL) return;
        clear(node->left);
        clear(node->right);
        delete node;
    }

public:
    BinaryTree() : root(NULL) {
        root = new Node(8);
        root->left = new Node(4);
        root->right = new Node(12);
        root->left->left = new Node(2);
        root->left->right = new Node(6);
        root->right->left = new Node(10);
        root->right->right = new Node(14);
    }

    string traversals() const {
        ostringstream s;
        s << "Binary tree traversals (sample tree):\nInorder: ";
        inorder(root, s);
        s << "\nPreorder: ";
        preorder(root, s);
        s << "\nPostorder: ";
        postorder(root, s);

        s << "\nLevel order: ";
        if (root != NULL) {
            queue<Node*> q;
            q.push(root);
            while (!q.empty()) {
                Node* current = q.front();
                q.pop();
                s << current->value << " ";
                if (current->left != NULL) q.push(current->left);
                if (current->right != NULL) q.push(current->right);
            }
        }
        return s.str();
    }

    ~BinaryTree() {
        clear(root);
    }
};

void depthFirstSearch(int x, const vector<vector<int> >& g, vector<bool>& visited, ostringstream& s) {
    visited[x] = true;
    s << x << " ";
    for (size_t i = 0; i < g[x].size(); ++i) {
        int y = g[x][i];
        if (!visited[y]) depthFirstSearch(y, g, visited, s);
    }
}

string graphDemo() {
    vector<vector<int> > g(5);
    g[0].push_back(1); g[0].push_back(2);
    g[1].push_back(0); g[1].push_back(3);
    g[2].push_back(0); g[2].push_back(3);
    g[3].push_back(1); g[3].push_back(2); g[3].push_back(4);
    g[4].push_back(3);

    ostringstream s;
    s << "Graph adjacency list: 0:{1,2}, 1:{0,3}, 2:{0,3}, 3:{1,2,4}, 4:{3}\nBFS from 0: ";

    vector<bool> visited(5, false);
    queue<int> q;
    q.push(0);
    visited[0] = true;

    while (!q.empty()) {
        int x = q.front();
        q.pop();
        s << x << " ";
        for (size_t i = 0; i < g[x].size(); ++i) {
            int y = g[x][i];
            if (!visited[y]) {
                visited[y] = true;
                q.push(y);
            }
        }
    }

    fill(visited.begin(), visited.end(), false);
    s << "\nDFS from 0: ";

    depthFirstSearch(0, g, visited, s);

    s << "\nShortest path example (weighted): Dijkstra distances from A: A=0, B=4, C=2, D=5";
    return s.str();
}

// Main project class.
class StudyBuddy {
private:
    SortingManager sortingManager;

    string linkedListDemo() {
        LinkedList list;
        list.addLast(10);
        list.addLast(20);
        list.addLast(30);
        list.insertAfterValue(10, 15);
        return "Singly linked list after insertAfterValue(10, 15): " + list.display();
    }

public:
    string demo(string c) {
        c = lowerText(c);

        if (c.find("array") != string::npos)
            return "Array example: int values[5] = {12, 7, 19, 3, 10};\nIndex access values[2] = 19. A 2D array stores rows and columns, e.g. int grid[2][3].";

        if (c.find("bubble") != string::npos)
            return "Bubble Sort repeatedly compares adjacent values and swaps them when out of order. After each pass, the largest remaining value moves to the end. Time: O(n^2), space: O(1).";

        if (c.find("selection") != string::npos)
            return "Selection Sort repeatedly finds the minimum element in the unsorted part and places it at the front. Time: O(n^2), space: O(1).";

        if (c.find("insertion") != string::npos)
            return "Insertion Sort grows a sorted prefix by shifting larger values right and inserting the current value. Best: O(n), average/worst: O(n^2).";

        if (c.find("merge") != string::npos)
            return "Merge Sort divides the array into halves, recursively sorts them, then merges sorted halves. Time: O(n log n), extra space: O(n).";

        if (c.find("quick") != string::npos)
            return "Quick Sort selects a pivot, partitions values around it, then recursively sorts both partitions. Average: O(n log n); worst: O(n^2).";

        if (c.find("linked") != string::npos)
            return linkedListDemo() + "\nDoubly linked nodes also keep a previous pointer. Traversal follows next/previous links.";

        if (c.find("stack") != string::npos)
            return "Stack follows LIFO (Last In, First Out). Push adds at the top; pop removes the top. Array and linked-list implementations are possible. Example: push(10), push(20), pop() removes 20.";

        if (c.find("recursion") != string::npos) {
            ostringstream s;
            s << "Recursion: a function calls itself and must have a base case. factorial(5) = 5x4x3x2x1 = " << factorial(5)
              << ". This is non-tail recursion because multiplication remains after the recursive call. Tail recursion performs the recursive call as its final operation.";
            return s.str();
        }

        if (c.find("queue") != string::npos)
            return "Queue follows FIFO (First In, First Out). enqueue inserts at rear; dequeue removes from front. Circular queues reuse free array positions; deque supports both ends; priority queues remove by priority.";

        if (c.find("tree") != string::npos) {
            BinaryTree tree;
            return tree.traversals();
        }

        if (c.find("avl") != string::npos)
            return "AVL tree is a self-balancing BST. Balance factor = height(left) - height(right), allowed values -1, 0, +1. LL uses right rotation; RR uses left rotation; LR uses left then right; RL uses right then left.";

        if (c.find("heap") != string::npos)
            return "A max-heap keeps the largest key at the root; a min-heap keeps the smallest. Heap deletion replaces root with last item and heapifies. Heap Sort builds a max-heap then repeatedly extracts the maximum. Time: O(n log n).";

        if (c.find("hash") != string::npos)
            return "A hash function maps a key to a table index. Collisions can be handled by chaining (linked lists) or open addressing (linear/quadratic probing, double hashing). Good distribution reduces collisions.";

        if (c.find("graph") != string::npos || c.find("bfs") != string::npos ||
            c.find("dfs") != string::npos || c.find("dijkstra") != string::npos ||
            c.find("bellman") != string::npos)
            return graphDemo() + "\nBellman-Ford relaxes every edge V-1 times and can detect negative cycles.";

        return "StudyBuddy DSA Lab: choose a listed topic to see its explanation and a C++ demonstration.";
    }

    string search(const string& query) const {
        vector<string> topics;
        topics.push_back("C++ Programming Environment");
        topics.push_back("Primitive Data Types");
        topics.push_back("Bubble Sort");
        topics.push_back("Selection Sort");
        topics.push_back("Insertion Sort");
        topics.push_back("Merge Sort");
        topics.push_back("Quick Sort");
        topics.push_back("Arrays");
        topics.push_back("Singly Linked List");
        topics.push_back("Doubly Linked List");
        topics.push_back("Stack");
        topics.push_back("Recursion");
        topics.push_back("Queue");
        topics.push_back("Binary Trees");
        topics.push_back("Tree Traversal");
        topics.push_back("Linear Search");
        topics.push_back("AVL Trees");
        topics.push_back("Heap Sort");
        topics.push_back("Hash Tables");
        topics.push_back("Graphs");
        topics.push_back("Breadth First Search");
        topics.push_back("Depth First Search");
        topics.push_back("Dijkstra Algorithm");
        topics.push_back("Bellman-Ford Algorithm");

        string q = lowerText(query);
        ostringstream s;
        int count = 0;

        for (size_t i = 0; i < topics.size(); ++i) {
            if (lowerText(topics[i]).find(q) != string::npos) {
                s << "* " << topics[i] << "\n";
                ++count;
            }
        }

        if (count == 0) s << "No matching topic found. Try a broader keyword.";
        return s.str();
    }

    string sortValues(const string& algorithm, vector<int>& values) {
        if (!sortingManager.chooseAlgorithm(algorithm))
            return "Unknown sorting algorithm.";

        sortingManager.performSort(values);

        ostringstream s;
        s << sortingManager.selectedAlgorithm() << " output: ";
        for (size_t i = 0; i < values.size(); ++i)
            s << values[i] << (i + 1 < values.size() ? ", " : "");
        return s.str();
    }
};

int main(int argc, char* argv[]) {
    StudyBuddy app; // Object of StudyBuddy class.

    if (argc < 2) {
        output("StudyBuddy C++ engine ready.");
        return 0;
    }

    string operation = argv[1];

    if (operation == "demo") {
        string topic;
        for (int i = 2; i < argc; ++i) {
            if (i > 2) topic += " ";
            topic += argv[i];
        }
        output(app.demo(topic));
    }
    else if (operation == "sort") {
        if (argc < 4) {
            output("Usage: sort algorithm numbers...");
            return 0;
        }

        string algorithm = argv[2];
        vector<int> values;

        for (int i = 3; i < argc; ++i) {
            stringstream ss(argv[i]);
            int value;
            if (ss >> value) values.push_back(value);
        }

        output(app.sortValues(algorithm, values));
    }
    else if (operation == "search") {
        string query;
        for (int i = 2; i < argc; ++i) {
            if (i > 2) query += " ";
            query += argv[i];
        }
        output(app.search(query));
    }
    else {
        output("Unknown operation.");
    }

    return 0;
}
