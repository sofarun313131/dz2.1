#include "BSTree.h"

namespace my_containers {
    BSTree::BSTree() : root(nullptr) {}
    BSTree::BSTree(const BSTree& other) {
        root = copyNodes(other.root);
    }
    BSTree::BSTree(BSTree&& other) noexcept : root(other.root) {
        other.root = nullptr;
    }
    BSTree::~BSTree() {
        clear();
    }
    //рекурсивное копирование для конструктора копирования
    BSTree::Node* BSTree::copyNodes(Node* node) {
        if (!node) return nullptr;
        Node* newNode = new Node(node->data);
        newNode->left = copyNodes(node->left);
        newNode->right = copyNodes(node->right);
        return newNode;
    }
    void BSTree::destroyNodes(Node* node) {
        if (node) {
            destroyNodes(node->left);
            destroyNodes(node->right);
            delete node;
        }
    }
    void BSTree::clear() {
        destroyNodes(root);
        root = nullptr;
    }
    //рекурсивная вставка
    BSTree::Node* BSTree::insert(Node* node, int val) {
        if (!node) return new Node(val);
        if (val < node->data) node->left = insert(node->left, val);
        else if (val > node->data) node->right = insert(node->right, val);
        return node;
    }
    void BSTree::insert(int val) {
        root = insert(root, val);
    }
    BSTree::Node* BSTree::findMin(Node* node) const {
        while (node && node->left) node = node->left;
        return node;
    }
    //удаление узла
    BSTree::Node* BSTree::remove(Node* node, int val) {
        if (!node) return nullptr;
        if (val < node->data) node->left = remove(node->left, val);
        else if (val > node->data) node->right = remove(node->right, val);
        else {
            if (!node->left) {
                Node* temp = node->right;
                delete node;
                return temp;
            } else if (!node->right) {
                Node* temp = node->left;
                delete node;
                return temp;
            }
            Node* temp = findMin(node->right);
            node->data = temp->data;
            node->right = remove(node->right, temp->data);
        }
        return node;
    }
    void BSTree::remove(int val) {
        root = remove(root, val);
    }
    bool BSTree::find(int val) const {
        Node* curr = root;
        while (curr) {
            if (val == curr->data) return true;
            curr = (val < curr->data) ? curr->left : curr->right;
        }
        return false;
    }
    //обходы
    void BSTree::inorder(Node* node, std::ostream& out) const {
        if (node) {
            inorder(node->left, out);
            out << node->data << " ";
            inorder(node->right, out);
        }
    }
    std::ostream& operator<<(std::ostream& out, const BSTree& tree) {
        tree.inorder(tree.root, out);
        return out;
    }
    //файловые операции
    void BSTree::saveToFile(Node* node, std::ofstream& outFile) const {
        if (node) {
            outFile << node->data << " "; // Сохраняем в preorder, чтобы легче восстановить
            saveToFile(node->left, outFile);
            saveToFile(node->right, outFile);
        }
    }
    void BSTree::saveToFile(const std::string& filename) const {
        std::ofstream outFile(filename);
        if (outFile.is_open()) {
            saveToFile(root, outFile);
            outFile.close();
        }
    }
    void BSTree::loadFromFile(const std::string& filename) {
        std::ifstream inFile(filename);
        int val;
        clear();
        while (inFile >> val) {
            insert(val);
        }
    }
}