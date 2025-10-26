// Lab 4.7.cpp : This file contains the 'main' function. Program execution begins and ends there.
// < Якимів Наталія > 
// Лабораторна робота № 4.7
// Обчислення суми ряду Тейлора за допомогою ітераційних циклів та рекурентних  співвідношень
// Варіант 7
#include <iostream>
#include <cmath>
#include <cstdio>
using namespace std;

int main() {
    double xp, xk, dx, eps;

    // Запити перед читанням — щоб не було "чорного" вікна яке чекає вводу
    cout << "Введіть xp (початкове x): ";
    if (!(cin >> xp)) { cerr << "Невірний ввід xp\n"; return 1; }

    cout << "Введіть xk (кінцеве x): ";
    if (!(cin >> xk)) { cerr << "Невірний ввід xk\n"; return 1; }

    cout << "Введіть dx (крок): ";
    if (!(cin >> dx)) { cerr << "Невірний ввід dx\n"; return 1; }

    cout << "Введіть eps (точність, наприклад 1e-6): ";
    if (!(cin >> eps)) { cerr << "Невірний ввід eps\n"; return 1; }

    if (dx <= 0) {
        cerr << "Помилка: dx має бути > 0\n";
        return 1;
    }
    if (eps <= 0) {
        cerr << "Помилка: eps має бути > 0\n";
        return 1;
    }

    const double PI = acos(-1.0);

    // Ширини колонок
    const int w1 = 12; // для x
    const int w2 = 22; // для exact
    const int w3 = 22; // для series
    const int w4 = 8;  // для кількості членів

    // Визначимо довжину лінії так, щоб вертикалі співпадали з горизонталями
    int total_len = 1 + 1 + w1 + 3 + w2 + 3 + w3 + 3 + w4 + 2;
    // (цифри підібрані під формат printf використаний нижче)

    // Горизонтальна лінія
    for (int i = 0; i < total_len; ++i) putchar('-');
    putchar('\n');

    // Заголовок таблиці: використовуємо такий самий формат як для рядків нижче
    printf("| %*s | %*s | %*s | %*s |\n",
        w1, "x",
        w2, "arcctg (exact)",
        w3, "arcctg (series S)",
        w4, "terms");

    for (int i = 0; i < total_len; ++i) putchar('-');
    putchar('\n');

    // Основний цикл
    // Беремо запас у 1e-12, щоб уникнути втрат через плаваючу арифметику
    for (double x = xp; x <= xk + 1e-12; x += dx) {
        double exact = PI / 2.0 - atan(x);

        // Обчислення ряду:
        // перший член a = -x (відповідає - x^(1)/1)
        double a = -x;
        double S = PI / 2.0 + a;
        int terms = 1;

        // Додаємо наступні члени доти, доки наступний член >= eps
        while (true) {
            double m = static_cast<double>(terms - 1); // m для формули
            double ratio = -x * x * (2.0 * m + 1.0) / (2.0 * m + 3.0);
            double next = a * ratio;
            if (fabs(next) < eps) break;
            a = next;
            S += a;
            ++terms;
            if (terms > 1000000) { // страхова зупинка
                fprintf(stderr, "Зупинено: досягнуто макс. к-сть членів (1e6)\n");
                break;
            }
        }

        // Вивід в таблицю (той самий формат, що й заголовок)
        printf("| %*.6f | %*.10f | %*.10f | %*d |\n",
            w1, x,
            w2, exact,
            w3, S,
            w4, terms);
    }

    for (int i = 0; i < total_len; ++i) putchar('-');
    putchar('\n');

    // Пауза, щоб вікно консолі не закрилось одразу (якщо запускаєш F5)
#ifdef _WIN32
    system("pause");
#endif

    return 0;
}

