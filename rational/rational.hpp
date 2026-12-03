#pragma once

#include <iostream>
#include <stdexcept>

class RationalDivisionByZero : public std::runtime_error {
 public:
  RationalDivisionByZero() : std::runtime_error("Division by zero") {
  }
};

class Rational {
 public:
  Rational() noexcept;
  Rational(int num) noexcept;  // NOLINT
  Rational(int num, int den);

  [[nodiscard]] int GetNumerator() const noexcept;
  [[nodiscard]] int GetDenominator() const noexcept;

  void SetNumerator(int num) noexcept;
  void SetDenominator(int den);

  Rational& operator+=(const Rational& other) noexcept;
  Rational& operator-=(const Rational& other) noexcept;
  Rational& operator*=(const Rational& other) noexcept;
  Rational& operator/=(const Rational& other);

  Rational& operator++() noexcept;
  Rational operator++(int) noexcept;
  Rational& operator--() noexcept;
  Rational operator--(int) noexcept;

  Rational operator+() const noexcept;
  Rational operator-() const noexcept;

 private:
  int num_ = 0;
  int den_ = 1;

  void Reduce() noexcept;
};

Rational operator+(Rational lhs, const Rational& rhs) noexcept;
Rational operator-(Rational lhs, const Rational& rhs) noexcept;
Rational operator*(Rational lhs, const Rational& rhs) noexcept;
Rational operator/(Rational lhs, const Rational& rhs);

bool operator==(const Rational& lhs, const Rational& rhs) noexcept;
bool operator!=(const Rational& lhs, const Rational& rhs) noexcept;
bool operator<(const Rational& lhs, const Rational& rhs) noexcept;
bool operator>(const Rational& lhs, const Rational& rhs) noexcept;
bool operator<=(const Rational& lhs, const Rational& rhs) noexcept;
bool operator>=(const Rational& lhs, const Rational& rhs) noexcept;

std::ostream& operator<<(std::ostream& os, const Rational& r);
std::istream& operator>>(std::istream& is, Rational& r);