#pragma once
#include <cassert>
#include <iostream>

using std::swap;

template<typename T>
class Vector {
private:
    size_t _size;
    size_t _capacity;
    T* _data;

public:
    // 构造与析构
    Vector(size_t size = 0, const T& x = T());
    Vector(const Vector<T>& other);
    ~Vector();

    // 赋值与交换
    Vector<T>& operator=(const Vector<T>& other);
    void swap(Vector<T>& other);

    // 容量相关
    void reserve(size_t new_capacity = -1);
    void resize(size_t new_size, const T& x = T());
    size_t size() const { return _size; }
    size_t capacity() const { return _capacity; }
    bool empty() const { return _size == 0; }
    void clear();

    // 元素访问
    T& operator[](size_t index);
    const T& operator[](size_t index) const;
    T& at(size_t index);
    T& front() { return _data[0]; }
    T& back() { return _data[_size - 1]; }
    T* data() { return _data; }
    const T* data() const { return _data; }

    // 修改器
    void push_back(const T& x);
    void pop_back();
    void assign(size_t size, const T& x = T());
    T* insert(T* pos, const T& value);
    // T* insert(T* pos, const Vector<T>& rhs); 懒得写了，回头再说吧

    // 迭代器 (简单指针模拟)
    T* begin() { return _data; }
    T* end() { return _data + _size; }
};

template<typename T>
Vector<T>::Vector(size_t size, const T& x) {
    assert(size >= 0);
    _size = size;
    _capacity = std::max<size_t>(size, 5);
    _data = new T[_capacity];
    for (size_t i = 0; i < _size; ++i)
        _data[i] = x;
}

template<typename T>
Vector<T>::Vector(const Vector<T>& other) {
    _size = other._size;
    _capacity = other._capacity;
    _data = new T[_capacity];
    for (size_t i = 0; i < _size; ++i) {
        _data[i] = other._data[i];
    }
}

template<typename T>
Vector<T>::~Vector() {
    delete[] _data;
}

template<typename T>
void Vector<T>::swap(Vector<T>& other) {
    std::swap(_size, other._size);
    std::swap(_capacity, other._capacity);
    std::swap(_data, other._data);
}

template<typename T>
Vector<T>& Vector<T>::operator=(const Vector<T>& other) {
    if (this != &other) {
        // Copy-and-Swap
        Vector<T> temp(other);
        this->swap(temp);
    }
    return *this;
}

template<typename T>
void Vector<T>::reserve(size_t new_capacity) {
    if (new_capacity == -1)
        new_capacity = (_capacity == 0) ? 1 : _capacity * 2;

    if (new_capacity <= _capacity) return;

    T* new_data = new T[new_capacity];
    for (size_t i = 0; i < _size; ++i)
        new_data[i] = _data[i];

    delete[] _data;
    _data = new_data;
    _capacity = new_capacity;
}

template<typename T>
void Vector<T>::resize(size_t new_size, const T& x) {
    if (new_size > _capacity)
        reserve(new_size);

    for (size_t i = _size; i < new_size; ++i)
        _data[i] = x;

    _size = new_size;
}

template<typename T>
void Vector<T>::push_back(const T& x) {
    if (_size == _capacity)
        reserve();
    _data[_size++] = x;
}

template<typename T>
void Vector<T>::pop_back() {
    assert(!empty());
    _size--;
}

template<typename T>
inline void Vector<T>::assign(size_t size, const T& x) {
    if (size > _capacity)
        reserve(size);

    for (size_t i = 0; i < size; ++i)
        _data[i] = x;

    _size = size;
}

template<typename T>
T& Vector<T>::at(size_t index) {
    assert(index >= 0 && index < _size);
    return _data[index];
}

template<typename T>
T& Vector<T>::operator[](size_t index) {
    return _data[index];
}

template<typename T>
const T& Vector<T>::operator[](size_t index) const {
    return _data[index];
}

template<typename T>
T* Vector<T>::insert(T* pos, const T& value) {
    size_t n = pos - begin(); // 记录偏移量，防止 reserve 后指针失效
    if (_size + 1 > _capacity)
        reserve();

    pos = begin() + n; // 重新指向新内存地址
    for (size_t i = _size; i > n; --i) {
        _data[i] = _data[i - 1];
    }
    _data[n] = value;
    _size++;
    return begin() + n;
}

template<typename T>
void Vector<T>::clear() {
    _size = 0;
}