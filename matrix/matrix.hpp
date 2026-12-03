#pragma once

#include <cmath>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <utility>

class MatrixOutOfRange : public std::out_of_range {
 public:
  MatrixOutOfRange() : std::out_of_range("Matrix out of range") {
  }
};

class MatrixIsDegenerateError : public std::runtime_error {
 public:
  MatrixIsDegenerateError() : std::runtime_error("Matrix is degenerate") {
  }
};

template <typename T, std::size_t R, std::size_t C>
struct Matrix {
  T data[R][C]{};

  [[nodiscard]] constexpr std::size_t RowsNumber() const noexcept {
    return R;
  }
  [[nodiscard]] constexpr std::size_t ColumnsNumber() const noexcept {
    return C;
  }

  T& operator()(std::size_t r, std::size_t c) noexcept {
    return data[r][c];
  }
  const T& operator()(std::size_t r, std::size_t c) const noexcept {
    return data[r][c];
  }

  T& At(std::size_t r, std::size_t c) {
    if (r >= R || c >= C) {
      throw MatrixOutOfRange{};
    }
    return data[r][c];
  }

  const T& At(std::size_t r, std::size_t c) const {
    if (r >= R || c >= C) {
      throw MatrixOutOfRange{};
    }
    return data[r][c];
  }

  Matrix& operator+=(const Matrix& other) {
    for (std::size_t i = 0; i < R; ++i) {
      for (std::size_t j = 0; j < C; ++j) {
        data[i][j] += other.data[i][j];
      }
    }
    return *this;
  }

  Matrix& operator-=(const Matrix& other) {
    for (std::size_t i = 0; i < R; ++i) {
      for (std::size_t j = 0; j < C; ++j) {
        data[i][j] -= other.data[i][j];
      }
    }
    return *this;
  }

  Matrix& operator*=(const Matrix<T, C, C>& other) {
    Matrix result{};
    for (std::size_t i = 0; i < R; ++i) {
      for (std::size_t j = 0; j < C; ++j) {
        for (std::size_t k = 0; k < C; ++k) {
          result.data[i][j] += data[i][k] * other.data[k][j];
        }
      }
    }
    *this = result;
    return *this;
  }

  Matrix& operator*=(const T& scalar) {
    for (std::size_t i = 0; i < R; ++i) {
      for (std::size_t j = 0; j < C; ++j) {
        data[i][j] *= scalar;
      }
    }
    return *this;
  }

  Matrix& operator/=(const T& scalar) {
    for (std::size_t i = 0; i < R; ++i) {
      for (std::size_t j = 0; j < C; ++j) {
        data[i][j] /= scalar;
      }
    }
    return *this;
  }
};

template <typename T, std::size_t R, std::size_t C>
Matrix<T, R, C> operator+(Matrix<T, R, C> lhs, const Matrix<T, R, C>& rhs) {
  return lhs += rhs;
}

template <typename T, std::size_t R, std::size_t C>
Matrix<T, R, C> operator-(Matrix<T, R, C> lhs, const Matrix<T, R, C>& rhs) {
  return lhs -= rhs;
}

template <typename T, std::size_t R, std::size_t C, std::size_t K>
Matrix<T, R, K> operator*(const Matrix<T, R, C>& lhs, const Matrix<T, C, K>& rhs) {
  Matrix<T, R, K> result{};
  for (std::size_t i = 0; i < R; ++i) {
    for (std::size_t j = 0; j < K; ++j) {
      for (std::size_t k = 0; k < C; ++k) {
        result(i, j) += lhs(i, k) * rhs(k, j);
      }
    }
  }
  return result;
}

template <typename T, std::size_t R, std::size_t C>
Matrix<T, R, C> operator*(Matrix<T, R, C> mat, const T& scalar) {
  return mat *= scalar;
}

template <typename T, std::size_t R, std::size_t C>
Matrix<T, R, C> operator*(const T& scalar, Matrix<T, R, C> mat) {
  return mat *= scalar;
}

template <typename T, std::size_t R, std::size_t C>
Matrix<T, R, C> operator/(Matrix<T, R, C> mat, const T& scalar) {
  return mat /= scalar;
}

