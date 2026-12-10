#pragma once

#include "array.hpp"

template <typename T>
class Array<T>::ConstIterator final {
 public:
  ConstIterator(const Array& arr, const bool is_reverse);
  const T& get() const;
  void next();
  bool hasNext() const;

 private:
  const T* curr_ptr_ = nullptr;
  T* end_ptr_ = nullptr;
  bool is_reverse_ = false;
};

template <typename T>
Array<T>::ConstIterator Array<T>::iterator() const {
  return ConstIterator(*this, false);
}

template <typename T>
Array<T>::ConstIterator Array<T>::reverseIterator() const {
  return ConstIterator(*this, true);
}

template <typename T>
Array<T>::ConstIterator::ConstIterator(const Array& arr, const bool is_reverse)
    : is_reverse_(is_reverse) {
  if (is_reverse) {
    curr_ptr_ = arr.arr_ + arr.size_;
    end_ptr_ = arr.arr_ - 1;
  } else {
    curr_ptr_ = arr.arr_;
    end_ptr_ = arr.arr_ + arr.size_;
  }
}

template <typename T>
const T& Array<T>::ConstIterator::get() const {
  assert(hasNext());
  return *curr_ptr_;
}

template <typename T>
void Array<T>::ConstIterator::next() {
  assert(hasNext());
  if (is_reverse_) {
    curr_ptr_--;
  } else {
    curr_ptr_++;
  }
}

template <typename T>
bool Array<T>::ConstIterator::hasNext() const {
  return curr_ptr_ != end_ptr_;
}