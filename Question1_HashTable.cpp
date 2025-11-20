#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// Node structure for chaining (linked list)
struct Node {
    string name;
    double weight;
    Node* next;

    Node(string n, double w) : name(n), weight(w), next(nullptr) {}
};

// Hash Table class with chaining
class HashTable {
private:
    vector<Node*> table;
    int tableSize;
    int totalElements;

    // Hash function using simple modulo method
    int hashFunction(const string& key) {
        int hash = 0;
        for (char c : key) {
            hash = (hash * 31 + c) % tableSize;
        }
        return hash % tableSize;
    }

public:
    HashTable(int size) : tableSize(size), totalElements(0) {
        table.resize(tableSize, nullptr);
    }

    ~HashTable() {
        for (int i = 0; i < tableSize; i++) {
            Node* current = table[i];
            while (current != nullptr) {
                Node* temp = current;
                current = current->next;
                delete temp;
            }
        }
    }

    // Insert key-value pair
    void insert(const string& name, double weight) {
        int index = hashFunction(name);

        // Create new node
        Node* newNode = new Node(name, weight);

        // Insert at the beginning of the chain
        if (table[index] == nullptr) {
            table[index] = newNode;
        } else {
            newNode->next = table[index];
            table[index] = newNode;
        }

        totalElements++;
    }

    // Display hash table
    void display() {
        cout << "\n=== Hash Table Contents ===" << endl;
        cout << "Table Size: " << tableSize << endl;
        cout << "Total Elements: " << totalElements << endl;
        cout << "\nBucket ID | Values (Name, Weight)" << endl;
        cout << "----------------------------------------" << endl;

        for (int i = 0; i < tableSize; i++) {
            cout << "Bucket " << i << ": ";

            Node* current = table[i];
            if (current == nullptr) {
                cout << "Empty";
            } else {
                bool first = true;
                while (current != nullptr) {
                    if (!first) cout << " -> ";
                    cout << "(" << current->name << ", " << current->weight << ")";
                    current = current->next;
                    first = false;
                }
            }
            cout << endl;
        }
    }

    // Analysis methods
    void analyzeDistribution() {
        int emptyBuckets = 0;
        int maxChainLength = 0;

        cout << "\n=== Hash Table Analysis ===" << endl;

        for (int i = 0; i < tableSize; i++) {
            int chainLength = 0;
            Node* current = table[i];

            if (current == nullptr) {
                emptyBuckets++;
            } else {
                while (current != nullptr) {
                    chainLength++;
                    current = current->next;
                }
                if (chainLength > maxChainLength) {
                    maxChainLength = chainLength;
                }
            }
        }

        double loadFactor = (double)totalElements / tableSize;

        cout << "\n1. Bucket Distribution:" << endl;
        cout << "   - Empty buckets: " << emptyBuckets << " out of " << tableSize << endl;
        cout << "   - Occupied buckets: " << (tableSize - emptyBuckets) << endl;
        cout << "   - Load factor: " << loadFactor << endl;

        cout << "\n2. Overflow Prevention:" << endl;
        cout << "   - Using chaining method with linked lists" << endl;
        cout << "   - No overflow possible as chains can grow dynamically" << endl;
        cout << "   - Current load factor: " << loadFactor << endl;
        if (loadFactor > 0.75) {
            cout << "   - Recommendation: Consider increasing table size (load factor > 0.75)" << endl;
        }

        cout << "\n3. Maximum Chain Length:" << endl;
        cout << "   - Maximum chain length: " << maxChainLength << endl;
        cout << "   - Average chain length: " << (double)totalElements / (tableSize - emptyBuckets) << endl;
    }
};

int main() {
    // Open CSV file
    ifstream file("athletes.csv");
    if (!file.is_open()) {
        cerr << "Error: Cannot open athletes.csv" << endl;
        return 1;
    }

    // Create hash table with size 10
    HashTable hashTable(10);

    string line;
    // Skip header line
    getline(file, line);

    // Read data and insert into hash table
    cout << "Reading athletes data from athletes.csv..." << endl;
    while (getline(file, line)) {
        stringstream ss(line);
        string name;
        string weightStr;

        // Parse CSV line
        getline(ss, name, ',');
        getline(ss, weightStr, ',');

        double weight = stod(weightStr);

        cout << "Inserting: " << name << " (" << weight << " kg)" << endl;
        hashTable.insert(name, weight);
    }

    file.close();

    // Display hash table
    hashTable.display();

    // Perform analysis
    hashTable.analyzeDistribution();

    cout << "\n=== Analysis Questions Answers ===" << endl;
    cout << "\nQ1: How are the values distributed across the hash buckets?" << endl;
    cout << "A1: The distribution depends on the hash function. With chaining," << endl;
    cout << "    collisions are handled by creating linked lists at each bucket." << endl;
    cout << "    See the analysis above for specific distribution statistics." << endl;

    cout << "\nQ2: How can we prevent overflow in the hash table?" << endl;
    cout << "A2: We use chaining (separate chaining) method which handles" << endl;
    cout << "    collisions by maintaining a linked list at each bucket position." << endl;
    cout << "    This prevents overflow as chains can grow dynamically." << endl;
    cout << "    Alternatively, we could use open addressing (linear probing," << endl;
    cout << "    quadratic probing, or double hashing) or increase table size." << endl;

    cout << "\nQ3: What is the maximum chain length in any bucket?" << endl;
    cout << "A3: See the analysis above for the actual maximum chain length." << endl;
    cout << "    A longer chain indicates more collisions at that bucket and" << endl;
    cout << "    may require a better hash function or larger table size." << endl;

    return 0;
}
