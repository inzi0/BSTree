#include "BSTree.h"
using namespace std;

namespace mine {

// Функции для взаимодействием с деревом
Node* BSTree::vstavka (Node* node, int value) {
    if (node == nullptr) {
        return new Node(value, nullptr, nullptr);
    }
    if (value < node -> data) {
        node -> left = vstavka(node -> left, value);
    }
    if (value > node -> data) {
        node -> right = vstavka(node -> right, value);
    }
    return node;
}

bool BSTree::iskat (Node* node, int value) {
    if (node == nullptr) {
        return false;
    }
    if (value > node -> data) {
        return iskat (node -> right, value);
    }
    if (value < node -> data) {
        return iskat (node -> left, value);
    }
    if (value == node -> data) {
        return true;
    }
    return false;
}

Node* BSTree::naslednik (Node* node) {
    if (node == nullptr) {
        return nullptr;
    }
    node = node -> left;
    while (node -> right != nullptr) {
        node = node -> right;
    }
    return node;
}

Node* BSTree::deleter (Node* node, int value) {
    if (node == nullptr) {
        return nullptr;
    }
    if (value < node -> data) {
        node -> left = deleter (node -> left, value);
    }
    if (value > node -> data) {
        node -> right = deleter (node -> right, value);
    }
    if (value == node -> data) {
        if (node -> right == nullptr && node -> left == nullptr) {
            delete node;
            return nullptr;
        }
        if (node -> right == nullptr && !(node -> left == nullptr)) {
            Node* tmp = node -> left;
            delete node;
            return tmp;
        }
        if (!(node -> right == nullptr) && node -> left == nullptr) {
            Node* tmp = node -> right;
            delete node;
            return tmp;
        }
        if (!(node -> right == nullptr) && !(node -> left == nullptr)) {
            Node* maxNode = naslednik(node);
            node -> data = maxNode -> data;
            node -> left = deleter(node -> left, maxNode -> data);
        }
    }
    return node;
}

Node* BSTree::sliyanie (Node* node1, Node* node2) {
    if (node2 == nullptr) {
        return node1;
    }

    node1=vstavka(node1, node2->data);

    if (node2 -> left != nullptr) {
        node1=sliyanie(node1,node2 -> left);
    }
    if (node2 -> right != nullptr) {
        node1=sliyanie(node1,node2 -> right);
    }
    return node1;
}

Node* BSTree::sliyanieN(const vector<Node*>& trees) {
    Node* finaltree = nullptr;
    for (int i = 0; i < trees.size(); i++) {
        finaltree = sliyanie(finaltree, trees[i]);
    }
    return finaltree;
}

void BSTree::ubiyca666(Node* node) {
    if (node == nullptr) {
        return;
    }
    if (node -> left != nullptr) {
        ubiyca666(node -> left);
    }
    if (node -> right != nullptr) {
        ubiyca666(node -> right);
    }
    delete node;
}

Node* BSTree::kopiya (Node* node) {
    if (node == nullptr) {
        return nullptr;
    }
    Node* copy = new Node(node -> data,nullptr,nullptr);
    copy->left=kopiya(node -> left);
    copy->right=kopiya(node -> right);
    return copy;
}

// Функции для файлов
void BSTree::outsave(Node* node,ofstream& file) {
    if (node == nullptr) {
        return;
    }
    file << node -> data << " ";
    if (node -> left != nullptr) {
        outsave(node -> left, file);
    }
    if (node -> right != nullptr) {
        outsave(node -> right, file);
    }
}

Node* BSTree::insave(ifstream& file) {
    Node* root = nullptr;
    int x;
    while (file >> x) {
        root = vstavka(root,x);
    }
    if (!file.eof()) {
        cout << "Данные в файле чтения некорректны!" << endl;
        ubiyca666(root);
        return nullptr;
    }
    return root;
}


// Функции для обхода и вывода
void BSTree::symmout (Node* node, ostream& out) {
    if (node == nullptr) {
        return;
    }
    if (node -> left != nullptr) {
        symmout(node -> left, out);
    }
    out << node -> data << " ";
    if (node -> right != nullptr) {
        symmout(node -> right, out);
    }
}

void BSTree::straightout (Node* node, ostream& out) {
    if (node == nullptr) {
        return;
    }
    out << node -> data << " ";
    straightout(node -> left, out);
    straightout(node -> right, out);
}

void BSTree::reverseout (Node* node) {
    if (node != nullptr) {
        if (node -> left != nullptr) {
            reverseout(node -> left);
        }
        if (node -> right != nullptr) {
            reverseout(node -> right);
        }
        cout << node -> data << " ";
    }
}

// Методы класса
BSTree::BSTree() {
    root = nullptr;
}
BSTree::~BSTree() {
    ubiyca666(root);
}

BSTree::BSTree(const BSTree& other) {
    root = kopiya(other.root);
}
BSTree::BSTree(BSTree&& other) {
    root = other.root;
    other.root = nullptr;
}

void BSTree::insert(int value) {
    root = vstavka(root,value);
}
bool BSTree::find (int value) {
    return iskat(root,value);
}
void BSTree::remove(int value) {
    root = deleter(root,value);
}
void BSTree::clear() {
    ubiyca666(root);
    root = nullptr;
}
void BSTree::merge(const BSTree& other) {
    root = sliyanie(root,other.root);
}
void BSTree::mergeN(const vector <BSTree*>& others) {
    for (int i = 0; i<others.size();i++) {
        merge(*others[i]);
    }
}
void BSTree::symm () {
    print();
    if (root == nullptr) {
        return;
    }
    cout << "Симметричный обход - ";
    symmout(root, cout);
    cout << endl;
}
void BSTree::straight() {
    print();
    if (root == nullptr) {
        return;
    }
    cout << "Прямой обход - ";
    straightout(root, cout);
    cout << endl;
}
void BSTree::reverse () {
    print();
    if (root == nullptr) {
        return;
    }
    cout << "Обратный обход - ";
    reverseout(root);
    cout << endl;
}
bool BSTree::save(const string& filename) {
    ofstream out (filename);
    if (!out) {
        return false;
    }
    outsave(root, out);
    return true;
}
bool BSTree::load(const string& filename) {
    ifstream in (filename);
    if (!in) {
        return false;
    }
    Node* tmp = insave(in);
    if (tmp == nullptr) {
        return false;
    }
    ubiyca666(root);
    root = tmp;
    return true;
}

BSTree& BSTree::operator= (const BSTree& other) {
    if (this == &other) return *this;
    ubiyca666(root);
    root = kopiya(other.root);
    return *this;
}

int BSTree::glubina(Node* node) {
    if (node == nullptr) {
        return 0;
    }

    int k1 = glubina(node -> left);
    int k2 = glubina(node -> right);

    if (k1 > k2) return k1 + 1;
    else return k2 + 1;
}

void BSTree::vivod(Node* node, int row, ostream& out) {
    if (node == nullptr) {
        return;
    }
    vivod(node -> left, row - 2, out);

    if (row == 1 && node -> left != nullptr) out << "/";
    else out << " ";

    if (row == 0) {
        out << node -> data;
    } else {
        int x = node -> data;
        if (x < 0) out << " ";
        out << " ";
        while (x / 10 != 0) {
            out << " ";
            x = x / 10;
        }
    }

    if (row == 1 && node -> right != nullptr) out << "\\";
    else out << " ";

    vivod(node -> right, row - 2, out);
}

ostream& operator<< (ostream& out, const BSTree& tree) {
    if (tree.root == nullptr) {
        out << "Дерево пусто" << endl;
        return out;
    }
    int k = BSTree::glubina(tree.root);
    for (int i = 0; i < 2 * k - 1; i++) {
        BSTree::vivod(tree.root, i, out);
        out << endl;
    }
    return out;
}

void BSTree::print() {
    cout << *this;
}
}
