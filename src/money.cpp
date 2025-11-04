#include "Money.h"
#include <algorithm>

Money::Money() : digits(3, 0) {} // 0.00

Money::Money(const std::string& value) {
    std::string clean = value;
    auto dot = clean.find('.');
    if (dot == std::string::npos)
        throw std::invalid_argument("Неверный формат суммы (нет точки)");

    std::string rub = clean.substr(0, dot);
    std::string kop = clean.substr(dot + 1);

    if (kop.size() > 2)
        throw std::invalid_argument("Слишком много цифр после точки");

    while (kop.size() < 2) kop.push_back('0');

    std::string full = rub + kop;

    for (auto it = full.rbegin(); it != full.rend(); ++it) {
        if (!isdigit(*it)) throw std::invalid_argument("Недопустимый символ");
        digits.push_back(*it - '0');
    }
    normalize();
}

Money::Money(const Money& other) = default;
Money::Money(Money&& other) noexcept = default;
Money::~Money() noexcept = default;

void Money::normalize() {
    while (digits.size() > 3 && digits.back() == 0)
        digits.pop_back();
}

Money Money::add(const Money& other) const {
    size_t n = std::max(digits.size(), other.digits.size());
    std::vector<unsigned char> res;
    res.reserve(n + 1);

    unsigned char carry = 0;
    for (size_t i = 0; i < n; ++i) {
        unsigned char d1 = (i < digits.size()) ? digits[i] : 0;
        unsigned char d2 = (i < other.digits.size()) ? other.digits[i] : 0;
        unsigned char sum = d1 + d2 + carry;
        carry = sum / 10;
        res.push_back(sum % 10);
    }
    if (carry) res.push_back(carry);

    Money result;
    result.digits = res;
    result.normalize();
    return result;
}

Money Money::subtract(const Money& other) const {
    if (less(other)) throw std::out_of_range("Отрицательный результат");

    std::vector<unsigned char> res(digits);
    unsigned char borrow = 0;

    for (size_t i = 0; i < res.size(); ++i) {
        int d1 = res[i] - borrow;
        int d2 = (i < other.digits.size()) ? other.digits[i] : 0;
        if (d1 < d2) {
            d1 += 10;
            borrow = 1;
        } else borrow = 0;
        res[i] = static_cast<unsigned char>(d1 - d2);
    }

    Money result;
    result.digits = res;
    result.normalize();
    return result;
}

bool Money::equals(const Money& other) const {
    return digits == other.digits;
}

bool Money::greater(const Money& other) const {
    if (digits.size() != other.digits.size())
        return digits.size() > other.digits.size();
    for (size_t i = digits.size(); i-- > 0; ) {
        if (digits[i] != other.digits[i])
            return digits[i] > other.digits[i];
    }
    return false;
}

bool Money::less(const Money& other) const {
    return !equals(other) && !greater(other);
}

std::string Money::toString() const {
    std::string s;
    for (size_t i = digits.size(); i-- > 0; )
        s.push_back('0' + digits[i]);
    if (s.size() < 3) s.insert(0, 3 - s.size(), '0');
    s.insert(s.end() - 2, '.');
    return s;
}
