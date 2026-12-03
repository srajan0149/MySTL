#ifndef MYSTL_ARRAY_H
#define MYSTL_ARRAY_H

#include <cstdlib>
#include <cerrno>
#include <stdexcept>


template <typename T, std::size_t N>
class Array
{
private:
    // In array, capacity and length are same
    // std::size_t m_capacity;
    std::size_t m_length;
    std::size_t m_size;           // size of object data (capacity) in bytes

    T* m_data;

public:
    // Default Constructor
    Array();

    // Copy Constructor
    Array(Array<T, N>& other);

    // Destructor
    ~Array();

    /*
     * Costexpr Getters
     */
    constexpr std::size_t capacity(){ return m_length ; }
    constexpr std::size_t data(){ return m_data; }
    constexpr std::size_t length(){ return m_length; }
    constexpr std::size_t size(){ return m_size; }

    /*
     * Operator overloads
     */
    Array<T, N>& operator= (T data[]) &;
    Array<T, N>& operator= (Array<T, N>& other) &;

    T& operator[] (std::size_t pos) &;
    T operator[] (std::size_t pos) &&;

    // Non-member functions for operator overloads
    friend bool operator== (Array<T, N>& lhs, Array<T, N>& rhs);
    friend bool operator!= (Array<T, N>& lhs, Array<T, N>& rhs);
    friend bool operator< (Array<T, N>& lhs, Array<T, N>& rhs);
    friend bool operator<= (Array<T, N>& lhs, Array<T, N>& rhs);
    friend bool operator>= (Array<T, N>& lhs, Array<T, N>& rhs);

    /*
     * Member functions
     */
    T& at(std::size_t pos) &;
    T at(std::size_t pos) &&;

    T& front() &;
    T front() &&;

    T& back() &;
    T back() &&;

    T* begin();
    T* end();

    bool empty();

    void fill(T value);

    void swap(Array<T, N>& other);
};


// Default Constructor
template <typename T, std::size_t N>
Array<T, N>::Array()
{
    if(!N) throw "Invalid value of array length";

    std::size_t size = sizeof(T) * N;
    T* data = (T*) malloc(size);
    if(!data) throw ENOMEM;

    m_data = data;
    m_length = N;
    m_size = size;
}


// Copy Constructor
template <typename T, std::size_t N>
Array<T, N>::Array(Array<T, N>& other)
{
    if(!N) throw "Invalid value of array length";

    std::size_t size = sizeof(T) * N;
    T* data = (T*) malloc(size);
    if(!data) throw ENOMEM;

    for(int i = 0; i < N; i++){
        data[i] = other.m_data[i];
    }

    m_data = data;
    m_length = N;
    m_size = size;
}


// Destructor
template <typename T, std::size_t N>
Array<T, N>::~Array()
{
    if(m_data) free(m_data);
}


/*
 * Operator overloads
 */
template<typename T, std::size_t N>
Array<T, N>& Array<T, N>::operator= (T data[]) &
{
    int length = 0;
    for(T value: data){
        length++;
        if(length > m_length) throw "Excess elements in initialiser";
        m_data[length - 1] = value;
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
    for(int i = 0; i < N; i++){
        if(lhs.m_data[i] != rhs.m_data[i]) return true;
    }

    return false;
}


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

#endif
