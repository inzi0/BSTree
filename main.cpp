#include "BSTree.h"
#include <iostream>
#include <limits>
#include <string>
#include <vector>

using namespace std;

int main() {
    mine::BSTree a;
    while (true) {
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
        cout << "0 - выход"  << endl << "Выбор: ";

        int choice;
        if (!(cin >> choice)) {
            if (cin.eof()) break;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Введите номер от 0 до 11: " << endl ;
            continue;
        }
        if (choice == 0) break;

        switch (choice) {
            case 1: {
                int x;
                cout << "Введите число, которое хотите вставить: ";
                if (!(cin >> x)) break;
                a.insert(x);
                break;
            }
            case 2: {
                int x;
                cout << "Введите число, которое хотите найти: ";
                if (!(cin >> x)) break;
                if (a.find(x)) cout << "Такое число есть" << endl;
                else cout << "Такого числа нет" << endl;
                break;
            }
            case 3:
                cout << a << endl;
                break;
            case 4: {
                int x;
                cout << "Введите число, которое хотите удалить: ";
                if (!(cin >> x)) break;
                if (a.find(x)) {
                    a.remove(x);
                    cout << "Число удалено" << endl;
                } else {
                    cout << "Такого числа нет" << endl;
                }
                break;
            }
            case 5:
                a.symm();
                break;
            case 6:
                a.straight();
                break;
            case 7:
                a.reverse();
                break;
            case 8:
            case 9: {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                string name;
                cout << "Имя файла: ";
                if (!getline(cin, name)) break;
                if (name.empty()) {
                    cout << "Имя файла не может быть пустым" << endl;
                } else if (choice == 8) {
                    if (a.save(name)) cout << "Дерево сохранено" << endl;
                    else cout << "Не удалось сохранить дерево" << endl;
                } else {
                    if (a.load(name)) cout << "Дерево прочитано" << endl;
                    else cout << "Не удалось прочитать дерево" << endl;
                }
                break;
            }
            case 10: {
                int n;
                cout << "Сколько деревьев влить в текущее: ";
                if (!(cin >> n)) break;
                if (n <= 0) {
                    cout << "Количество должно быть больше нуля" << endl;
                    break;
                }

                vector<mine::BSTree> others(n);
                vector<mine::BSTree*> pointers;
                for (int i = 0; i < n; ++i) {
                    cout << "Дерево " << i + 1 << " Сколько в нём чисел: ";
                    int k;
                    if (!(cin >> k)) break;
                    if (k < 0) {
                        cout << "Количество чисел не может быть отрицательным" << endl;
                        break;
                    }
                    for (int j = 0; j < k; ++j) {
                        int x;
                        cout << "Число: ";
                        if (!(cin >> x)) break;
                        others[i].insert(x);
                    }
                    if (!cin) break;
                    pointers.push_back(&others[i]);
                }
                if (pointers.size() == others.size()) {
                    a.mergeN(pointers);
                    cout << "Слияние выполнено" << endl;
                }
                break;
            }
            case 11:
                a.clear();
                cout << "Дерево удалено" << endl;
                break;
            default:
                cout << "Неверный пункт" << endl;
        }

        if (cin.eof()) break;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Введите целое число: " << endl ;
        }
    }
    return 0;
}
