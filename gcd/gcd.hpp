#pragma once

template <typename T>
T Gcd(T x, T y) {
  while (y != 0) {
    T temp = y;
    y = x % y;
    x = temp;
  }
  return x;
}