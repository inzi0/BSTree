
#include "BSTree.h"
using namespace std;

int Reader (const string& pis ) {
    int x;
    while (true) {
        cout << pis;
        if (cin>>x && cin.peek() == '\n')  {
            cin.ignore(9999,'\n');
            return x;
        }
        if (cin.eof()) {
            cout << "Ввод завершён" << endl;
            return 0;
        }
        cin.clear();
        cin.ignore(9999,'\n');
        cout << "Ошибка ввода" << endl;
    }
}

int main() {
    mine::BSTree a;
    int choice = -1;
    while (choice != 0) {
        cout << endl;
        cout << "1 - добавить число" << endl;
        cout << "2 - найти число" << endl;
        cout << "3 - вывести дерево" << endl;
        cout << "4 - удалить число" << endl;
        cout << "5 - симметричный обход" << endl;
        cout << "6 - прямой обход" << endl;
        cout << "7 - обратный обход" << endl;
        cout << "8 - сохранить в файл" << endl;
        cout << "9 - прочитать из файла" << endl;
        cout << "10 - слияние с другими деревьями" << endl;
        cout << "11 - удалить дерево" << endl;
        cout << "0 - выход" << endl;
        choice = Reader("Выбор: ");
        switch (choice) {
            case 1: {
                int x= Reader("Введите число, которое хотите вставить:");
                a.insert(x);
                break;
            }
            case 2: {
                int x= Reader("Введите число, которое хотите найти:");
                if (a.find(x)) {
                    cout <<"Такое число есть" << endl;
                } else {
                    cout << "Такого числа нету" << endl;
                }
                break;
            }
            case 3: {
                cout << a << endl;
                break;
            }
            case 4: {
                int x = Reader("Введите число, которое хотите удалить: ");
                if (a.find(x)) {
                    a.remove(x);
                    cout << "Число удалено" << endl;
                } else {
                    cout << "Такого числа нету" << endl;
                }
                break;
            }
            case 5: {
                a.symm();
                break;
            }
            case 6: {
                a.straight();
                break;
            }
            case 7: {
                a.reverse();
                break;
            }
            case 8: {
                string name;
                cout << "Имя файла: ";
                getline(cin, name);
                if (name.empty()) {
                    cout << "Имя файла не может быть пустым" << endl;
                } else if (a.save(name)) {
                    cout << "Дерево сохранено" << endl;
                } else {
                    cout << "Не удалось открыть файл для записи" << endl;
                }
                break;
            }
            case 9: {
                string name;
                cout << "Имя файла: ";
                getline(cin, name);
                if (name.empty()) {
                    cout << "Имя файла не может быть пустым" << endl;
                } else if (a.load(name)) {
                    cout << "Дерево прочитано" << endl;
                } else {
                    cout << "Не удалось прочитать дерево (файл не открылся, пуст или повреждён)" << endl;
                }
                break;
            }
            case 10: {
                int n = Reader("Сколько деревьев влить в текущее: ");
                if (n <= 0) {
                    cout << "Количество должно быть больше нуля" << endl;
                    break;
                }
                vector<mine::BSTree> others(n);
                vector<mine::BSTree*> pointers;
                for (int i = 0; i < n; i++) {
                    cout << "Дерево " << i + 1 << endl;
                    int k = Reader("Сколько в нём чисел: ");
                    for (int j = 0; j < k; j++) {
                        others[i].insert(Reader("Число: "));
                    }
                    pointers.push_back(&others[i]);
                }
                a.mergeN(pointers);
                cout << "Слияние выполнено" << endl;
                break;
            }
            case 11: {
                a.clear();
                cout << "Дерево удалено" << endl;
                break;
            }
            case 0: break;
            default: cout << "Неверный пункт" << endl;
        }
    }
    return 0;
}
