#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <cassert>
#include <cstdlib>
#include <new>
#include <type_traits>
#include <utility>

template <typename T>
class Array final {
 public:
  class Iterator;
  class ConstIterator;

  static constexpr int kDefaultCapacity = 8;
  static constexpr double kGrowthFactor = 2.0;

  Array();
  explicit Array(int capacity);
  ~Array();

  Array(const Array& other);
  Array& operator=(const Array& other);
  Array(Array&& other) noexcept;
  Array& operator=(Array&& other) noexcept;

  int insert(const T& value);
  int insert(int index, const T& value);
  void remove(int index);

  const T& operator[](int index) const;
  T& operator[](int index);

  int size() const;

  Iterator iterator();
  ConstIterator iterator() const;
  Iterator reverseIterator();
  ConstIterator reverseIterator() const;

  Iterator begin();
  Iterator end();
  ConstIterator begin() const;
  ConstIterator end() const;
  ConstIterator cbegin() const;
  ConstIterator cend() const;

 private:
  T* data_;
  int size_;
  int capacity_;

  void grow(int min_capacity);
  void destroy_all();
  void move_or_copy_construct(T* dest, T* src);
  void shift_right(int index);
  void shift_left(int index);
  void swap(Array& other) noexcept;
};

template <typename T>
Array<T>::Array() : data_(nullptr), size_(0), capacity_(0) {
  capacity_ = kDefaultCapacity;
  data_ = static_cast<T*>(std::malloc(capacity_ * sizeof(T)));
}

template <typename T>
Array<T>::Array(int capacity) : data_(nullptr), size_(0), capacity_(0) {
  capacity_ = capacity > 0 ? capacity : kDefaultCapacity;
  data_ = static_cast<T*>(std::malloc(capacity_ * sizeof(T)));
}

template <typename T>
Array<T>::~Array() {
  destroy_all();
}

template <typename T>
Array<T>::Array(const Array& other) : data_(nullptr), size_(0), capacity_(0) {
  if (other.size_ > 0) {
    capacity_ = other.capacity_;
    size_ = other.size_;
    data_ = static_cast<T*>(std::malloc(capacity_ * sizeof(T)));
    for (int i = 0; i < size_; ++i) {
      new (&data_[i]) T(other.data_[i]);
    }
  }
}

template <typename T>
Array<T>& Array<T>::operator=(const Array& other) {
  if (this != &other) {
    Array tmp(other);
    swap(tmp);
  }
  return *this;
}

template <typename T>
Array<T>::Array(Array&& other) noexcept
    : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
  other.data_ = nullptr;
  other.size_ = 0;
  other.capacity_ = 0;
}

template <typename T>
Array<T>& Array<T>::operator=(Array&& other) noexcept {
  if (this != &other) {
    destroy_all();
    data_ = other.data_;
    size_ = other.size_;
    capacity_ = other.capacity_;
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }
  return *this;
}

template <typename T>
void Array<T>::swap(Array& other) noexcept {
  std::swap(data_, other.data_);
  std::swap(size_, other.size_);
  std::swap(capacity_, other.capacity_);
}

template <typename T>
int Array<T>::insert(const T& value) {
  return insert(size_, value);
}

template <typename T>
int Array<T>::insert(int index, const T& value) {
  assert(index >= 0 && index <= size_);
  if (size_ == capacity_) {
    grow(size_ + 1);
  }
  shift_right(index);
  new (&data_[index]) T(value);
  ++size_;
  return index;
}

template <typename T>
void Array<T>::remove(int index) {
  assert(index >= 0 && index < size_);
  data_[index].~T();
  shift_left(index);
}

template <typename T>
const T& Array<T>::operator[](int index) const {
  assert(index >= 0 && index < size_);
  return data_[index];
}

template <typename T>
T& Array<T>::operator[](int index) {
  assert(index >= 0 && index < size_);
  return data_[index];
}

template <typename T>
int Array<T>::size() const {
  return size_;
}

template <typename T>
void Array<T>::grow(int min_capacity) {
  if (capacity_ >= min_capacity) {
    return;
  }
  int new_capacity = capacity_ == 0
      ? kDefaultCapacity
      : static_cast<int>(capacity_ * kGrowthFactor);
  if (new_capacity < min_capacity) {
    new_capacity = min_capacity;
  }
  if (new_capacity < 1) {
    new_capacity = 1;
  }
  T* new_data = static_cast<T*>(std::malloc(new_capacity * sizeof(T)));
  for (int i = 0; i < size_; ++i) {
    move_or_copy_construct(&new_data[i], &data_[i]);
  }
  std::free(data_);
  data_ = new_data;
  capacity_ = new_capacity;
}

