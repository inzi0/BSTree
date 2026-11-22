#include <iostream>
#include <fstream>
#include <vector>
#include <string>

namespace mine {

    struct Node {
        int data;
        Node* right;
        Node* left;
    };

    class BSTree {
    private:
        Node* root;

        // Вспомогательные функции
        static Node* vstavka(Node* node, int value);
        static bool iskat(Node* node, int value);
        static Node* naslednik(Node* node);
        static Node* deleter(Node* node, int value);
        static Node* sliyanie(Node* node1, Node* node2);
        static Node* sliyanieN(const std::vector<Node*>& trees);
        static void ubiyca666(Node* node);
        static Node* kopiya(Node* node);

        // Файлы
        static void outsave(Node* node, std::ofstream& file);
        static Node* insave(std::ifstream& file);

        // Обходы и вывод
        static void symmout(Node* node, std::ostream& out);
        static void straightout(Node* node);
        static void reverseout(Node* node);
        static void put(std::vector<std::string>& sheet, int row, int col, const std::string& text);
        static void fill(Node* node, std::vector<std::string>& sheet, int row, int& col);

    public:
        BSTree();
        ~BSTree();
        BSTree(const BSTree& other);
        BSTree(BSTree&& other) noexcept;
        BSTree& operator=(const BSTree& other);

        void insert(int value);
        bool find(int value);
        void remove(int value);
        void clear();
        void merge(const BSTree& other);
        void mergeN(const std::vector<BSTree*>& others);

        void symm();
        void straight();
        void reverse();

        bool save(const std::string& filename);
        bool load(const std::string& filename);

        friend std::ostream& operator<<(std::ostream& out, const BSTree& tree);
    };

}
