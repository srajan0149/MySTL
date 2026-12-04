#ifndef MYSTL_ARRAY_H
#define MYSTL_ARRAY_H

#include <cstdlib>
#include <cerrno>
#include <stdexcept>

#include "../algorithms/algorithms.hpp"

using namespace mystl;


namespace mystl
{
    template <typename T, std::size_t N>
    class Array
    {
    private:
        // In array, capacity and length are same
        // std::size_t m_capacity;
        std::size_t m_length = 0;
        std::size_t m_size = 0;           // size of object data (capacity) in bytes

        T* m_data = NULL;

    public:
        // Default Constructor
        Array();

        // Copy Constructor
        Array(Array<T, N>& other);

        // Destructor
        ~Array();

        class iterator;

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

        // Non-member functions for operator overload
        template <typename _T, std::size_t _N>
        friend bool operator== (Array<_T, _N>& lhs, Array<_T, _N>& rhs);

        template <typename _T, std::size_t _N>
        friend bool operator!= (Array<_T, _N>& lhs, Array<_T, _N>& rhs);

        template <typename _T, std::size_t _N>
        friend bool operator< (Array<_T, _N>& lhs, Array<_T, _N>& rhs);

        template <typename _T, std::size_t _N>
        friend bool operator<= (Array<_T, _N>& lhs, Array<_T, _N>& rhs);

        template <typename _T, std::size_t _N>
        friend bool operator>= (Array<_T, _N>& lhs, Array<_T, _N>& rhs);


        /*
         * Member functions
         */
        T& at(std::size_t pos) &;
        T at(std::size_t pos) &&;

        T& front() &;
        T front() &&;

        T& back() &;
        T back() &&;

        Array<T,N>::iterator begin();
        Array<T,N>::iterator end();

        bool empty();

        void fill(const T& value);

        void swap(Array<T, N>& other);

    };
}



// Default Constructor
template <typename T, std::size_t N>
Array<T, N>::Array()
{
    if(!N) return;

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
    if(!N) return;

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

#endif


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


template <typename T, std::size_t N>
class Array<T, N>::iterator
{
private:
    T* ptr;

public:
    iterator() { ptr = 0; }
    iterator(const iterator& it) { ptr = it.ptr; }
    iterator(Array<T, N>& arr) { ptr = arr.m_data; }

    T& operator* () & { return *ptr; }
    T operator* () && { return *ptr; }

    iterator& operator++ ()
    {
        ptr++;
        return *this;
    }
    iterator operator++ (int)
    {
        iterator it(*this);
        ptr++;
        return it;
    }

    iterator& operator-- () { ptr--; return *this; }
    iterator operator-- (int)
    {
        iterator it(*this);
        ptr--;
        return it;
    }

    friend bool operator== (const iterator& lhs, const iterator& rhs)
    {
        return lhs.ptr == rhs.ptr;
    }

    friend bool operator!= (const iterator& lhs, const iterator& rhs)
    {
        return !operator== (lhs, rhs);
    }

    template <typename Int>
    friend iterator operator+ (const iterator& _it, Int n)
    {
        iterator it(_it);
        it.ptr += n;
        return it;
    }

    template <typename Int>
    friend iterator operator- (const iterator& _it, Int n)
    {
        iterator it(_it);
        it.ptr -= n;
        return it;
    }
};
