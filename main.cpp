#include "BSTree.h"
#include <iostream>

int main() {
    using namespace my_containers;
    BSTree tree;
    //тест вставки
    tree.insert(50);
    tree.insert(30);
    tree.insert(70);
    tree.insert(20);
    tree.insert(40);
    std::cout << "Tree (inorder): " << tree << std::endl;
    //тест поиска
    std::cout << "Find 30: " << (tree.find(30) ? "Found" : "Not found") << std::endl;
    //тест сохранения/загрузки
    tree.saveToFile("tree.txt");
    BSTree tree2;
    tree2.loadFromFile("tree.txt");
    std::cout << "Tree2 (loaded): " << tree2 << std::endl;
    //тест удаления
    tree.remove(30);
    std::cout << "After removing 30: " << tree << std::endl;
    return 0;
}