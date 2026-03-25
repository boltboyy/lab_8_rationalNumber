

#include <iostream>
#include <stdexcept>
#include "RationalNumber.h"

 // ─── Вывод значения с именем ───────────────────────────────
template<typename T>void show(std::string name, const T& value) {
    std::cout << "  " << name << " = " << value << '\n';
}

// ─── Заголовок секции ──────────────────────────────────────
void section(std::string title) {
    std::cout << "\n======================================\n"
        << "  " << title
        << "\n======================================\n";
}

int main() {

    setlocale(LC_ALL, "rus");

    // ── 1. Конструкторы ────────────────────────────────────────
    section("1. Конструкторы");

    RationalNumber<int> zero;          // 0/1  (default)
    RationalNumber<int> half(1, 2);    // 1/2
    RationalNumber<int> neg(-3, 4);    // -3/4
    RationalNumber<int> whole(5);      // 5/1
    RationalNumber<int> reduce(6, 9);  // 2/3 (автоматически сокращается)

    show("zero", zero);
    show("half", half);
    show("neg", neg);
    show("whole", whole);
    show("reduce", reduce);

    // ── 2. Методы Sum / Subtraction / Multiplication / Division ─
    section("2. Методы-члены");

    auto a = RationalNumber<int>(1, 3);
    auto b = RationalNumber<int>(1, 6);

    std::cout << "  a = " << a << ",  b = " << b << '\n';
    std::cout << "  a.Sum(b)           = " << a.Sum(b) << '\n';
    std::cout << "  a.Subtraction(b)   = " << a.Subtraction(b) << '\n';
    std::cout << "  a.Multiplication(b)= " << a.Multiplication(b) << '\n';
    std::cout << "  a.Division(b)      = " << a.Division(b) << '\n';

    // ── 3. Перегрузка операторов ───────────────────────────────
    section("3. Унарные + и -");

    RationalNumber<int> q(4, 6);   // сохраняется как 2/3
    show("+q", +q);
    show("-q", -q);

    section("4. Бинарные +  -  *  /  (дробь OP дробь)");

    auto p = RationalNumber<int>(2, 3);
    auto r = RationalNumber<int>(1, 4);
    std::cout << "  p = " << p << ",  r = " << r << '\n';
    show("p + r", p + r);
    show("p - r", p - r);
    show("p * r", p * r);
    show("p / r", p / r);

    section("5. Бинарные операторы (дробь OP целое)");

    show("p + 1", p + 1);
    show("p - 1", p - 1);
    show("p * 3", p * 3);
    show("p / 2", p / 2);

    section("6. Бинарные операторы (целое OP дробь)  [friend]");

    show("1 + p", 1 + p);
    show("1 - p", 1 - p);
    show("3 * p", 3 * p);
    show("2 / p", 2 / p);

    section("7. Составное присваивание += -= *= /=");

    RationalNumber<int> x(1, 2);
    std::cout << "  x = " << x << '\n';
    x += RationalNumber<int>(1, 3);
    std::cout << "  x += 1/3  →  " << x << '\n';
    x -= RationalNumber<int>(1, 6);
    std::cout << "  x -= 1/6  →  " << x << '\n';
    x *= RationalNumber<int>(3, 4);
    std::cout << "  x *= 3/4  →  " << x << '\n';
    x /= RationalNumber<int>(1, 2);
    std::cout << "  x /= 1/2  →  " << x << '\n';

    section("8. Присваивание = (дробь и целое)");

    RationalNumber<int> y;
    y = RationalNumber<int>(3, 5);
    show("y", y);
    y = 7;
    show("y", y);

    section("9. Составное присваивание с целым");

    RationalNumber<int> z(1, 2);
    std::cout << "  z = " << z << '\n';
    z += 1;   std::cout << "  z += 1  →  " << z << '\n';
    z -= 1;   std::cout << "  z -= 1  →  " << z << '\n';
    z *= 4;   std::cout << "  z *= 4  →  " << z << '\n';
    z /= 2;   std::cout << "  z /= 2  →  " << z << '\n';

    section("10. Сравнение");

    auto f1 = RationalNumber<int>(1, 2);
    auto f2 = RationalNumber<int>(2, 4);  // == 1/2
    auto f3 = RationalNumber<int>(3, 4);
    std::cout << std::boolalpha;
    std::cout << "  1/2 == 2/4 : " << (f1 == f2) << '\n';
    std::cout << "  1/2 != 3/4 : " << (f1 != f3) << '\n';
    std::cout << "  1/2 <  3/4 : " << (f1 < f3) << '\n';
    std::cout << "  3/4 >  1/2 : " << (f3 > f1) << '\n';

    section("11. Шаблон с long long");

    RationalNumber<long long> ll(1000000000LL, 3000000000LL);
    show("ll", ll);

    section("12. Обработка исключений");

    try {
        RationalNumber<int> bad(1, 0);
    }
    catch (const std::invalid_argument& e) {
        std::cout << "  Поймано: " << e.what() << '\n';
    }

    try {
        RationalNumber<int> one(1);
        one / RationalNumber<int>(0);
    }
    catch (const std::domain_error& e) {
        std::cout << "  Поймано: " << e.what() << '\n';
    }

    std::cout << "\nВсе. Готово. Досвидания.\n";
    return 0;
}