#include "string.hpp"

#include <algorithm>
#include <cctype>
#include <cstring>
#include <utility>

String::String() = default;

String::String(std::size_t size, char symbol) {
  if (size == 0) {
    return;
  }
  data_ = new char[size + 1];
  std::memset(data_, symbol, size);
  data_[size] = '\0';
  size_ = size;
  capacity_ = size;
}

String::String(const char* str) : String(str, str == nullptr ? 0 : std::strlen(str)) {
}

String::String(const char* str, std::size_t size) {
  if (size == 0 || str == nullptr) {
    return;
  }
  data_ = new char[size + 1];
  std::memcpy(data_, str, size);
  data_[size] = '\0';
  size_ = size;
  capacity_ = size;
}

String::String(const String& other) : String(other.data_, other.size_) {
}

String::String(String&& other) noexcept
    : data_(std::exchange(other.data_, nullptr))
    , size_(std::exchange(other.size_, 0))
    , capacity_(std::exchange(other.capacity_, 0)) {
}

String& String::operator=(const String& other) {
  if (this == &other) {
    return *this;
  }
  if (other.size_ > capacity_) {
    String copy(other);
    Swap(copy);
    return *this;
  }
  if (other.size_ > 0) {
    std::memcpy(data_, other.data_, other.size_);
  }
  size_ = other.size_;
  if (data_ != nullptr) {
    data_[size_] = '\0';
  }
  return *this;
}

String& String::operator=(String&& other) noexcept {
  if (this != &other) {
    delete[] data_;
    data_ = std::exchange(other.data_, nullptr);
    size_ = std::exchange(other.size_, 0);
    capacity_ = std::exchange(other.capacity_, 0);
  }
  return *this;
}

String::~String() {
  delete[] data_;
}

char& String::operator[](std::size_t idx) {
  return data_[idx];
}

const char& String::operator[](std::size_t idx) const {
  return data_[idx];
}

char& String::At(std::size_t idx) {
  if (idx >= size_) {
    throw StringOutOfRange{};
  }
  return data_[idx];
}

const char& String::At(std::size_t idx) const {
  if (idx >= size_) {
    throw StringOutOfRange{};
  }
  return data_[idx];
}

char& String::Front() {
  return data_[0];
}

const char& String::Front() const {
  return data_[0];
}

char& String::Back() {
  return data_[size_ - 1];
}

const char& String::Back() const {
  return data_[size_ - 1];
}

const char* String::CStr() const {
  return data_;
}

char* String::Data() {
  return data_;
}

const char* String::Data() const {
  return data_;
}

bool String::Empty() const {
  return size_ == 0;
}

std::size_t String::Size() const {
  return size_;
}

std::size_t String::Length() const {
  return size_;
}

std::size_t String::Capacity() const {
  return capacity_;
}

void String::Clear() {
  size_ = 0;
  if (data_ != nullptr) {
    data_[0] = '\0';
  }
}

void String::Swap(String& other) {
  std::swap(data_, other.data_);
  std::swap(size_, other.size_);
  std::swap(capacity_, other.capacity_);
}

void String::PopBack() {
  if (size_ == 0) {
    return;
  }
  --size_;
  data_[size_] = '\0';
}

void String::PushBack(char symbol) {
  if (size_ == capacity_) {
    Reserve(capacity_ == 0 ? 1 : capacity_ * 2);
  }
  data_[size_] = symbol;
  ++size_;
  data_[size_] = '\0';
}

String& String::operator+=(const String& other) {
  if (other.size_ == 0) {
    return *this;
  }
  const String copy(other);
  std::size_t needed = size_ + copy.size_;
  if (needed > capacity_) {
    Reserve(std::max(needed, capacity_ * 2));
  }
  std::memcpy(data_ + size_, copy.data_, copy.size_);
  size_ = needed;
  data_[size_] = '\0';
  return *this;
}

void String::Resize(std::size_t new_size, char symbol) {
  if (new_size > capacity_) {
    Reserve(new_size);
  }
  if (new_size > size_) {
    std::memset(data_ + size_, symbol, new_size - size_);
  }
  size_ = new_size;
  if (data_ != nullptr) {
    data_[size_] = '\0';
  }
}

void String::Reserve(std::size_t new_capacity) {
  if (new_capacity <= capacity_) {
    return;
  }
  char* new_data = new char[new_capacity + 1];
  if (size_ > 0) {
    std::memcpy(new_data, data_, size_);
  }
  new_data[size_] = '\0';
  delete[] data_;
  data_ = new_data;
  capacity_ = new_capacity;
}

void String::ShrinkToFit() {
  if (capacity_ == size_) {
    return;
  }
  if (size_ == 0) {
    delete[] data_;
    data_ = nullptr;
    capacity_ = 0;
    return;
  }
  char* new_data = new char[size_ + 1];
  std::memcpy(new_data, data_, size_);
  new_data[size_] = '\0';
  delete[] data_;
  data_ = new_data;
  capacity_ = size_;
}

String operator+(const String& lhs, const String& rhs) {
  String result;
  result.Reserve(lhs.Size() + rhs.Size());
  result += lhs;
  result += rhs;
  return result;
}

namespace {

int Compare(const String& lhs, const String& rhs) {
  std::size_t common = std::min(lhs.Size(), rhs.Size());
  for (std::size_t i = 0; i < common; ++i) {
    unsigned char a = static_cast<unsigned char>(lhs[i]);
    unsigned char b = static_cast<unsigned char>(rhs[i]);
    if (a != b) {
      return a < b ? -1 : 1;
    }
  }
  if (lhs.Size() == rhs.Size()) {
    return 0;
  }
  return lhs.Size() < rhs.Size() ? -1 : 1;
}

}  // namespace

bool operator<(const String& lhs, const String& rhs) {
  return Compare(lhs, rhs) < 0;
}

bool operator>(const String& lhs, const String& rhs) {
  return Compare(lhs, rhs) > 0;
}

bool operator<=(const String& lhs, const String& rhs) {
  return Compare(lhs, rhs) <= 0;
}

bool operator>=(const String& lhs, const String& rhs) {
  return Compare(lhs, rhs) >= 0;
}

bool operator==(const String& lhs, const String& rhs) {
  return Compare(lhs, rhs) == 0;
}

bool operator!=(const String& lhs, const String& rhs) {
  return Compare(lhs, rhs) != 0;
}

std::ostream& operator<<(std::ostream& os, const String& str) {
  if (str.Size() > 0) {
    os.write(str.CStr(), static_cast<std::streamsize>(str.Size()));
  }
  return os;
}

std::istream& operator>>(std::istream& is, String& str) {
  str.Clear();
  char symbol = '\0';
  while (is.get(symbol)) {
    if (!std::isspace(static_cast<unsigned char>(symbol))) {
      str.PushBack(symbol);
      break;
    }
  }
  while (is.get(symbol)) {
    if (std::isspace(static_cast<unsigned char>(symbol))) {
      break;
    }
    str.PushBack(symbol);
  }
  return is;
}