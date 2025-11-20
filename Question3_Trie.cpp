#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Trie Node structure
struct TrieNode {
    static const int ALPHABET_SIZE = 26;
    TrieNode* children[ALPHABET_SIZE];
    bool isEndOfWord;

    TrieNode() : isEndOfWord(false) {
        for (int i = 0; i < ALPHABET_SIZE; i++) {
            children[i] = nullptr;
        }
    }
};

// Trie Data Structure
class Trie {
private:
    TrieNode* root;

    // Helper function to delete trie
    void deleteTrie(TrieNode* node) {
        if (node == nullptr) return;

        for (int i = 0; i < TrieNode::ALPHABET_SIZE; i++) {
            deleteTrie(node->children[i]);
        }
        delete node;
    }

    // Helper function to display trie
    void displayHelper(TrieNode* node, string prefix, int level) {
        if (node == nullptr) return;

        if (node->isEndOfWord) {
            cout << "  " << prefix << " (word)" << endl;
        }

        for (int i = 0; i < TrieNode::ALPHABET_SIZE; i++) {
            if (node->children[i] != nullptr) {
                char c = 'a' + i;
                displayHelper(node->children[i], prefix + c, level + 1);
            }
        }
    }

    // Helper function to count words
    int countWords(TrieNode* node) {
        if (node == nullptr) return 0;

        int count = node->isEndOfWord ? 1 : 0;

        for (int i = 0; i < TrieNode::ALPHABET_SIZE; i++) {
            count += countWords(node->children[i]);
        }

        return count;
    }

    // Helper function to count nodes
    int countNodes(TrieNode* node) {
        if (node == nullptr) return 0;

        int count = 1;

        for (int i = 0; i < TrieNode::ALPHABET_SIZE; i++) {
            count += countNodes(node->children[i]);
        }

        return count;
    }

public:
    Trie() {
        root = new TrieNode();
    }

    ~Trie() {
        deleteTrie(root);
    }

    // Insert a word into the trie
    void insert(const string& word) {
        TrieNode* current = root;

        for (char c : word) {
            // Convert to lowercase
            char lowerC = tolower(c);

            // Check if character is valid (a-z)
            if (lowerC < 'a' || lowerC > 'z') {
                cerr << "Warning: Invalid character '" << c << "' in word '" << word << "'" << endl;
                continue;
            }

            int index = lowerC - 'a';

            if (current->children[index] == nullptr) {
                current->children[index] = new TrieNode();
            }

            current = current->children[index];
        }

        current->isEndOfWord = true;
    }

    // Search for a complete word
    bool search(const string& word) {
        TrieNode* current = root;

        for (char c : word) {
            char lowerC = tolower(c);

            if (lowerC < 'a' || lowerC > 'z') {
                return false;
            }

            int index = lowerC - 'a';

            if (current->children[index] == nullptr) {
                return false;
            }

            current = current->children[index];
        }

        return current != nullptr && current->isEndOfWord;
    }

    // Check if a prefix exists in the trie
    bool startsWith(const string& prefix) {
        TrieNode* current = root;

        for (char c : prefix) {
            char lowerC = tolower(c);

            if (lowerC < 'a' || lowerC > 'z') {
                return false;
            }

            int index = lowerC - 'a';

            if (current->children[index] == nullptr) {
                return false;
            }

            current = current->children[index];
        }

        return current != nullptr;
    }

    // Display all words in the trie
    void display() {
        cout << "\nWords in Trie:" << endl;
        displayHelper(root, "", 0);
    }

    // Display trie statistics
    void displayStats() {
        cout << "\nTrie Statistics:" << endl;
        cout << "  Total words: " << countWords(root) << endl;
        cout << "  Total nodes: " << countNodes(root) << endl;
    }

