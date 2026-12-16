#ifndef MYSTL_VECTOR_CPP
#define MYSTL_VECTOR_CPP

#include <initializer_list>

#include "vector.hpp"

using std::size_t;
using std::initializer_list;

using namespace mystl;


static inline size_t smallestGreater2Power(size_t x)
{
    x |= x >> 1;
    x |= x >> 2;
    x |= x >> 4;
    x |= x >> 8;
    x |= x >> 16;
    x |= x >> 32;
    return x;
}


/*
 * Constructors
 */
template <typename T>
Vector<T>::Vector(){};


template <typename T>
Vector<T>::Vector(size_t length)
{
    m_capacity = smallestGreater2Power(length);
    m_data = new value_type[m_capacity];
}


template <typename T>
Vector<T>::Vector(size_t length, const value_type& value)
{
    m_capacity = smallestGreater2Power(length);
    m_data = new value_type[m_capacity];
    m_length = length;
    for(size_t i = 0; i < m_length; i++) m_data[i] = value;
}


template <typename T>
template <typename Iterator>
Vector<T>::Vector(Iterator begin, Iterator end)
{
    // Initialise m_data now or later in emplace_back??
    m_data = new int[0];
    Iterator it = begin;
    while(it != end) emplace_back(*it++);
}


template <typename T>
Vector<T>::Vector(const Vector& v)
{
    m_capacity = v.capacity();
    m_length = v.length();
    m_data = new value_type[m_capacity];
    for(size_t i = 0; i < m_length; i++) m_data[i] = v[i];
}


template <typename T>
Vector<T>::Vector(Vector&& v)
{
    m_capacity = v.capacity();
    m_length = v.length();
    m_data = v.data();
    v.m_data = nullptr;
}


template <typename T>
Vector<T>::Vector(initializer_list<value_type> ilist)
{
    m_data = new value_type[ilist.size()];
    // I could use auto, but I dont want to
    typename initializer_list<value_type>::iterator it = ilist.begin();
    typename initializer_list<value_type>::iterator end = ilist.end();
    size_t index = 0;
    while(it != end) m_data[index++] = *it++;
    m_capacity = index;
    m_length = index;
}


// Destructor
template <typename T>
Vector<T>::~Vector() { delete[] m_data; }


/*
 * Copy assignment operator
 */
template <typename T>
Vector<T>& Vector<T>::operator= (const Vector& v)
{
    delete[] m_data;
    m_capacity = v.capacity();
    m_length = v.length();
    m_data = new value_type[m_capacity];
    for(size_t i = 0; i < m_length; i++) m_data[i] = v[i];
    return *this;
}


template <typename T>
Vector<T>& Vector<T>::operator= (Vector&& v)
{
    delete[] m_data;
    m_data = v.data();
    m_capacity = v.capacity();
    m_length = v.length();
    v.m_data = nullptr;
    return *this;
}


template <typename T>
Vector<T>& Vector<T>::operator= (initializer_list<value_type> ilist)
{
    delete[] m_data;
    m_capacity = smallestGreater2Power(ilist.size());
    m_data = new value_type[m_capacity];
    typename initializer_list<value_type>::iterator it = ilist.begin();
    typename initializer_list<value_type>::iterator end = ilist.end();
    size_t index = 0;
    while(it != end){
        m_data[index++] = *it;
    }
    m_length = index;
    return *this;
}


/*
 * Iterators
 */
template <typename T>
auto Vector<T>::begin() -> iterator
{
    // If I were to use
    // return iterator(*this) + 0;
    // what would I use where the data is not contiguous??
    // Thats why I should use the iterator from pointer directly
    return m_data;
}


template <typename T>
auto Vector<T>::begin() const -> const_iterator
{
    return m_data;
}


template <typename T>
auto Vector<T>::end() -> iterator
{
    return m_data + length();
}


template <typename T>
auto Vector<T>::end() const -> const_iterator
{
    return m_data + length();
}


template <typename T>
auto Vector<T>::rbegin() -> reverse_iterator
{
    return m_data + length() - 1;
}


template <typename T>
auto Vector<T>::rbegin() const -> const_reverse_iterator
{
    return m_data + length() - 1;
}


template <typename T>
auto Vector<T>::rend() -> reverse_iterator
{
    return m_data - 1;
}


