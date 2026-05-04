#ifndef BSTREE_HPP
#define BSTREE_HPP

#include <iostream>
#include <fstream>
#include <string>

namespace my_containers {
    class BSTree {
    private:
        struct Node {
            int data;
            Node* left;
            Node* right;

            Node(int val) : data(val), left(nullptr), right(nullptr) {}
        };
        Node* root;
        //вспомогательные рекурсивные методы
        Node* copyNodes(Node* node);
        void destroyNodes(Node* node);
        Node* insert(Node* node, int val);
        Node* remove(Node* node, int val);
        Node* findMin(Node* node) const;
        bool search(Node* node, int val) const;
        void preorder(Node* node, std::ostream& out) const;
        void inorder(Node* node, std::ostream& out) const;
        void postorder(Node* node, std::ostream& out) const;
        void saveToFile(Node* node, std::ofstream& outFile) const;

    public:
        //конструктор по умолчанию
        BSTree();
        //конструктор копирования
        BSTree(const BSTree& other);
        //конструктор перемещения
        BSTree(BSTree&& other) noexcept;
        //деструктор
        ~BSTree();
        //операторы присваивания (для полноты картины)
        BSTree& operator=(const BSTree& other);
        BSTree& operator=(BSTree&& other) noexcept;
        //добавление узла
        void insert(int val);
        //удаление узла
        void remove(int val);
        //удаление дерева
        void clear();
        //поиск элемента
        bool find(int val) const;
        //обходы
        void printPreorder() const;
        void printInorder() const;
        void printPostorder() const;
        //перегрузка оператора вывода
        friend std::ostream& operator<<(std::ostream& out, const BSTree& tree);
        //сохранение в файл
        void saveToFile(const std::string& filename) const;
        //чтение из файла
        void loadFromFile(const std::string& filename);
    };
}
#endif