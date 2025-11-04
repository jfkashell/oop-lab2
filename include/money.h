#pragma once
#include <vector>
#include <string>
#include <stdexcept>
#include <iostream>

class Money {
private:
    std::vector<unsigned char> digits;
    void normalize();
public:
    Money();
    explicit Money(const std::string& value);
    Money(const Money& other);
    Money(Money&& other) noexcept;
    ~Money() noexcept;

    // арифметика
    Money add(const Money& other) const;
    Money subtract(const Money& other) const;

    // сравнения
    bool equals(const Money& other) const;
    bool greater(const Money& other) const;
    bool less(const Money& other) const;

    // утилиты
    std::string toString() const;
};
