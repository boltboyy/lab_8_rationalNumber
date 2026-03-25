#pragma once
#include <iostream>
#include <stdexcept>
#include <numeric>   // std::gcd (C++17)
#include <type_traits>

template<typename T>T my_gcd(T a, T b) {
    if (a < T(0)) a = -a;
    if (b < T(0)) b = -b;
    while (b != T(0)) {
        T t = b;
        b = a % b;
        a = t;
    }
    return a;
}

template<class T> class RationalNumber {
    //static_assert(std::is_integral<T>::value, "RationalNumber requires an integral type");

    T numerator_;    // числитель (может быть отрицательным)
    T denominator_;  // знаменатель (всегда > 0)

    // ── private: сокращение дроби ─────────────────────────────
    void Reduce() {
        if (denominator_ == T(0))
            throw std::invalid_argument("Denominator cannot be zero");

        // Знак хранится в числителе
        if (denominator_ < T(0)) {
            numerator_ = -numerator_;
            denominator_ = -denominator_;
        }

        T g = my_gcd(numerator_, denominator_);
    }

public:

    
    RationalNumber() : numerator_(T(0)), denominator_(T(1)) {}// Конструктор по умолчанию: 0/1

    // Конструктор от числителя и знаменателя
    explicit RationalNumber(T num, T den = T(1)): numerator_(num), denominator_(den)
    {
        Reduce();
    }

    // ══ Геттеры ═══════════════════════════════════════════════
    T GetNumerator()   const { return numerator_; }
    T GetDenominator() const { return denominator_; }

    // ══ Арифметические методы-члены ═══════════════════════════

    RationalNumber Sum(const RationalNumber& other) const {
        return RationalNumber(
            numerator_ * other.denominator_ + other.numerator_ * denominator_,
            denominator_ * other.denominator_);
    }

    RationalNumber Subtraction(const RationalNumber& other) const {
        return RationalNumber(
            numerator_ * other.denominator_ - other.numerator_ * denominator_,
            denominator_ * other.denominator_);
    }

    RationalNumber Multiplication(const RationalNumber& other) const {
        return RationalNumber(
            numerator_ * other.numerator_,
            denominator_ * other.denominator_);
    }

    RationalNumber Division(const RationalNumber& other) const {
        if (other.numerator_ == T(0))
            throw std::domain_error("Division by zero rational");
        return RationalNumber(
            numerator_ * other.denominator_,
            denominator_ * other.numerator_);
    }

    // ══ Вывод ═════════════════════════════════════════════════
    void Print(std::ostream& os = std::cout) const {
        os << numerator_;
        if (denominator_ != T(1)) os << '/' << denominator_;
    }

    // ══ Перегрузка операторов (методы класса) ═════════════════

    // --- Унарный + : возвращает сокращённую копию (Reduce уже вызван в ctor)
    RationalNumber operator+() const {
        return *this;   // дробь и так сокращена
    }

    // --- Унарный - : меняет знак числителя
    RationalNumber operator-() const {
        return RationalNumber(-numerator_, denominator_);
    }

    // --- Бинарный + (дробь + дробь)
    RationalNumber operator+(const RationalNumber& rhs) const {
        return Sum(rhs);
    }

    // --- Бинарный + (дробь + целое)
    RationalNumber operator+(T rhs) const {
        return *this + RationalNumber(rhs);
    }

    // --- Бинарный -
    RationalNumber operator-(const RationalNumber& rhs) const {
        return Subtraction(rhs);
    }
    RationalNumber operator-(T rhs) const {
        return *this - RationalNumber(rhs);
    }

    // --- Бинарный *
    RationalNumber operator*(const RationalNumber& rhs) const {
        return Multiplication(rhs);
    }
    RationalNumber operator*(T rhs) const {
        return *this * RationalNumber(rhs);
    }

    // --- Бинарный /
    RationalNumber operator/(const RationalNumber& rhs) const {
        return Division(rhs);
    }
    RationalNumber operator/(T rhs) const {
        return *this / RationalNumber(rhs);
    }

    // --- Присваивание =
    RationalNumber& operator=(const RationalNumber& rhs) = default;

    // Присваивание от целого
    RationalNumber& operator=(T rhs) {
        numerator_ = rhs;
        denominator_ = T(1);
        return *this;
    }

    // --- +=
    RationalNumber& operator+=(const RationalNumber& rhs) {
        *this = *this + rhs; return *this;
    }
    RationalNumber& operator+=(T rhs) {
        return *this += RationalNumber(rhs);
    }

    // --- -=
    RationalNumber& operator-=(const RationalNumber& rhs) {
        *this = *this - rhs; return *this;
    }
    RationalNumber& operator-=(T rhs) {
        return *this -= RationalNumber(rhs);
    }

    // --- *=
    RationalNumber& operator*=(const RationalNumber& rhs) {
        *this = *this * rhs; return *this;
    }
    RationalNumber& operator*=(T rhs) {
        return *this *= RationalNumber(rhs);
    }

    // --- /=
    RationalNumber& operator/=(const RationalNumber& rhs) {
        *this = *this / rhs; return *this;
    }
    RationalNumber& operator/=(T rhs) {
        return *this /= RationalNumber(rhs);
    }

    // ══ Операторы-друзья (friend) ═════════════════════════════
    // Нужны для коммутативных форм: целое OP дробь
    // Например: 2 + RationalNumber<int>(1,3)

    friend RationalNumber operator+(T lhs, const RationalNumber& rhs) {
        return RationalNumber(lhs) + rhs;
    }
    friend RationalNumber operator-(T lhs, const RationalNumber& rhs) {
        return RationalNumber(lhs) - rhs;
    }
    friend RationalNumber operator*(T lhs, const RationalNumber& rhs) {
        return RationalNumber(lhs) * rhs;
    }
    friend RationalNumber operator/(T lhs, const RationalNumber& rhs) {
        return RationalNumber(lhs) / rhs;
    }

    friend std::ostream& operator<<(std::ostream& os, const RationalNumber& r) {
        r.Print(os);
        return os;
    }

    // --- Сравнение
    bool operator==(const RationalNumber& rhs) const {
        return numerator_ == rhs.numerator_ &&
            denominator_ == rhs.denominator_;
    }
    bool operator!=(const RationalNumber& rhs) const {
        return !(*this == rhs);
    }
    bool operator<(const RationalNumber& rhs) const {
        return numerator_ * rhs.denominator_ <
            rhs.numerator_ * denominator_;
    }
    bool operator>(const RationalNumber& rhs)  const { return rhs < *this; }
    bool operator<=(const RationalNumber& rhs) const { return !(rhs < *this); }
    bool operator>=(const RationalNumber& rhs) const { return !(*this < rhs); }
};