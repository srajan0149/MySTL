#ifndef MYSTL_VECTOR_ITERATOR_CPP
#define MYSTL_VECTOR_ITERATOR_CPP

#include <cstdlib>
#include <cstring>

#include "vector.hpp"


// Category: Contiguous iterator
template <typename T>
class mystl::Vector<T>::iterator
{
public:
    using container = mystl::Vector<T>;
    using iterator_t = iterator;
    using iterator_t_ref = iterator&;
    using const_iterator_t = const iterator;
    using const_iterator_t_ref = const iterator&;

private:
    pointer m_ptr = nullptr;

public:
    iterator(){}
    iterator(pointer ptr): m_ptr{ptr} {}
    iterator(const container& v): m_ptr{v.data()} {}
    iterator(const_iterator_t_ref it): m_ptr{it.ptr()} {}

    iterator_t_ref operator= (const_iterator_t_ref it) { m_ptr = it.ptr(); }

    reference operator* () { return *m_ptr; }
    const_reference operator* () const { return *m_ptr; }

    template <typename Int>
    reference operator[] (Int n) { return m_ptr[n]; }
    template <typename Int>
    const_reference operator[] (Int n) const { return m_ptr[n]; }

    friend bool operator== (const_iterator_t_ref it1, const_iterator_t_ref it2)
    { return it1.m_ptr == it2.m_ptr; }

    friend bool operator!= (const_iterator_t_ref it1, const_iterator_t_ref it2)
    { return it1.m_ptr != it2.m_ptr; }

    friend bool operator< (const_iterator_t_ref it1, const_iterator_t_ref it2)
    { return it1.m_ptr < it2.m_ptr; }

    friend bool operator<= (const_iterator_t_ref it1, const_iterator_t_ref it2)
    { return it1.m_ptr <= it2.m_ptr; }

    friend bool operator> (const_iterator_t_ref it1, const_iterator_t_ref it2)
    { return it1.m_ptr > it2.m_ptr; }

    friend bool operator>= (const_iterator_t_ref it1, const_iterator_t_ref it2)
    { return it1.m_ptr >= it2.m_ptr; }

    iterator_t_ref operator++ ()
    {
        m_ptr++;
        return *this;
    }

    iterator_t operator++ (int)
    {
        iterator_t tmp(this->m_ptr);
        m_ptr++;
        return tmp;
    }

    iterator_t_ref operator-- ()
    {
        m_ptr++;
        return *this;
    }

    iterator_t operator-- (int)
    {
        iterator_t tmp(this->m_ptr);
        m_ptr++;
        return tmp;
    }

    template <typename Int>
    friend iterator_t operator+ (const_iterator_t_ref it, Int n)
    {
        return it.m_ptr + n;
    }

    template <typename Int>
    friend iterator_t operator+ (Int n, const_iterator_t_ref it)
    {
        return it.m_ptr + n;
    }

    template <typename Int>
    friend iterator_t operator- (const_iterator_t_ref it, Int n)
    {
        return it.m_ptr - n;
    }

    friend iterator_t operator-
    (const_iterator_t_ref it1, const_iterator_t_ref it2)
    {
        return it1.m_ptr - it2.m_ptr;
    }

    pointer ptr() { return m_ptr; }
    const_pointer ptr() const { return m_ptr; }
};

#endif
