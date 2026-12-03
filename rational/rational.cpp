#include "rational.hpp"

#include <cmath>
#include <numeric>

Rational::Rational() noexcept = default;

Rational::Rational(int num) noexcept : num_(num), den_(1) {
}

Rational::Rational(int num, int den) : num_(num), den_(den) {
  if (den_ == 0) {
    throw RationalDivisionByZero{};
  }
  Reduce();
}

int Rational::GetNumerator() const noexcept {
  return num_;
}

int Rational::GetDenominator() const noexcept {
  return den_;
}

void Rational::SetNumerator(int num) noexcept {
  num_ = num;
  Reduce();
}

void Rational::SetDenominator(int den) {
  if (den == 0) {
    throw RationalDivisionByZero{};
  }
  den_ = den;
  Reduce();
}

void Rational::Reduce() noexcept {
  if (den_ < 0) {
    num_ = -num_;
    den_ = -den_;
  }
  int g = std::gcd(std::abs(num_), den_);
  if (g != 0) {
    num_ /= g;
    den_ /= g;
  }
}

Rational& Rational::operator+=(const Rational& other) noexcept {
  num_ = num_ * other.den_ + other.num_ * den_;
  den_ = den_ * other.den_;
  Reduce();
  return *this;
}

Rational& Rational::operator-=(const Rational& other) noexcept {
  num_ = num_ * other.den_ - other.num_ * den_;
  den_ = den_ * other.den_;
  Reduce();
  return *this;
}

Rational& Rational::operator*=(const Rational& other) noexcept {
  num_ *= other.num_;
  den_ *= other.den_;
  Reduce();
  return *this;
}

Rational& Rational::operator/=(const Rational& other) {
  if (other.num_ == 0) {
    throw RationalDivisionByZero{};
  }
  num_ *= other.den_;
  den_ *= other.num_;
  Reduce();
  return *this;
}

Rational& Rational::operator++() noexcept {
  num_ += den_;
  return *this;
}

Rational Rational::operator++(int) noexcept {
  Rational temp = *this;
  ++(*this);
  return temp;
}

Rational& Rational::operator--() noexcept {
  num_ -= den_;
  return *this;
}

Rational Rational::operator--(int) noexcept {
  Rational temp = *this;
  --(*this);
  return temp;
}

Rational Rational::operator+() const noexcept {
  return *this;
}

Rational Rational::operator-() const noexcept {
  return Rational{-num_, den_};
}

Rational operator+(Rational lhs, const Rational& rhs) noexcept {
  return lhs += rhs;
}

Rational operator-(Rational lhs, const Rational& rhs) noexcept {
  return lhs -= rhs;
}

Rational operator*(Rational lhs, const Rational& rhs) noexcept {
  return lhs *= rhs;
}

Rational operator/(Rational lhs, const Rational& rhs) {
  return lhs /= rhs;
}

bool operator==(const Rational& lhs, const Rational& rhs) noexcept {
  return lhs.GetNumerator() == rhs.GetNumerator() && lhs.GetDenominator() == rhs.GetDenominator();
}

bool operator!=(const Rational& lhs, const Rational& rhs) noexcept {
  return !(lhs == rhs);
}

bool operator<(const Rational& lhs, const Rational& rhs) noexcept {
  return lhs.GetNumerator() * rhs.GetDenominator() < rhs.GetNumerator() * lhs.GetDenominator();
}

bool operator>(const Rational& lhs, const Rational& rhs) noexcept {
  return rhs < lhs;
}

bool operator<=(const Rational& lhs, const Rational& rhs) noexcept {
  return !(rhs < lhs);
}

bool operator>=(const Rational& lhs, const Rational& rhs) noexcept {
  return !(lhs < rhs);
}

std::ostream& operator<<(std::ostream& os, const Rational& r) {
  os << r.GetNumerator();
  if (r.GetDenominator() != 1) {
    os << '/' << r.GetDenominator();
  }
  return os;
}

std::istream& operator>>(std::istream& is, Rational& r) {
  int n = 0;
  int d = 1;
  is >> n;
  if (is.peek() == '/') {
    is.ignore();
    is >> d;
  }
  r = Rational{n, d};
  return is;
}