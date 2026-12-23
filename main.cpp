#include "figures/curves.h"
#include "figures/figure_array.h"
#include <iostream>
#include <limits>

using namespace std;

void print_figures(const FigureArray &figures) {
    for (size_t i = 0; i < figures.size(); ++i) {
        const Figure &figure = figures[i];
        cout << i << ": " << figure;
        if (const auto *circle = dynamic_cast<const Circle *>(&figure)) {
            cout << ", radius=" << circle->radius();
        } else if (const auto *ellipse = dynamic_cast<const Ellipse *>(&figure)) {
            cout << ", isCircle=" << boolalpha << ellipse->isCircle();
        } else if (const auto *sector = dynamic_cast<const Sector *>(&figure)) {
            cout << ", isSemicircle=" << boolalpha << sector->isSemicircle();
        }
        cout << '\n';
    }
}

void add_figure(FigureArray &figures) {
    cout << "1. Circle (r)\n2. Ellipse (a b)\n3. Sector (r angle)\n";
    int type;
    if (!(cin >> type)) {
        return;
    }
    Circle circle;
    Ellipse ellipse;
    Sector sector;
    Figure *figure = nullptr;
    switch (type) {
        case 1: figure = &circle; break;
        case 2: figure = &ellipse; break;
        case 3: figure = &sector; break;
        default:
            cout << "Неизвестный тип\n";
            return;
    }
    cout << "Введите параметры: ";
    if (cin >> *figure) {
        figures.add(*figure);
    }
}

int main() {
    FigureArray figures;

    while (cin) {
        cout << "\nЛабораторная работа 4, вариант 9\n"
             << "1. Добавить фигуру\n2. Вывести фигуры\n3. Суммарная площадь\n"
             << "4. Проверить точку\n5. Удалить фигуру\n6. Сравнить площади\n0. Выход\n";
        int choice;
        if (cin >> choice) {
            switch (choice) {
                case 0:
                    return 0;
                case 1:
                    add_figure(figures);
                    break;
                case 2:
                    print_figures(figures);
                    break;
                case 3:
                    cout << "Площадь: " << figures.totalMetric() << '\n';
                    break;
                case 4: {
                    Point p;
                    cout << "Введите x y: ";
                    if (cin >> p.x >> p.y) {
                        for (size_t i = 0; i < figures.size(); ++i) {
                            cout << i << ": " << boolalpha << figures[i].containsPoint(p) << '\n';
                        }
                    }
                    break;
                }
                case 5: {
                    size_t index;
                    cout << "Введите индекс: ";
                    if (cin >> index && !figures.remove(index)) {
                        cout << "Нет такого индекса\n";
                    }
                    break;
                }
                case 6: {
                    size_t first, second;
                    cout << "Введите два индекса: ";
                    if (cin >> first >> second) {
                        if (first < figures.size() && second < figures.size()) {
                            cout << static_cast<double>(figures[first]) << " и "
                                 << static_cast<double>(figures[second]) << ": "
                                 << boolalpha << (figures[first] == figures[second]) << '\n';
                        } else {
                            cout << "Нет такого индекса\n";
                        }
                    }
                    break;
                }
                default:
                    cout << "Неизвестный пункт меню\n";
            }
        }
        if (cin.fail() && !cin.eof()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка ввода\n";
        }
    }

    return 0;
}
