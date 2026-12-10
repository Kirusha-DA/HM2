#pragma once

#include <stdlib.h>

#include <algorithm>
#include <cassert>

template <typename T>
class Array final {
 public:
  Array();
  explicit Array(int capacity);
  ~Array();
  int insert(const T& value);
  int insert(int index, const T& value);
  void remove(int index);
  const T& operator[](int index) const;
  T& operator[](int index);
  int size() const;

  class Iterator;
  class ConstIterator;

  Iterator iterator();
  Iterator reverseIterator();

  ConstIterator iterator() const;
  ConstIterator reverseIterator() const;

 private:
  int size_ = 0;
  int capacity_ = 8;
  T* arr_ = nullptr;
  void resize_arr(const int new_capacity);
};

template <typename T>
Array<T>::Array() : arr_((T*)malloc(capacity_ * sizeof(T))) {
}

template <typename T>
Array<T>::Array(int capacity): capacity_(capacity), arr_((T*)malloc(capacity_ * sizeof(T))) {
}

template <typename T>
Array<T>::~Array() {
  free(arr_);
}

template <typename T>
int Array<T>::insert(const T& value) {
  return insert(size_, value);
}

template <typename T>
int Array<T>::insert(int index, const T& value) {
  assert(index >= 0);

  if (size_ == capacity_) {
    resize_arr(capacity_ * 2);
  }

  // shift right
  for (int i = size_; i > index; i--) {
    arr_[i] = arr_[i - 1];
  }

  arr_[index] = value;
  size_++;

  return index;
}

template <typename T>
void Array<T>::resize_arr(const int new_capacity) {
  T* new_arr = (T*)malloc(new_capacity * sizeof(T));
  std::copy(arr_, arr_ + size_, new_arr);
  free(arr_);
  arr_ = new_arr;
  capacity_ = new_capacity;
}

template <typename T>
const T& Array<T>::operator[](int index) const {
  return arr_[index];
}

template <typename T>
T& Array<T>::operator[](int index) {
  return arr_[index];
}

template <typename T>
void Array<T>::remove(int index) {
  assert(index >= 0 && index <= size_);

  if (size_ < capacity_ / 4) {
    resize_arr(capacity_ / 2);
  }

  // shift left
  for (int i = index + 1; i < size_; i++) {
    arr_[i - 1] = arr_[i];
  }
  size_--;
}

template <typename T>
int Array<T>::size() const {
  return size_;
}

#include "iterator.hpp"
#include "const_iterator.hpp"
