#ifndef MYSTL_ARRAY_ITERATOR_CPP
#define MYSTL_ARRAY_ITERATOR_CPP

#include <cstdlib>
#include <cstring>

#include "array.hpp"

// Category: Contiguous iterator
template <typename T, std::size_t N>
class mystl::Array<T, N>::iterator
{
public:
    using value_type = T;
    using pointer = T*;
    using container = mystl::Array<value_type, N>;
    using reference = T&;
    using iterator_t = iterator;
    using iterator_t_ref = iterator&;
    using const_iterator_t = const iterator;
    using const_iterator_t_ref = const iterator&;
    // As you can see above, it quickly turns ugly, but it is better in long
    // term ig

private:
    pointer m_ptr = nullptr;

public:
    // Constructors
    iterator(){}

    iterator(pointer ptr) { m_ptr = ptr; }

    // Constructor taking array for initialisation
    iterator(const container& arr){ m_ptr = arr.data(); }

    // Copy constructor
    iterator(const_iterator_t_ref it){ m_ptr = it.ptr(); }

    iterator_t_ref operator= (const_iterator_t_ref it){ m_ptr = it.ptr(); }

    reference operator* () const & { return *m_ptr; }
    value_type operator* () const && { return *m_ptr; }

    template <typename Int>
    reference operator[] (Int n) const & { return m_ptr[n]; }
    template <typename Int>
    value_type operator[] (Int n) const && { return m_ptr[n]; }

    friend bool operator== (const_iterator_t_ref it1, const_iterator_t_ref it2)
    {
        return it1.m_ptr == it2.m_ptr;
    }
    friend bool operator!= (const_iterator_t_ref it1, const_iterator_t_ref it2)
    {
        return it1.m_ptr != it2.m_ptr;
    }

    friend bool operator< (const_iterator_t_ref it1, const_iterator_t_ref it2)
    {
        return it1.m_ptr < it2.m_ptr;
    }
    friend bool operator<= (const_iterator_t_ref it1, const_iterator_t_ref it2)
    {
        return it1.m_ptr <= it2.m_ptr;
    }

    friend bool operator> (const_iterator_t_ref it1, const_iterator_t_ref it2)
    {
        return it1.m_ptr > it2.m_ptr;
    }
    friend bool operator>= (const_iterator_t_ref it1, const_iterator_t_ref it2)
    {
        return it1.m_ptr >= it2.m_ptr;
    }


    iterator_t_ref operator++ () { m_ptr++; return *this; }
    iterator_t operator++ (int) { iterator_t tmp(*this); m_ptr++; return tmp; }

    iterator_t_ref operator-- () { m_ptr--; return *this; }
    iterator_t operator-- (int) { iterator_t tmp(*this); m_ptr--; return tmp; }

    template <typename Int>
    friend iterator_t operator+ (const_iterator_t_ref it, Int n)
    {
        return it.ptr() + n;
    }
    template <typename Int>
    friend iterator_t operator+ (Int n, const_iterator_t_ref it)
    {
        return it.ptr() + n;
    }

    friend iterator_t operator- (const_iterator_t_ref it1, const_iterator_t_ref it2)
    {
        return it1.ptr() - it2.ptr();
    }

    template <typename Int>
    friend iterator_t_ref operator+= (iterator_t_ref it, Int n)
    {
        it.m_ptr += n;
        return it;
    }

    template <typename Int>
    friend iterator_t_ref operator-= (iterator_t_ref it, Int n)
    {
        it.m_ptr -= n;
        return it;
    }

    pointer ptr() const { return m_ptr; }
};


/*
 * I checked out the preferred way of implementing const_iteratoss at
 * https://cplusplus.com/forum/beginner/259040/
 * and
 * https://quuxplusone.github.io/blog/2018/12/01/const-iterator-antipatterns/
 * but its complicated. I have not reached the level of comfortabl-ity with
 * C++ complex features and technicalities. So I will skip other iterator
 * implementations for now.
 *
 *
 * Okay I am implementing them however I can right now
 */


// Category: Contiguous iterator
template <typename T, std::size_t N>
class mystl::Array<T, N>::const_iterator
{
public:
    using value_type = const T;
    using pointer = const T*;
    using container = mystl::Array<value_type, N>;
    using reference = const T&;
    using iterator_t = const_iterator;
    using iterator_t_ref = const_iterator&;
    using const_iterator_t = const const_iterator;
    using const_iterator_t_ref = const const_iterator&;

private:
    pointer m_ptr = nullptr;

public:
    // Constructors
    const_iterator(){}

    const_iterator(pointer ptr) { m_ptr = ptr; }

    // Constructor taking array for initialisation
    const_iterator(const container& arr){ m_ptr = arr.data(); }