template <typename T>
void Array<T>::destroy_all() {
  for (int i = 0; i < size_; ++i) {
    data_[i].~T();
  }
  std::free(data_);
  data_ = nullptr;
  size_ = 0;
  capacity_ = 0;
}

template <typename T>
void Array<T>::move_or_copy_construct(T* dest, T* src) {
  if constexpr (std::is_move_constructible_v<T>) {
    new (dest) T(std::move(*src));
    src->~T();
  } else {
    new (dest) T(*src);
    src->~T();
  }
}

template <typename T>
void Array<T>::shift_right(int index) {
  for (int i = size_; i > index; --i) {
    move_or_copy_construct(&data_[i], &data_[i - 1]);
  }
}

template <typename T>
void Array<T>::shift_left(int index) {
  for (int i = index; i < size_ - 1; ++i) {
    move_or_copy_construct(&data_[i], &data_[i + 1]);
  }
  --size_;
}

template <typename T>
typename Array<T>::Iterator Array<T>::iterator() {
  return Iterator(this, 0, false);
}

template <typename T>
typename Array<T>::ConstIterator Array<T>::iterator() const {
  return ConstIterator(this, 0, false);
}

template <typename T>
typename Array<T>::Iterator Array<T>::reverseIterator() {
  return Iterator(this, size_ - 1, true);
}

template <typename T>
typename Array<T>::ConstIterator Array<T>::reverseIterator() const {
  return ConstIterator(this, size_ - 1, true);
}

template <typename T>
typename Array<T>::Iterator Array<T>::begin() {
  return Iterator(this, 0, false);
}

template <typename T>
typename Array<T>::Iterator Array<T>::end() {
  return Iterator(this, size_, false);
}

template <typename T>
typename Array<T>::ConstIterator Array<T>::begin() const {
  return ConstIterator(this, 0, false);
}

template <typename T>
typename Array<T>::ConstIterator Array<T>::end() const {
  return ConstIterator(this, size_, false);
}

template <typename T>
typename Array<T>::ConstIterator Array<T>::cbegin() const {
  return ConstIterator(this, 0, false);
}

template <typename T>
typename Array<T>::ConstIterator Array<T>::cend() const {
  return ConstIterator(this, size_, false);
}

template <typename T>
class Array<T>::Iterator {
 public:
  Iterator(Array* array, int index, bool reversed = false)
      : array_(array), index_(index), reversed_(reversed) {}

  const T& get() const {
    return (*array_)[index_];
  }

  void set(const T& value) {
    (*array_)[index_] = value;
  }

  void next() {
    reversed_ ? --index_ : ++index_;
  }

  bool hasNext() const {
    return reversed_ ? index_ >= 0 : index_ < array_->size();
  }

  T& operator*() {
    return (*array_)[index_];
  }

  Iterator& operator++() {
    reversed_ ? --index_ : ++index_;
    return *this;
  }

  Iterator operator++(int) {
    Iterator tmp = *this;
    reversed_ ? --index_ : ++index_;
    return tmp;
  }

  bool operator==(const Iterator& other) const {
    return array_   == other.array_ &&
           index_   == other.index_ &&
           reversed_ == other.reversed_;
  }

  bool operator!=(const Iterator& other) const {
    return !(*this == other);
  }

 private:
  Array* array_;
  int index_;
  bool reversed_;
};

template <typename T>
class Array<T>::ConstIterator {
 public:
  ConstIterator(const Array* array, int index, bool reversed = false)
      : array_(array), index_(index), reversed_(reversed) {}

  const T& get() const {
    return (*array_)[index_];
  }

  void set(const T& value) {
    const_cast<Array*>(array_)->operator[](index_) = value;
  }

  void next() {
    reversed_ ? --index_ : ++index_;
  }

  bool hasNext() const {
    return reversed_ ? index_ >= 0 : index_ < array_->size();
  }

  const T& operator*() const {
    return (*array_)[index_];
  }

  ConstIterator& operator++() {
    reversed_ ? --index_ : ++index_;
    return *this;
  }

  ConstIterator operator++(int) {
    ConstIterator tmp = *this;
    reversed_ ? --index_ : ++index_;
    return tmp;
  }

  bool operator==(const ConstIterator& other) const {
    return array_    == other.array_    &&
           index_    == other.index_    &&
           reversed_ == other.reversed_;
  }

  bool operator!=(const ConstIterator& other) const {
    return !(*this == other);
  }

 private:
  const Array* array_;
  int index_;
  bool reversed_;
};

#endif
