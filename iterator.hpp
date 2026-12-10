#pragma once

#include "array.hpp"

template <typename T>
class Array<T>::Iterator final {
 public:
  Iterator(const Array& arr, const bool is_reverse);
  const T& get() const;
  void set(const T& value);
  void next();
  bool hasNext() const;

 private:
  T* curr_ptr_ = nullptr;
  T* end_ptr_ = nullptr;
  bool is_reverse_ = false;
};

template <typename T>
Array<T>::Iterator Array<T>::iterator() {
  return Iterator(*this, false);
}

template <typename T>
Array<T>::Iterator Array<T>::reverseIterator() {
  return Iterator(*this, true);
}

template <typename T>
Array<T>::Iterator::Iterator(const Array& arr, const bool is_reverse)
    : is_reverse_(is_reverse) {
  if (is_reverse) {
    curr_ptr_ = arr.arr_ + arr.size_ - 1;
    end_ptr_ = arr.arr_ - 1;
  } else {
    curr_ptr_ = arr.arr_;
    end_ptr_ = arr.arr_ + arr.size_;
  }
}

template <typename T>
const T& Array<T>::Iterator::get() const {
  assert(hasNext());
  return *curr_ptr_;
}

template <typename T>
void Array<T>::Iterator::set(const T& value) {
  assert(hasNext());
  *curr_ptr_ = value;
}

template <typename T>
void Array<T>::Iterator::next() {
  assert(hasNext());
  if (is_reverse_) {
    curr_ptr_--;
  } else {
    curr_ptr_++;
  }
}

template <typename T>
bool Array<T>::Iterator::hasNext() const {
  return curr_ptr_ != end_ptr_;
}