    // Get all words with a given prefix
    void getWordsWithPrefix(const string& prefix, vector<string>& results) {
        TrieNode* current = root;

        // Navigate to the prefix
        for (char c : prefix) {
            char lowerC = tolower(c);

            if (lowerC < 'a' || lowerC > 'z') {
                return;
            }

            int index = lowerC - 'a';

            if (current->children[index] == nullptr) {
                return;
            }

            current = current->children[index];
        }

        // Collect all words with this prefix
        collectWords(current, prefix, results);
    }

private:
    void collectWords(TrieNode* node, string prefix, vector<string>& results) {
        if (node == nullptr) return;

        if (node->isEndOfWord) {
            results.push_back(prefix);
        }

        for (int i = 0; i < TrieNode::ALPHABET_SIZE; i++) {
            if (node->children[i] != nullptr) {
                char c = 'a' + i;
                collectWords(node->children[i], prefix + c, results);
            }
        }
    }
};

int main() {
    Trie trie;

    cout << "=== Trie Data Structure Demo ===" << endl;

    // Insert words (based on typical trie examples)
    // These words form a tree structure
    vector<string> words = {
        "tea", "ted", "ten", "to", "in", "inn",
        "add", "app", "apple", "all", "ant"
    };

    cout << "\nInserting words into Trie:" << endl;
    for (const string& word : words) {
        cout << "  Inserting: " << word << endl;
        trie.insert(word);
    }

    // Display all words
    trie.display();

    // Display statistics
    trie.displayStats();

    // Test prefix searches (as required by the assignment)
    cout << "\n=== Testing Prefix Searches ===" << endl;

    // Test prefix "te"
    cout << "\n1. Testing prefix 'te':" << endl;
    if (trie.startsWith("te")) {
        cout << "   ✓ Prefix 'te' EXISTS in the trie" << endl;

        vector<string> results;
        trie.getWordsWithPrefix("te", results);

        cout << "   Words with prefix 'te': ";
        for (size_t i = 0; i < results.size(); i++) {
            cout << results[i];
            if (i < results.size() - 1) cout << ", ";
        }
        cout << endl;
    } else {
        cout << "   ✗ Prefix 'te' does NOT exist in the trie" << endl;
    }

    // Test prefix "add"
    cout << "\n2. Testing prefix 'add':" << endl;
    if (trie.startsWith("add")) {
        cout << "   ✓ Prefix 'add' EXISTS in the trie" << endl;

        vector<string> results;
        trie.getWordsWithPrefix("add", results);

        cout << "   Words with prefix 'add': ";
        for (size_t i = 0; i < results.size(); i++) {
            cout << results[i];
            if (i < results.size() - 1) cout << ", ";
        }
        cout << endl;
    } else {
        cout << "   ✗ Prefix 'add' does NOT exist in the trie" << endl;
    }

    // Additional tests
    cout << "\n=== Additional Tests ===" << endl;

    // Test word searches
    cout << "\nWord Search Tests:" << endl;
    vector<string> testWords = {"tea", "ted", "add", "app", "application", "test"};

    for (const string& word : testWords) {
        if (trie.search(word)) {
            cout << "  ✓ Word '" << word << "' found in trie" << endl;
        } else {
            cout << "  ✗ Word '" << word << "' NOT found in trie" << endl;
        }
    }

    // Test more prefixes
    cout << "\nMore Prefix Tests:" << endl;
    vector<string> testPrefixes = {"ap", "a", "t", "in", "x", "app"};

    for (const string& prefix : testPrefixes) {
        if (trie.startsWith(prefix)) {
            cout << "  ✓ Prefix '" << prefix << "' exists" << endl;
        } else {
            cout << "  ✗ Prefix '" << prefix << "' does NOT exist" << endl;
        }
    }

    // Demonstrate Trie advantages
    cout << "\n=== Trie Data Structure Advantages ===" << endl;
    cout << "1. Efficient prefix search: O(m) where m is prefix length" << endl;
    cout << "2. Auto-complete functionality: Find all words with given prefix" << endl;
    cout << "3. Dictionary operations: Fast insert, search, and delete" << endl;
    cout << "4. Space-efficient for large sets of strings with common prefixes" << endl;
    cout << "5. No hash collisions like in hash tables" << endl;

    return 0;
}
