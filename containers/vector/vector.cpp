#ifndef MYSTL_VECTOR_CPP
#define MYSTL_VECTOR_CPP

#include <initializer_list>

#include "vector.hpp"

using std::size_t;
using std::initializer_list;

using namespace mystl;

/*
 * Constructors
 */
template <typename T>
Vector<T>::Vector(){};

template <typename T>
Vector<T>::Vector(size_t length)
{
   m_length = length;
}

template <typename T>
Vector<T>::Vector(size_t length, const value_type& value)
{
    // Should I use power of 2 to allocate memory??
    m_data = new T[length];
    for(reference obj: m_data) obj = value;
    m_length = length;
    m_size = sizeof(value_type) * m_length;
    m_capacity = m_length;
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
   // Should I use v.capacity() or v.length()??
   m_data = new value_type[v.capacity()];
   for(size_t i = 0; i < v.length(); i++) m_data[i] = v[i];
   m_capacity = v.capacity();
   m_length = v.length();
   m_size = v.size();
}

template <typename T>
Vector<T>::Vector(Vector&& v)
{
    m_data = v.data();
    m_capacity = v.capacity();
    m_length = v.length();
    m_size = v.size();
}

template <typename T>
Vector<T>::Vector(initializer_list<value_type> ilist)
{
    m_data = new value_type[ilist.size()];
    typename initializer_list<value_type>::iterator it = ilist.begin();
    typename initializer_list<value_type>::iterator end = ilist.end();
    size_t index = 0;
    while(it != end){
        m_data[index++] = *it;
    }
    m_capacity = index;
    m_length = index;
    m_size = sizeof(value_type) * index;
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
    Vector<T> temp(v);
    return temp;
}


template <typename T>
Vector<T>& Vector<T>::operator= (Vector&& v)
{
    delete[] m_data;
    m_data = v.data();
    m_capacity = v.capacity();
    m_length = v.length();
    m_size = v.size();
    return *this;
}


template <typename T>
Vector<T>& Vector<T>::operator= (initializer_list<value_type> ilist)
{
    delete[] m_data;
    m_data = new value_type[ilist.size()];
    typename initializer_list<value_type>::iterator it = ilist.begin();
    typename initializer_list<value_type>::iterator end = ilist.end();
    size_t index = 0;
    while(it != end){
        m_data[index++] = *it;
    }
    m_capacity = index;
    m_length = index;
    m_size = sizeof(value_type) * index;
    return *this;
}

#endif
