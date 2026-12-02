#ifndef MYSTL_ARRAY_H
#define MYSTL_ARRAY_H

#include <cstdlib>
#include <cerrno>
#include <stdexcept>


template <typename T, std::size_t N>
class Array
{
private:
    std::size_t m_capacity;
    std::size_t m_length;
    std::size_t m_size;           // size of object data (capacity) in bytes

    T* m_data;

public:
    // Constructor
    Array();

    // Destructor
    ~Array();

    // Assignment operator overlopad
    Array& operator= (T data[]);

    T& at(std::size_t pos) &;
    T at(std::size_t pos) &&;

    T& operator[] (std::size_t pos) &;
    T operator[] (std::size_t pos) &&;

    // Getters
    constexpr std::size_t size(){ return m_size; }
    std::size_t length(){ return m_length; }
    std::size_t capacity(){ return m_capacity; }
};


template <typename T, std::size_t N>
Array<T, N>::Array()
{
    std::size_t size = sizeof(T) * N;
    T* data = (T*) malloc(size);
    if(!data) throw ENOMEM;

    m_capacity = N;
    m_data = data;
    m_length = 0;
    m_size = size;
}


template <typename T, std::size_t N>
Array<T, N>::~Array()
{
    if(m_data) free(m_data);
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
T& Array<T, N>::at(std::size_t pos) &
{
    if(pos >= m_length) throw std::out_of_range("Cannot value at out of range position");
    return m_data[pos];
}


template <typename T, std::size_t N>
T Array<T, N>::at(std::size_t pos) &&
{
    if(pos >= m_length) throw std::out_of_range("Cannot value at out of range position");
    return m_data[pos];
}

#endif
