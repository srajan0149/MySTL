#ifndef MYSTL_ARRAY_ITERATOR_CPP
#define MYSTL_ARRAY_ITERATOR_CPP

#include <cstdlib>
#include <cstring>

#include "array.hpp"

using namespace mystl;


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


#endif