template <typename T>
auto Vector<T>::rend() const -> const_reverse_iterator
{
    return m_data - 1;
}


template <typename T>
auto Vector<T>::cbegin() const -> const_iterator
{
    return m_data;
}


template <typename T>
auto Vector<T>::cend() const -> const_iterator
{
    return m_data + length();
}


template <typename T>
auto Vector<T>::crbegin() const -> const_reverse_iterator
{
    return m_data + length() - 1;
}


template <typename T>
auto Vector<T>::crend() const -> const_reverse_iterator
{
    return m_data - 1;
}


/*
 * Capacity
 */
template <typename T>
size_t Vector<T>::length() { return m_length; }


template <typename T>
void Vector<T>::resize(size_t length)
{
}


template <typename T>
void Vector<T>::resize(size_t length, const_reference value)
{
}


template <typename T>
size_t Vector<T>::capacity() { return m_capacity; }


template <typename T>
bool Vector<T>::empty() { return !m_length; }


template <typename T>
void reserve(size_t capcity)
{
}


template <typename T>
void shrink_to_fit()
{
}


/*
 * Element access
 */
template <typename T>
auto Vector<T>::operator[] (size_t index) -> reference
{
}


template <typename T>
auto Vector<T>::operator[] (size_t index) const -> const_reference
{
}


template <typename T>
auto Vector<T>::at(size_t index) -> reference
{
}


template <typename T>
auto Vector<T>::at(size_t index) const -> const_reference
{
}


template <typename T>
auto Vector<T>::front() -> reference { return *m_data; }


template <typename T>
auto Vector<T>::front() const -> const_reference { return *m_data; }


template <typename T>
auto Vector<T>::back() -> reference
{
    return m_data + m_length - 1;
}


template <typename T>
auto Vector<T>::back() const -> const_reference
{
    return m_data + m_length - 1;
}


template <typename T>
auto Vector<T>::data() -> pointer { return m_data; }


template <typename T>
auto Vector<T>::data() const -> const_pointer { return m_data; }


/*
 * Modifiers
 */
template <typename T>
template <typename Iterator>
void Vector<T>::assign(Iterator begin, Iterator end)
{}


template <typename T>
void Vector<T>::assign(size_t length, const_reference value)
{}


template <typename T>
void Vector<T>::assign(initializer_list<value_type> ilist)
{}


template <typename T>
void Vector<T>::push_back(const_reference value){}


template <typename T>
void Vector<T>::push_back(value_type&& value){}


template <typename T>
void Vector<T>::pop_back(){}


template <typename T>
auto Vector<T>::insert(const_iterator position, const_reference value)
-> iterator
{}


template <typename T>
auto Vector<T>::insert(const_iterator position, value_type&& value)
-> iterator
{}


template <typename T>
auto Vector<T>::insert(
    const_iterator position, size_t length, const_reference value
) -> iterator
{}



template <typename T>
template <typename Iterator>
auto Vector<T>::insert(const_iterator position, Iterator begin, Iterator end)
-> iterator
{}


template <typename T>
auto Vector<T>::erase(const_iterator position) -> iterator {}


template <typename T>
auto Vector<T>::erase(const_iterator begin, const_iterator end) -> iterator {}


template <typename T>
void Vector<T>::swap(Vector& other){}


template <typename T>
void Vector<T>::clear() noexcept{}


template <typename T>
template <typename...Args>
auto Vector<T>::emplace(const_iterator position, Args&&... args) -> iterator {}


template <typename T>
template <typename...Args>
auto Vector<T>::emplace_back(Args&&... args) -> iterator {}


template <typename T>
bool operator==(const Vector<T>& lhs, const Vector<T>& rhs){}
template <typename T>
bool operator!=(const Vector<T>& lhs, const Vector<T>& rhs){}
template <typename T>
bool operator< (const Vector<T>& lhs, const Vector<T>& rhs){}
template <typename T>
bool operator<=(const Vector<T>& lhs, const Vector<T>& rhs){}
template <typename T>
bool operator> (const Vector<T>& lhs, const Vector<T>& rhs){}
template <typename T>
bool operator>=(const Vector<T>& lhs, const Vector<T>& rhs){}
template <typename T>
void swap(Vector<T>& v1, Vector<T>& v2){}

#endif
