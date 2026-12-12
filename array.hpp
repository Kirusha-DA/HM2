#pragma once

#include <stdlib.h>

#include <algorithm>
#include <cassert>
#include <memory>
#include <new>

template <typename T>
class Array final {
 public:
  Array();
  explicit Array(int capacity);
  Array(const Array<T>& other);
  Array(Array<T>&& other) noexcept;
  ~Array();
  int insert(const T& value);
  int insert(int index, const T& value);
  void remove(int index);
  const T& operator[](int index) const;
  T& operator[](int index);
  Array<T>& operator=(const Array<T>& other);
  Array<T>& operator=(Array<T>&& other) noexcept;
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
Array<T>::Array() : arr_((T*)malloc(capacity_ * sizeof(T))) {}

template <typename T>
Array<T>::Array(int capacity)
    : capacity_(capacity), arr_((T*)malloc(capacity_ * sizeof(T))) {
  assert(capacity >= 0);
}

template <typename T>
Array<T>::Array(const Array<T>& other)
    : size_(other.size_),
      capacity_(other.capacity_),
      arr_((T*)malloc(capacity_ * sizeof(T))) {
  std::uninitialized_copy(other.arr_, other.arr_ + other.size_, arr_);
}

template <typename T>
Array<T>::Array(Array<T>&& other) noexcept
    : size_(other.size_), capacity_(other.capacity_), arr_(other.arr_) {
  other.size_ = 0;
  other.capacity_ = 8;
  other.arr_ = nullptr;
}

template <typename T>
Array<T>::~Array() {
  for (int i = 0; i < size_; i++) arr_[i].~T();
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
    resize_arr(capacity_ == 0 ? 8 : capacity_ * 2);
  }

  // shift right
  for (int i = size_; i > index; i--) {
    new (&arr_[i]) T(std::move(arr_[i - 1]));
    arr_[i - 1].~T();
  }

  new (&arr_[index]) T(value);
  size_++;

  return index;
}

template <typename T>
void Array<T>::resize_arr(const int new_capacity) {
  T* new_arr = (T*)malloc(new_capacity * sizeof(T));
  for (int i = 0; i < size_; i++) {
    new (&new_arr[i]) T(std::move(arr_[i]));
    arr_[i].~T();
  }
  free(arr_);
  arr_ = new_arr;
  capacity_ = new_capacity;
}

template <typename T>
const T& Array<T>::operator[](int index) const {
  return arr_[index];
}

template <typename T>
Array<T>& Array<T>::operator=(const Array<T>& other) {
  if (this == &other) {
    return *this;
  }

  for (int i = 0; i < size_; i++) arr_[i].~T();
  free(arr_);

  size_ = other.size_;
  capacity_ = other.capacity_;

  arr_ = (T*)malloc(other.capacity_ * sizeof(T));
  std::uninitialized_copy(other.arr_, other.arr_ + other.size_, arr_);

  return *this;
}

template <typename T>
Array<T>& Array<T>::operator=(Array<T>&& other) noexcept {
  if (this == &other) {
    return *this;
  }

  for (int i = 0; i < size_; i++) arr_[i].~T();
  free(arr_);

  arr_ = other.arr_;
  size_ = other.size_;
  capacity_ = other.capacity_;

  other.arr_ = nullptr;
  other.size_ = 0;
  other.capacity_ = 8;

  return *this;
}

template <typename T>
T& Array<T>::operator[](int index) {
  return arr_[index];
}

template <typename T>
void Array<T>::remove(int index) {
  assert(index >= 0 && index <= size_);

  // shift left
  for (int i = index; i < size_ - 1; i++) {
    arr_[i].~T();
    new (&arr_[i]) T(std::move(arr_[i + 1]));
  }
  arr_[size_ - 1].~T();
  size_--;

  if (capacity_ > 8 && size_ < capacity_ / 4) {
    resize_arr(capacity_ / 2);
  }
}

template <typename T>
int Array<T>::size() const {
  return size_;
}

#include "const_iterator.hpp"
#include "iterator.hpp"
