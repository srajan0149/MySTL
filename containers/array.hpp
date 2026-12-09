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

        // Constructor using initializer_list
        Array(std::initializer_list<T> data);

        // Copy Constructor
        Array(Array<T, N>& other);

        // Destructor
        ~Array();

        class iterator;

        /*
         * Costexpr Getters
         */
        std::size_t capacity() const { return m_length ; }
        T* data() const { return m_data; }
        std::size_t length() const { return m_length; }
        std::size_t size() const { return m_size; }

        /*
         * Operator overloads
         */
        Array<T, N>& operator= (std::initializer_list<T>) &;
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

// Constructor using initializer_list
template <typename T, std::size_t N>
Array<T, N>::Array(std::initializer_list<T> ilist)
{
    if(!N) return;

    std::size_t size = sizeof(T) * N;
    T* data = (T*) malloc(size);
    if(!data) throw ENOMEM;

    int i = 0;
    for(
        typename std::initializer_list<T>::iterator it = ilist.begin();
        it != ilist.end() && i < N;
        it++, i++
    ){
        data[i] = *it;
    }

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

// Category: Contiguous iterator
template <typename T, std::size_t N>
class Array<T, N>::iterator
{
private:
    T* m_ptr = NULL;

public:
    // Constructors
    iterator(){}

    // Constructor taking array data pointer for initialisation
    // Why do I have this constructor??
    iterator(T* ptr) { m_ptr = ptr; }

    // Constructor taking array for initialisation
    iterator(const Array<T, N>& arr){ m_ptr = arr.data(); }

    // Copy constructor
    iterator(const Array<T, N>::iterator& it){ m_ptr = it.ptr(); }

    iterator& operator= (const iterator& it){ m_ptr = it.ptr(); }

    T& operator* () const & { return *m_ptr; }
    T operator* () const && { return *m_ptr; }

    template <typename Int>
    T& operator[] (Int n) const & { return m_ptr[n]; }
    template <typename Int>
    T operator[] (Int n) const && { return m_ptr[n]; }

    friend bool operator== (const iterator& it1, const iterator& it2)
    {
        return it1.m_ptr == it2.m_ptr;
    }
    friend bool operator!= (const iterator& it1, const iterator& it2)
    {
        return it1.m_ptr != it2.m_ptr;
    }

    friend bool operator< (const iterator& it1, const iterator& it2)
    {
        return it1.m_ptr < it2.m_ptr;
    }
    friend bool operator<= (const iterator& it1, const iterator& it2)
    {
        return it1.m_ptr <= it2.m_ptr;
    }

    friend bool operator> (const iterator& it1, const iterator& it2)
    {
        return it1.m_ptr > it2.m_ptr;
    }
    friend bool operator>= (const iterator& it1, const iterator& it2)
    {
        return it1.m_ptr >= it2.m_ptr;
    }


    iterator& operator++ () { m_ptr++; return *this; }
    iterator operator++ (int) { iterator tmp(*this); m_ptr++; return tmp; }

    iterator& operator-- () { m_ptr--; return *this; }
    iterator operator-- (int) { iterator tmp(*this); m_ptr--; return tmp; }

    template <typename Int>
    friend iterator operator+ (const iterator& it, Int n)
    {
        return it.ptr() + n;
    }
    template <typename Int>
    friend iterator operator+ (Int n, const iterator& it)
    {
        return it.ptr() + n;
    }

    friend iterator operator- (const iterator& it1, const iterator& it2)
    {
        return it1.ptr() - it2.ptr();
    }

    template <typename Int>
    friend iterator& operator+= (iterator& it, Int n)
    {
        it.m_ptr += n;
        return it;
    }

    template <typename Int>
    friend iterator& operator-= (iterator& it, Int n)
    {
        it.m_ptr -= n;
        return it;
    }

    T* ptr() const { return m_ptr; }
};


/*
 * I checked out the preferred way of implementing const_iteratoss at
 * https://cplusplus.com/forum/beginner/259040/
 * and
 * https://quuxplusone.github.io/blog/2018/12/01/const-iterator-antipatterns/
 * but its complicated. I have not reached the level of comfortabl-ity with
 * C++ complex features and technicalities. So I will skip other iterator
 * implementations for now.
 */