    // Copy constructor
    const_iterator(const_iterator_t_ref it){ m_ptr = it.ptr(); }

    iterator_t_ref operator= (const_iterator_t_ref it){ m_ptr = it.ptr(); }

    reference operator* () const & { return *m_ptr; }
    value_type operator* () const && { return *m_ptr; }

    template <typename Int>
    reference operator[] (Int n) const & { return m_ptr[n]; }
    template <typename Int>
    value_type operator[] (Int n) const && { return m_ptr[n]; }

    friend bool operator== (const_iterator_t_ref it1, const_iterator_t_ref it2)
    {
        return it1.m_ptr == it2.m_ptr;
    }
    friend bool operator!= (const_iterator_t_ref it1, const_iterator_t_ref it2)
    {
        return it1.m_ptr != it2.m_ptr;
    }

    friend bool operator< (const_iterator_t_ref it1, const_iterator_t_ref it2)
    {
        return it1.m_ptr < it2.m_ptr;
    }
    friend bool operator<= (const_iterator_t_ref it1, const_iterator_t_ref it2)
    {
        return it1.m_ptr <= it2.m_ptr;
    }

    friend bool operator> (const_iterator_t_ref it1, const_iterator_t_ref it2)
    {
        return it1.m_ptr > it2.m_ptr;
    }
    friend bool operator>= (const_iterator_t_ref it1, const_iterator_t_ref it2)
    {
        return it1.m_ptr >= it2.m_ptr;
    }


    iterator_t_ref operator++ () { m_ptr++; return *this; }
    iterator_t operator++ (int) { iterator_t tmp(*this); m_ptr++; return tmp; }

    iterator_t_ref operator-- () { m_ptr--; return *this; }
    iterator_t operator-- (int) { iterator_t tmp(*this); m_ptr--; return tmp; }

    template <typename Int>
    friend iterator_t operator+ (const_iterator_t_ref it, Int n)
    {
        return it.ptr() + n;
    }
    template <typename Int>
    friend iterator_t operator+ (Int n, const_iterator_t_ref it)
    {
        return it.ptr() + n;
    }

    friend iterator_t operator- (const_iterator_t_ref it1, const_iterator_t_ref it2)
    {
        return it2.ptr() - it1.ptr();
    }

    template <typename Int>
    friend iterator_t_ref operator+= (iterator_t_ref it, Int n)
    {
        it.m_ptr -= n;
        return it;
    }

    template <typename Int>
    friend iterator_t_ref operator-= (iterator_t_ref it, Int n)
    {
        it.m_ptr += n;
        return it;
    }

    pointer ptr() const { return m_ptr; }
};


// Category: Contiguous iterator
template <typename T, std::size_t N>
class mystl::Array<T, N>::reverse_iterator
{
public:
    using value_type = T;
    using pointer = T*;
    using container = mystl::Array<value_type, N>;
    using reference = T&;
    using iterator_t = reverse_iterator;
    using iterator_t_ref = reverse_iterator&;
    using const_iterator_t = const reverse_iterator;
    using const_iterator_t_ref = const reverse_iterator&;

private:
    pointer m_ptr = nullptr;

public:
    // Constructor
    reverse_iterator(){}

    reverse_iterator(pointer ptr) { m_ptr = ptr; }

    // Constructor taking array for initialisation
    reverse_iterator(const container& arr){ m_ptr = arr.data() + N - 1; }

    // Copy constructor
    reverse_iterator(const_iterator_t_ref it){ m_ptr = it.ptr(); }

    iterator_t_ref operator= (const_iterator_t_ref it){ m_ptr = it.ptr(); }

    reference operator* () const & { return *m_ptr; }
    value_type operator* () const && { return *m_ptr; }

    template <typename Int>
    reference operator[] (Int n) const & { return m_ptr[n]; }
    template <typename Int>
    value_type operator[] (Int n) const && { return m_ptr[n]; }

    friend bool operator== (const_iterator_t_ref it1, const_iterator_t_ref it2)
    {
        return it1.m_ptr == it2.m_ptr;
    }
    friend bool operator!= (const_iterator_t_ref it1, const_iterator_t_ref it2)
    {
        return it1.m_ptr != it2.m_ptr;
    }

    friend bool operator< (const_iterator_t_ref it1, const_iterator_t_ref it2)
    {
        return it1.m_ptr > it2.m_ptr;
    }
    friend bool operator<= (const_iterator_t_ref it1, const_iterator_t_ref it2)
    {
        return it1.m_ptr >= it2.m_ptr;
    }

    friend bool operator> (const_iterator_t_ref it1, const_iterator_t_ref it2)
    {
        return it1.m_ptr < it2.m_ptr;
    }
    friend bool operator>= (const_iterator_t_ref it1, const_iterator_t_ref it2)
    {
        return it1.m_ptr <= it2.m_ptr;
    }


