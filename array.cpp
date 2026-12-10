#include "array.h"


template <typename T>
Array<T>::Array() {
  capacity_ = 8;
  arr_ = malloc(capacity_ * sizeof(T));
}

template <typename T>
Array<T>::Array(int capacity) {
  capacity_ = capacity;
  arr_ = malloc(capacity_ * sizeof(T));
}

template <typename T>
Array<T>::~Array() {
  free(arr_);
  arr_ = nullptr;
}

template <typename T>
int Array<T>::insert(const T& value) {
  insert(size_ - 1, value);
}

template <typename T>
int Array<T>::insert(int index, const T& value) {
  assert(index <= size_);

  if (size_ == capacity_) {
    resize_arr(capacity_ * 2);
  }

  // shift
  for (int i = size_; i < index; i--) {
    arr_[i + 1] = arr_[i];
  }

  arr_[index] = value;
  size_++;
}

template <typename T>
void Array<T>::resize_arr(const int new_capacity) {
  T* new_arr = malloc(new_capacity * sizeof(T));
  std::copy(arr_, arr_ + size_ + 1, new_arr);
  free(arr_);
  arr_ = new_arr;
  capacity_ = new_capacity;
}

template <typename T>
const T& operator[](int index) const {
  return arr_[index];
}

template <typename T>
T& operator[](int index) {
  return arr_[index];
}

template <typename T>
int Array<T>::size() const {
  return size_;
}
