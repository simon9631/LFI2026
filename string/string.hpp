#pragma once

#include <cstddef>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

class StringOutOfRange : public std::out_of_range {
 public:
  StringOutOfRange() : std::out_of_range("StringOutOfRange") {
  }
};

class String {
 public:
  String();
  String(std::size_t size, char symbol);
  String(const char* str);  // NOLINT
  String(const char* str, std::size_t size);
  String(const String& other);
  String(String&& other) noexcept;
  String& operator=(const String& other);
  String& operator=(String&& other) noexcept;
  ~String();

  char& operator[](std::size_t idx);
  const char& operator[](std::size_t idx) const;
  char& At(std::size_t idx);
  const char& At(std::size_t idx) const;
  char& Front();
  const char& Front() const;
  char& Back();
  const char& Back() const;

  const char* CStr() const;
  char* Data();
  const char* Data() const;

  bool Empty() const;
  std::size_t Size() const;
  std::size_t Length() const;
  std::size_t Capacity() const;

  void Clear();
  void Swap(String& other);
  void PopBack();
  void PushBack(char symbol);
  String& operator+=(const String& other);
  void Resize(std::size_t new_size, char symbol);
  void Reserve(std::size_t new_capacity);
  void ShrinkToFit();

 private:
  char* data_ = nullptr;
  std::size_t size_ = 0;
  std::size_t capacity_ = 0;
};

String operator+(const String& lhs, const String& rhs);

bool operator<(const String& lhs, const String& rhs);
bool operator>(const String& lhs, const String& rhs);
bool operator<=(const String& lhs, const String& rhs);
bool operator>=(const String& lhs, const String& rhs);
bool operator==(const String& lhs, const String& rhs);
bool operator!=(const String& lhs, const String& rhs);

std::ostream& operator<<(std::ostream& os, const String& str);
std::istream& operator>>(std::istream& is, String& str);