    iterator_t_ref operator++ () { m_ptr++; return *this; }
    iterator_t operator++ (int) { iterator_t tmp(*this); m_ptr--; return tmp; }

    iterator_t_ref operator-- () { m_ptr--; return *this; }
    iterator_t operator-- (int) { iterator_t tmp(*this); m_ptr++; return tmp; }

    template <typename Int>
    friend iterator_t operator+ (const_iterator_t_ref it, Int n)
    {
        return it.ptr() - n;
    }
    template <typename Int>
    friend iterator_t operator+ (Int n, const_iterator_t_ref it)
    {
        return it.ptr() - n;
    }

    friend iterator_t operator- (const_iterator_t_ref it1, const_iterator_t_ref it2)
    {
        return it1.ptr() - it2.ptr();
    }

    template <typename Int>
    friend iterator_t_ref operator+= (iterator_t_ref it, Int n)
    {
        it.m_ptr += n;
        return it;
    }

    template <typename Int>
    friend iterator_t_ref operator-= (iterator_t_ref it, Int n)
    {
        it.m_ptr -= n;
        return it;
    }

    pointer ptr() const { return m_ptr; }
};


// Category: Contiguous iterator
template <typename T, std::size_t N>
class mystl::Array<T, N>::const_reverse_iterator
{
public:
    using value_type = const T;
    using pointer = const T*;
    using container = mystl::Array<value_type, N>;
    using reference = const T&;
    using iterator_t = reverse_iterator;
    using iterator_t_ref = reverse_iterator&;
    using const_iterator_t = const reverse_iterator;
    using const_iterator_t_ref = const reverse_iterator&;

private:
    pointer m_ptr = nullptr;

public:
    // Constructor
    const_reverse_iterator(){}

    const_reverse_iterator(pointer ptr) { m_ptr = ptr; }

    // Constructor taking array for initialisation
    const_reverse_iterator(const container& arr){ m_ptr = arr.data() + N - 1; }

    // Copy constructor
    const_reverse_iterator(const_iterator_t_ref it){ m_ptr = it.ptr(); }

    iterator_t_ref operator= (const_iterator_t_ref it){ m_ptr = it.ptr(); }

    reference operator* () const & { return *m_ptr; }
    value_type operator* () const && { return *m_ptr; }

    template <typename Int>
    reference operator[] (Int n) const & { return m_ptr[n]; }
    template <typename Int>
    value_type operator[] (Int n) const && { return m_ptr[n]; }

    friend bool operator== (const_iterator_t_ref it1, const_iterator_t_ref it2)
    {
        return it1.m_ptr == it2.m_ptr;
    }
    friend bool operator!= (const_iterator_t_ref it1, const_iterator_t_ref it2)
    {
        return it1.m_ptr != it2.m_ptr;
    }

    friend bool operator< (const_iterator_t_ref it1, const_iterator_t_ref it2)
    {
        return it1.m_ptr > it2.m_ptr;
    }
    friend bool operator<= (const_iterator_t_ref it1, const_iterator_t_ref it2)
    {
        return it1.m_ptr >= it2.m_ptr;
    }

    friend bool operator> (const_iterator_t_ref it1, const_iterator_t_ref it2)
    {
        return it1.m_ptr < it2.m_ptr;
    }
    friend bool operator>= (const_iterator_t_ref it1, const_iterator_t_ref it2)
    {
        return it1.m_ptr <= it2.m_ptr;
    }


    iterator_t_ref operator++ () { m_ptr++; return *this; }
    iterator_t operator++ (int) { iterator_t tmp(*this); m_ptr--; return tmp; }

    iterator_t_ref operator-- () { m_ptr--; return *this; }
    iterator_t operator-- (int) { iterator_t tmp(*this); m_ptr++; return tmp; }

    template <typename Int>
    friend iterator_t operator+ (const_iterator_t_ref it, Int n)
    {
        return it.ptr() - n;
    }
    template <typename Int>
    friend iterator_t operator+ (Int n, const_iterator_t_ref it)
    {
        return it.ptr() - n;
    }

    friend iterator_t operator- (const_iterator_t_ref it1, const_iterator_t_ref it2)
    {
        return it1.ptr() - it2.ptr();
    }

    template <typename Int>
    friend iterator_t_ref operator+= (iterator_t_ref it, Int n)
    {
        it.m_ptr += n;
        return it;
    }

    template <typename Int>
    friend iterator_t_ref operator-= (iterator_t_ref it, Int n)
    {
        it.m_ptr -= n;
        return it;
    }

    pointer ptr() const { return m_ptr; }
};

#endif