template <typename T, std::size_t R, std::size_t C>
bool operator==(const Matrix<T, R, C>& lhs, const Matrix<T, R, C>& rhs) {
  for (std::size_t i = 0; i < R; ++i) {
    for (std::size_t j = 0; j < C; ++j) {
      if (!(lhs(i, j) == rhs(i, j))) {
        return false;
      }
    }
  }
  return true;
}

template <typename T, std::size_t R, std::size_t C>
bool operator!=(const Matrix<T, R, C>& lhs, const Matrix<T, R, C>& rhs) {
  return !(lhs == rhs);
}

template <typename T, std::size_t R, std::size_t C>
Matrix<T, C, R> GetTransposed(const Matrix<T, R, C>& mat) {
  Matrix<T, C, R> result{};
  for (std::size_t i = 0; i < R; ++i) {
    for (std::size_t j = 0; j < C; ++j) {
      result(j, i) = mat(i, j);
    }
  }
  return result;
}

template <typename T, std::size_t R, std::size_t C>
std::ostream& operator<<(std::ostream& os, const Matrix<T, R, C>& mat) {
  for (std::size_t i = 0; i < R; ++i) {
    for (std::size_t j = 0; j < C; ++j) {
      os << mat(i, j);
      if (j + 1 < C) {
        os << ' ';
      }
    }
    os << '\n';
  }
  return os;
}

template <typename T, std::size_t R, std::size_t C>
std::istream& operator>>(std::istream& is, Matrix<T, R, C>& mat) {
  for (std::size_t i = 0; i < R; ++i) {
    for (std::size_t j = 0; j < C; ++j) {
      is >> mat(i, j);
    }
  }
  return is;
}

template <typename T, std::size_t N>
Matrix<T, N, N>& Transpose(Matrix<T, N, N>& mat) {
  for (std::size_t i = 0; i < N; ++i) {
    for (std::size_t j = i + 1; j < N; ++j) {
      std::swap(mat(i, j), mat(j, i));
    }
  }
  return mat;
}

template <typename T, std::size_t N>
T Trace(const Matrix<T, N, N>& mat) {
  T sum = mat(0, 0);
  for (std::size_t i = 1; i < N; ++i) {
    sum += mat(i, i);
  }
  return sum;
}

template <typename T, std::size_t N>
T Determinant(const Matrix<T, N, N>& mat) {
  if constexpr (N == 1) {
    return mat(0, 0);
  } else {
    T det = 0;
    for (std::size_t j = 0; j < N; ++j) {
      Matrix<T, N - 1, N - 1> minor{};
      for (std::size_t r = 1; r < N; ++r) {
        std::size_t minor_c = 0;
        for (std::size_t c = 0; c < N; ++c) {
          if (c == j) {
            continue;
          }
          minor(r - 1, minor_c++) = mat(r, c);
        }
      }
      T term = mat(0, j) * Determinant(minor);
      if (j % 2 == 0) {
        det += term;
      } else {
        det -= term;
      }
    }
    return det;
  }
}

template <typename T, std::size_t N>
Matrix<T, N, N> GetInversed(const Matrix<T, N, N>& mat) {
  T det = Determinant(mat);
  if (det == 0) {
    throw MatrixIsDegenerateError{};
  }

  Matrix<T, N, N> result{};
  if constexpr (N == 1) {
    result(0, 0) = T(1) / mat(0, 0);
  } else {
    for (std::size_t i = 0; i < N; ++i) {
      for (std::size_t j = 0; j < N; ++j) {
        Matrix<T, N - 1, N - 1> minor{};
        std::size_t mr = 0;
        for (std::size_t r = 0; r < N; ++r) {
          if (r == i) {
            continue;
          }
          std::size_t mc = 0;
          for (std::size_t c = 0; c < N; ++c) {
            if (c == j) {
              continue;
            }
            minor(mr, mc++) = mat(r, c);
          }
          ++mr;
        }
        T cofactor = Determinant(minor);
        if ((i + j) % 2 != 0) {
          cofactor = T(0) - cofactor;
        }
        result(j, i) = cofactor / det;
      }
    }
  }
  return result;
}

template <typename T, std::size_t N>
Matrix<T, N, N>& Inverse(Matrix<T, N, N>& mat) {
  mat = GetInversed(mat);
  return mat;
}

#define MATRIX_SQUARE_MATRIX_IMPLEMENTED