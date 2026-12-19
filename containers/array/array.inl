#ifndef MYSTL_ARRAY_INL
#define MYSTL_ARRAY_INL

#include <stdexcept>

#include "array.hpp"
#include "../../algorithms/algorithms.hpp"

using namespace mystl;

// Default Constructor
template <typename T, std::size_t N>
Array<T, N>::Array()
{
    if(!N) return;

    m_data = new T[N];
    m_length = N;
    m_size = sizeof(T) * N;
}

// Constructor using initializer_list
template <typename T, std::size_t N>
Array<T, N>::Array(std::initializer_list<T> ilist)
{
    if(!N) return;

    delete[] m_data;

    m_data = new T[N];
    m_length = N;
    m_size = sizeof(T) * N;

    int i = 0;
    for(
        typename std::initializer_list<T>::const_iterator it = ilist.begin();
        it != ilist.end() && i < N;
        it++, i++
    ) m_data[i] = *it;
}


// Copy Constructor
template <typename T, std::size_t N>
Array<T, N>::Array(Array<T, N>& other)
{
    if(!N) return;
    delete[] m_data;

    m_data = new T[N];
    m_length = N;
    m_size = sizeof(T) * N;

    for(int i = 0; i < N; i++) m_data[i] = other[i];
}


// Destructor
template <typename T, std::size_t N>
Array<T, N>::~Array()
{
    delete[] m_data;
}


/*
 * Operator overloads
 */
template<typename T, std::size_t N>
Array<T, N>& Array<T, N>::operator= (std::initializer_list<T> ilist) &
{
    int i = 0;
    for(
        typename std::initializer_list<T>::iterator it = ilist.begin();
        it != ilist.end() && i < N;
        it++, i++
    ){
        m_data[i] = *it;
    }
    return *this;
}

template<typename T, std::size_t N>
Array<T, N>& Array<T, N>::operator= (Array<T, N>& other) &
{
    for(int i = 0; i < N; i++){
        m_data[i] = other.m_data[i];
    }

    return *this;
}


template <typename T, std::size_t N>
T& Array<T, N>::operator[] (std::size_t pos) &
{
    return m_data[pos];
}


template <typename T, std::size_t N>
T Array<T, N>::operator[] (std::size_t pos) &&
{
    return m_data[pos];
}


template <typename T, std::size_t N>
bool operator== (Array<T, N> lhs, Array<T, N> rhs)
{
    for(int i = 0; i < N; i++){
        if(lhs.m_data[i] != rhs.m_data[i]) return false;
    }

    return true;
}


template <typename T, std::size_t N>
bool operator!= (Array<T, N> lhs, Array<T, N> rhs)
{
    return !operator== (lhs, rhs);
}


template <typename T, std::size_t N>
bool operator< (Array<T, N> lhs, Array<T, N> rhs)
{
    return lexicographical_compare(lhs.begin(), lhs.end(), rhs.begin(), rhs.end());
}


template <typename T, std::size_t N>
bool operator<= (Array<T, N> lhs, Array<T, N> rhs)
{
    return !lexicographical_compare(rhs.begin(), rhs.end(), lhs.begin(), lhs.end());
}


template <typename T, std::size_t N>
bool operator> (Array<T, N> lhs, Array<T, N> rhs)
{
    return lexicographical_compare(rhs.begin(), rhs.end(), lhs.begin(), lhs.end());
}


template <typename T, std::size_t N>
bool operator>= (Array<T, N> lhs, Array<T, N> rhs)
{
    return !lexicographical_compare(lhs.begin(), lhs.end(), rhs.begin(), rhs.end());
}


/*
 * Member functions
 */
template <typename T, std::size_t N>
T& Array<T, N>::at(std::size_t pos) &
{
    if(pos >= m_length) throw std::out_of_range(
        "Cannot access value at out of range position"
    );
    return m_data[pos];
}

template <typename T, std::size_t N>
T Array<T, N>::at(std::size_t pos) &&
{
    if(pos >= m_length) throw std::out_of_range(
        "Cannot access value at out of range position"
    );
    return m_data[pos];
}

template <typename T, std::size_t N>
T& Array<T, N>::front() &
{
    return m_data[0];
}

template <typename T, std::size_t N>
T Array<T, N>::front() &&
{
    return m_data[0];
}


template <typename T, std::size_t N>
T& Array<T, N>::back() &
{
    return m_data[m_length - 1];
}

template <typename T, std::size_t N>
T Array<T, N>::back() &&
{
    return m_data[m_length - 1];
}


template <typename T, std::size_t N>
typename Array<T, N>::iterator Array<T, N>::begin()
{
    return Array<T, N>::iterator(*this);
}


template <typename T, std::size_t N>
typename Array<T, N>::iterator Array<T, N>::end()
{
    return Array<T, N>::iterator(*this) + N;
}

template <typename T, std::size_t N>
bool Array<T, N>::empty(){
    return !N;
}



template <typename T, std::size_t N>
void Array<T, N>::fill(const T& value){
    for(int i = 0; i < N; i++) m_data[i] = value;
}


template <typename T, std::size_t N>
void Array<T, N>::swap(Array<T, N>& other)
{
    T* temp = other.m_data;
    other.m_data = m_data;
    m_data = temp;
}

#endif
