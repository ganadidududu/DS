#include <iostream>
#include <queue>

using namespace std;

// Binary Tree Node structure
struct TreeNode {
    int data;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int value) : data(value), left(nullptr), right(nullptr) {}
};

class BinaryTree {
private:
    TreeNode* root;

    // Helper function for Preorder traversal (Root -> Left -> Right)
    void preorderHelper(TreeNode* node) {
        if (node == nullptr) return;

        cout << node->data << " ";
        preorderHelper(node->left);
        preorderHelper(node->right);
    }

    // Helper function for Inorder traversal (Left -> Root -> Right)
    void inorderHelper(TreeNode* node) {
        if (node == nullptr) return;

        inorderHelper(node->left);
        cout << node->data << " ";
        inorderHelper(node->right);
    }

    // Helper function for Postorder traversal (Left -> Right -> Root)
    void postorderHelper(TreeNode* node) {
        if (node == nullptr) return;

        postorderHelper(node->left);
        postorderHelper(node->right);
        cout << node->data << " ";
    }

    // Helper function to delete tree
    void deleteTree(TreeNode* node) {
        if (node == nullptr) return;

        deleteTree(node->left);
        deleteTree(node->right);
        delete node;
    }

    // Helper function to calculate height
    int height(TreeNode* node) {
        if (node == nullptr) return 0;

        int leftHeight = height(node->left);
        int rightHeight = height(node->right);

        return max(leftHeight, rightHeight) + 1;
    }

    // Helper function to count nodes
    int countNodes(TreeNode* node) {
        if (node == nullptr) return 0;
        return 1 + countNodes(node->left) + countNodes(node->right);
    }

public:
    BinaryTree() : root(nullptr) {}

    ~BinaryTree() {
        deleteTree(root);
    }

    // Get root for manual tree construction
    TreeNode*& getRoot() {
        return root;
    }

    // Preorder traversal (Root -> Left -> Right)
    void preorderTraversal() {
        cout << "Preorder Traversal: ";
        preorderHelper(root);
        cout << endl;
    }

    // Inorder traversal (Left -> Root -> Right)
    void inorderTraversal() {
        cout << "Inorder Traversal: ";
        inorderHelper(root);
        cout << endl;
    }

    // Postorder traversal (Left -> Right -> Root)
    void postorderTraversal() {
        cout << "Postorder Traversal: ";
        postorderHelper(root);
        cout << endl;
    }

    // Level-order traversal (Breadth-first)
    void levelOrderTraversal() {
        if (root == nullptr) {
            cout << "Level-order Traversal: (empty tree)" << endl;
            return;
        }

        cout << "Level-order Traversal: ";
        queue<TreeNode*> q;
        q.push(root);

        while (!q.empty()) {
            TreeNode* current = q.front();
            q.pop();

            cout << current->data << " ";

            if (current->left != nullptr)
                q.push(current->left);
            if (current->right != nullptr)
                q.push(current->right);
        }
        cout << endl;
    }

    // Display tree properties
    void displayProperties() {
        cout << "\nTree Properties:" << endl;
        cout << "  Height: " << height(root) << endl;
        cout << "  Total Nodes: " << countNodes(root) << endl;
    }

    // Display tree structure
    void displayTree(TreeNode* node, string prefix = "", bool isLeft = true) {
        if (node == nullptr) return;

        cout << prefix;
        cout << (isLeft ? "├──" : "└──");
        cout << node->data << endl;

        if (node->left != nullptr || node->right != nullptr) {
            if (node->left != nullptr)
                displayTree(node->left, prefix + (isLeft ? "│   " : "    "), true);
            else {
                cout << prefix << (isLeft ? "│   " : "    ") << "├──(null)" << endl;
            }

            if (node->right != nullptr)
                displayTree(node->right, prefix + (isLeft ? "│   " : "    "), false);
            else {
                cout << prefix << (isLeft ? "│   " : "    ") << "└──(null)" << endl;
            }
        }
    }

    void printTree() {
        cout << "\nTree Structure:" << endl;
        if (root == nullptr) {
            cout << "(empty tree)" << endl;
        } else {
            displayTree(root, "", true);
        }
    }
};

int main() {
    BinaryTree tree;

    // Create a sample binary tree
    /*
             1
           /   \
          2     3
         / \   / \
        4   5 6   7
    */

    tree.getRoot() = new TreeNode(1);
    tree.getRoot()->left = new TreeNode(2);
    tree.getRoot()->right = new TreeNode(3);
    tree.getRoot()->left->left = new TreeNode(4);
    tree.getRoot()->left->right = new TreeNode(5);
    tree.getRoot()->right->left = new TreeNode(6);
    tree.getRoot()->right->right = new TreeNode(7);

    cout << "=== Binary Tree Traversals Demo ===" << endl;

    // Display tree structure
    tree.printTree();

    // Display tree properties
    tree.displayProperties();

    cout << "\n=== Traversal Methods ===" << endl;
    cout << "\n1. Preorder (Root -> Left -> Right):" << endl;
    tree.preorderTraversal();

    cout << "\n2. Inorder (Left -> Root -> Right):" << endl;
    tree.inorderTraversal();

    cout << "\n3. Postorder (Left -> Right -> Root):" << endl;
    tree.postorderTraversal();

    cout << "\n4. Level-order (Breadth-first):" << endl;
    tree.levelOrderTraversal();

    cout << "\n=== Traversal Explanation ===" << endl;
    cout << "\nPreorder: Visits root first, then left subtree, then right subtree" << endl;
    cout << "  Use case: Creating a copy of the tree, prefix expression" << endl;

    cout << "\nInorder: Visits left subtree, then root, then right subtree" << endl;
    cout << "  Use case: BST gives sorted order, infix expression" << endl;

    cout << "\nPostorder: Visits left subtree, then right subtree, then root" << endl;
    cout << "  Use case: Deleting tree, postfix expression" << endl;

    cout << "\nLevel-order: Visits nodes level by level from top to bottom" << endl;
    cout << "  Use case: Finding shortest path, level-wise processing" << endl;

    // Create another example tree (Binary Search Tree)
    cout << "\n\n=== Binary Search Tree Example ===" << endl;

    BinaryTree bst;
    /*
             50
           /    \
          30     70
         /  \   /  \
        20  40 60  80
    */

    bst.getRoot() = new TreeNode(50);
    bst.getRoot()->left = new TreeNode(30);
    bst.getRoot()->right = new TreeNode(70);
    bst.getRoot()->left->left = new TreeNode(20);
    bst.getRoot()->left->right = new TreeNode(40);
    bst.getRoot()->right->left = new TreeNode(60);
    bst.getRoot()->right->right = new TreeNode(80);

    bst.printTree();
    bst.displayProperties();

    cout << "\n=== BST Traversals ===" << endl;
    bst.preorderTraversal();
    bst.inorderTraversal();  // Note: Inorder of BST gives sorted order
    bst.postorderTraversal();
    bst.levelOrderTraversal();

    return 0;
}
