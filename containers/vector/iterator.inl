#ifndef MYSTL_VECTOR_ITERATOR_INL
#define MYSTL_VECTOR_ITERATOR_INL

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
        m_ptr--;
        return *this;
    }

    iterator_t operator-- (int)
    {
        iterator_t tmp(this->m_ptr);
        m_ptr--;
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

    friend size_t operator-
    (const_iterator_t_ref it1, const_iterator_t_ref it2)
    {
        return it1.m_ptr - it2.m_ptr;
    }

    pointer ptr() { return m_ptr; }
    const_pointer ptr() const { return m_ptr; }
};


template <typename T>
class mystl::Vector<T>::const_iterator
{
public:
    using container = mystl::Vector<T>;
    using iterator_t = const_iterator;
    using iterator_t_ref = const_iterator&;
    using const_iterator_t = const const_iterator;
    using const_iterator_t_ref = const const_iterator&;

    using reference = const_reference;

private:
    const_pointer m_ptr = nullptr;

public:
    const_iterator(){}
    const_iterator(pointer ptr): m_ptr{ptr} {}
    const_iterator(const container& v): m_ptr{v.data()} {}
    const_iterator(const_iterator_t_ref it): m_ptr{it.ptr()} {}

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
        m_ptr--;
        return *this;
    }

    iterator_t operator-- (int)
    {
        iterator_t tmp(this->m_ptr);
        m_ptr--;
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

    friend size_t operator-
    (const_iterator_t_ref it1, const_iterator_t_ref it2)
    {
        return it1.m_ptr - it2.m_ptr;
    }

    const_pointer ptr() { return m_ptr; }
    const_pointer ptr() const { return m_ptr; }
};



// Category: Contiguous iterator
template <typename T>
class mystl::Vector<T>::reverse_iterator
{
public:
    using container = mystl::Vector<T>;
    using iterator_t = reverse_iterator;
    using iterator_t_ref = reverse_iterator&;
    using const_iterator_t = const reverse_iterator;
    using const_iterator_t_ref = const reverse_iterator&;

private:
    pointer m_ptr = nullptr;

public:
    reverse_iterator(){}
    reverse_iterator(pointer ptr): m_ptr{ptr} {}
    reverse_iterator(const container& v): m_ptr{v.data()} {}
    reverse_iterator(const_iterator_t_ref it): m_ptr{it.ptr()} {}

    iterator_t_ref operator= (const_iterator_t_ref it) { m_ptr = it.ptr(); }

    reference operator* () { return *m_ptr; }
    const_reference operator* () const { return *m_ptr; }

    template <typename Int>
    reference operator[] (Int n) { return m_ptr[-n]; }
    template <typename Int>
    const_reference operator[] (Int n) const { return m_ptr[-n]; }

    friend bool operator== (const_iterator_t_ref it1, const_iterator_t_ref it2)
    { return it1.m_ptr == it2.m_ptr; }

    friend bool operator!= (const_iterator_t_ref it1, const_iterator_t_ref it2)
    { return it1.m_ptr != it2.m_ptr; }

    friend bool operator< (const_iterator_t_ref it1, const_iterator_t_ref it2)
    { return it1.m_ptr > it2.m_ptr; }

    friend bool operator<= (const_iterator_t_ref it1, const_iterator_t_ref it2)
    { return it1.m_ptr >= it2.m_ptr; }

    friend bool operator> (const_iterator_t_ref it1, const_iterator_t_ref it2)
    { return it1.m_ptr < it2.m_ptr; }

    friend bool operator>= (const_iterator_t_ref it1, const_iterator_t_ref it2)
    { return it1.m_ptr <= it2.m_ptr; }

    iterator_t_ref operator++ ()
    {
        m_ptr--;
        return *this;
    }

    iterator_t operator++ (int)
    {
        iterator_t tmp(this->m_ptr);
        m_ptr--;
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
        return it.m_ptr - n;
    }

    template <typename Int>
    friend iterator_t operator+ (Int n, const_iterator_t_ref it)
    {
        return it.m_ptr - n;
    }

    template <typename Int>
    friend iterator_t operator- (const_iterator_t_ref it, Int n)
    {
        return it.m_ptr + n;
    }

    friend size_t operator-
    (const_iterator_t_ref it1, const_iterator_t_ref it2)
    {
        return it2.m_ptr - it1.m_ptr;
    }

    pointer ptr() { return m_ptr; }
    const_pointer ptr() const { return m_ptr; }
};


template <typename T>
class mystl::Vector<T>::const_reverse_iterator
{
public:
    using container = mystl::Vector<T>;
    using iterator_t = const_reverse_iterator;
    using iterator_t_ref = const_reverse_iterator&;
    using const_iterator_t = const const_reverse_iterator;
    using const_iterator_t_ref = const const_reverse_iterator&;

    using reference = const_reference;

private:
    const_pointer m_ptr = nullptr;

public:
    const_reverse_iterator(){}
    const_reverse_iterator(pointer ptr): m_ptr{ptr} {}
    const_reverse_iterator(const container& v): m_ptr{v.data()} {}
    const_reverse_iterator(const_iterator_t_ref it): m_ptr{it.ptr()} {}

    iterator_t_ref operator= (const_iterator_t_ref it) { m_ptr = it.ptr(); }

    reference operator* () { return *m_ptr; }
    const_reference operator* () const { return *m_ptr; }

    template <typename Int>
    reference operator[] (Int n) { return m_ptr[-n]; }
    template <typename Int>
    const_reference operator[] (Int n) const { return m_ptr[-n]; }

    friend bool operator== (const_iterator_t_ref it1, const_iterator_t_ref it2)
    { return it1.m_ptr == it2.m_ptr; }

    friend bool operator!= (const_iterator_t_ref it1, const_iterator_t_ref it2)
    { return it1.m_ptr != it2.m_ptr; }

    friend bool operator< (const_iterator_t_ref it1, const_iterator_t_ref it2)
    { return it1.m_ptr > it2.m_ptr; }

    friend bool operator<= (const_iterator_t_ref it1, const_iterator_t_ref it2)
    { return it1.m_ptr >= it2.m_ptr; }

    friend bool operator> (const_iterator_t_ref it1, const_iterator_t_ref it2)
    { return it1.m_ptr < it2.m_ptr; }

    friend bool operator>= (const_iterator_t_ref it1, const_iterator_t_ref it2)
    { return it1.m_ptr <= it2.m_ptr; }

    iterator_t_ref operator++ ()
    {
        m_ptr--;
        return *this;
    }

    iterator_t operator++ (int)
    {
        iterator_t tmp(this->m_ptr);
        m_ptr--;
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
        return it.m_ptr - n;
    }

    template <typename Int>
    friend iterator_t operator+ (Int n, const_iterator_t_ref it)
    {
        return it.m_ptr - n;
    }

    template <typename Int>
    friend iterator_t operator- (const_iterator_t_ref it, Int n)
    {
        return it.m_ptr + n;
    }

    friend size_t operator-
    (const_iterator_t_ref it1, const_iterator_t_ref it2)
    {
        return it2.m_ptr - it1.m_ptr;
    }

    const_pointer ptr() { return m_ptr; }
    const_pointer ptr() const { return m_ptr; }
};



#endif
