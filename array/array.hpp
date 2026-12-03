#pragma once

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <utility>

class ArrayOutOfRange : public std::out_of_range {
 public:
  ArrayOutOfRange() : std::out_of_range("Array out of range") {
  }
};

template <typename T, std::size_t N>
struct Array {
  T data[N];

  constexpr T& operator[](std::size_t idx) {
    return data[idx];
  }

  constexpr const T& operator[](std::size_t idx) const {
    return data[idx];
  }

  T& At(std::size_t idx) {
    if (idx >= N) {
      throw ArrayOutOfRange();
    }
    return data[idx];
  }

  const T& At(std::size_t idx) const {
    if (idx >= N) {
      throw ArrayOutOfRange();
    }
    return data[idx];
  }

  T& Front() {
    return data[0];
  }
  const T& Front() const {
    return data[0];
  }

  T& Back() {
    return data[N - 1];
  }
  const T& Back() const {
    return data[N - 1];
  }

  T* Data() {
    return data;
  }
  const T* Data() const {
    return data;
  }

  constexpr std::size_t Size() const {
    return N;
  }
  constexpr bool Empty() const {
    return N == 0;
  }

  void Fill(const T& value) {
    for (std::size_t i = 0; i < N; ++i) {
      data[i] = value;
    }
  }

  void Swap(Array<T, N>& other) {
    for (std::size_t i = 0; i < N; ++i) {
      std::swap(data[i], other.data[i]);
    }
  }
};

template <typename T>
constexpr std::size_t GetSize(const T&) {
  return 0;
}

template <typename T, std::size_t N>
constexpr std::size_t GetSize(const T (&)[N]) {
  return N;
}

template <typename T>
constexpr std::size_t GetRank(const T&) {
  return 0;
}

template <typename T, std::size_t N>
constexpr std::size_t GetRank(const T (&)[N]) {
  return 1;
}

template <typename T, std::size_t N, std::size_t M>
constexpr std::size_t GetRank(const T (&)[N][M]) {
  return 2;
}

template <typename T, std::size_t N, std::size_t M, std::size_t K>
constexpr std::size_t GetRank(const T (&)[N][M][K]) {
  return 3;
}

template <typename T>
constexpr std::size_t GetNumElements(const T&) {
  return 1;
}

template <typename T, std::size_t N>
constexpr std::size_t GetNumElements(const T (&)[N]) {
  return N;
}

template <typename T, std::size_t N, std::size_t M>
constexpr std::size_t GetNumElements(const T (&)[N][M]) {
  return N * M;
}

template <typename T, std::size_t N, std::size_t M, std::size_t K>
constexpr std::size_t GetNumElements(const T (&)[N][M][K]) {
  return N * M * K;
}