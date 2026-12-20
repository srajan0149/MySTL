#ifndef MYSTL_VECTOR_HPP
#define MYSTL_VECTOR_HPP

#include <initializer_list>

using std::size_t;
using std::initializer_list;

namespace mystl
{
    inline size_t smallestGreater2Power(size_t x) {
      x |= x >> 1;
      x |= x >> 2;
      x |= x >> 4;
      x |= x >> 8;
      x |= x >> 16;
      x |= x >> 32;
      return x;
    }

    template <typename T>
    class Vector
    {
    public:
        using value_type = T;
        using reference = T&;
        using const_reference = const T&;
        using pointer = T*;
        using const_pointer = const T*;

        class iterator;
        class const_iterator;
        class reverse_iterator;
        class const_reverse_iterator;

    private:
// finally found someone who agrees with me
// https://www.learncpp.com/cpp-tutorial/introduction-to-containers-and-arrays/#:~:text=We%E2%80%99ll%20prefer%20the%20term%20%E2%80%9Clength%E2%80%9D%20when%20referring%20to%20the%20number%20of%20elements%20in%20a%20container%2C%20and%20use%20the%20term%20%E2%80%9Csize%E2%80%9D%20to%20refer%20to%20amount%20of%20storage%20required%20by%20an%20object.
        size_t m_length = 0;
        size_t m_capacity = 0;
        pointer m_data = nullptr;

    public:
        // Constructors
        Vector();
        Vector(size_t length);
        Vector(size_t length, const value_type& value);
        template <typename Iterator>
        Vector(Iterator first, Iterator last);
        Vector(const Vector& v);
        Vector(Vector&& v);
        Vector(initializer_list<value_type> ilist);

        // Destructor
        ~Vector();

        // Copy assignment Operator
        Vector& operator= (const Vector& v);
        Vector& operator= (Vector&& v);
        Vector& operator= (initializer_list<value_type> ilist);

        // Iterators
        iterator begin();
        const_iterator begin() const;
        iterator end();
        const_iterator end() const;
        reverse_iterator rbegin();
        const_reverse_iterator rbegin() const;
        reverse_iterator rend();
        const_reverse_iterator rend() const;
        const_iterator cbegin() const;
        const_iterator cend() const;
        const_reverse_iterator crbegin() const;
        const_reverse_iterator crend() const;

        // Capacity
        size_t length();
        void resize(size_t length);
        void resize(size_t length, const value_type& value);
        size_t capacity();
        bool empty();
        void reserve(size_t capacity);
        void shrink_to_fit();

        // Element access
        reference operator[] (size_t index);
        const_reference operator[] (size_t index) const;
        reference at(size_t index);
        const_reference at(size_t index) const;
        reference front();
        const_reference front() const;
        reference back();
        const_reference back() const;
        pointer data();
        const_pointer data() const;

        // Modifiers
        template <typename Iterator>
        void assign(Iterator first, Iterator last);
        void assign(size_t length, const_reference value);
        void assign(initializer_list<value_type> ilist);
        void push_back(const_reference value);
        void push_back(value_type&& value);
        void pop_back();
        iterator insert(iterator position, const_reference value);
        iterator insert(iterator position, value_type&& value);
        iterator insert(
            iterator position, size_t length, const_reference value
        );
        template <typename Iterator>
        iterator insert(iterator position, Iterator first, Iterator last);
        iterator erase(iterator position);
        iterator erase(iterator first, iterator last);
        void swap(Vector& other);
        void clear() noexcept;
        template <typename...Args>
        iterator emplace(iterator position, Args&&... args);
        template <typename...Args>
        void emplace_back(Args&&... args);

        // Non-member function overloads
        friend bool operator==(const Vector& lhs, const Vector& rhs);
        friend bool operator!=(const Vector& lhs, const Vector& rhs);
        friend bool operator< (const Vector& lhs, const Vector& rhs);
        friend bool operator<=(const Vector& lhs, const Vector& rhs);
        friend bool operator> (const Vector& lhs, const Vector& rhs);
        friend bool operator>=(const Vector& lhs, const Vector& rhs);
        friend void swap(Vector& v1, Vector& v2);
    };
}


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





#include <initializer_list>
#include <stdexcept>
#include <utility>

#include "../../algorithms/algorithms.hpp"

using std::size_t;
using std::initializer_list;
using std::move;

using namespace mystl;

/*
 * Constructors
 */
template <typename T>
Vector<T>::Vector(){};


template <typename T>
Vector<T>::Vector(size_t length)
{
    m_capacity = smallestGreater2Power(length);
    m_data = new value_type[m_capacity];
}


template <typename T>
Vector<T>::Vector(size_t length, const value_type& value)
{
    m_capacity = smallestGreater2Power(length);
    m_data = new value_type[m_capacity];
    m_length = length;
    for(size_t i = 0; i < m_length; i++) m_data[i] = value;
}


template <typename T>
template <typename Iterator>
Vector<T>::Vector(Iterator first, Iterator last)
{
    // Initialise m_data now or later in emplace_back??
    m_data = new value_type[0];
    Iterator it = first;
    while(it != last) emplace_back(*it++);
}


template <typename T>
Vector<T>::Vector(const Vector& v)
{
    m_capacity = v.capacity();
    m_length = v.length();
    m_data = new value_type[m_capacity];
    for(size_t i = 0; i < m_length; i++) m_data[i] = v[i];
}


template <typename T>
Vector<T>::Vector(Vector&& v)
{
    m_capacity = v.capacity();
    m_length = v.length();
    m_data = v.data();
    v.m_data = nullptr;
}


template <typename T>
Vector<T>::Vector(initializer_list<value_type> ilist)
{
    m_data = new value_type[ilist.size()];
    // I could use auto, but I dont want to
    typename initializer_list<value_type>::iterator it = ilist.begin();
    typename initializer_list<value_type>::iterator end = ilist.end();
    size_t index = 0;
    while(it != end) m_data[index++] = *it++;
    m_capacity = index;
    m_length = index;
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
    m_capacity = v.capacity();
    m_length = v.length();
    m_data = new value_type[m_capacity];
    for(size_t i = 0; i < m_length; i++) m_data[i] = v[i];
    return *this;
}


template <typename T>
Vector<T>& Vector<T>::operator= (Vector&& v)
{
    delete[] m_data;
    m_data = v.data();
    m_capacity = v.capacity();
    m_length = v.length();
    v.m_data = nullptr;
    return *this;
}


template <typename T>
Vector<T>& Vector<T>::operator= (initializer_list<value_type> ilist)
{
    delete[] m_data;
    m_capacity = smallestGreater2Power(ilist.size());
    m_data = new value_type[m_capacity];
    typename initializer_list<value_type>::iterator it = ilist.begin();
    typename initializer_list<value_type>::iterator end = ilist.end();
    size_t index = 0;
    while(it != end){
        m_data[index++] = *it;
    }
    m_length = index;
    return *this;
}


/*
 * Iterators
 */
template <typename T>
auto Vector<T>::begin() -> iterator
{
    // If I were to use
    // return iterator(*this) + 0;
    // what would I use where the data is not contiguous??
    // Thats why I should use the iterator from pointer directly
    return m_data;
}


template <typename T>
auto Vector<T>::begin() const -> const_iterator
{
    return m_data;
}


template <typename T>
auto Vector<T>::end() -> iterator
{
    return m_data + length();
}


template <typename T>
auto Vector<T>::end() const -> const_iterator
{
    return m_data + length();
}


template <typename T>
auto Vector<T>::rbegin() -> reverse_iterator
{
    return m_data + length() - 1;
}


template <typename T>
auto Vector<T>::rbegin() const -> const_reverse_iterator
{
    return m_data + length() - 1;
}


template <typename T>
auto Vector<T>::rend() -> reverse_iterator
{
    return m_data - 1;
}


template <typename T>
auto Vector<T>::rend() const -> const_reverse_iterator
{
    return m_data - 1;
}


template <typename T>
auto Vector<T>::cbegin() const -> const_iterator
{
    return m_data;
}


template <typename T>
auto Vector<T>::cend() const -> const_iterator
{
    return m_data + length();
}


template <typename T>
auto Vector<T>::crbegin() const -> const_reverse_iterator
{
    return m_data + length() - 1;
}


template <typename T>
auto Vector<T>::crend() const -> const_reverse_iterator
{
    return m_data - 1;
}


/*
 * Capacity
 */
template <typename T>
size_t Vector<T>::length() { return m_length; }


template <typename T>
void Vector<T>::resize(size_t length)
{
    if(length <= m_length)
        for(size_t i = length; i < m_length; i++) m_data[i].~value_type();
    else if(length > m_capacity){
        m_capacity = smallestGreater2Power(length);
        pointer data = new value_type[m_capacity];
        for(size_t i = 0; i < m_length; i++) data[i] = move(m_data[i]);
        delete[] m_data;
        m_data = data;
    }
    m_length = length;
}


template <typename T>
void Vector<T>::resize(size_t length, const_reference value)
{
    if(length <= m_length)
        for(size_t i = length; i < m_length; i++) m_data[i].~value_type();
    else if(length > m_capacity){
        m_capacity = smallestGreater2Power(length);
        pointer data = new value_type[m_capacity];
        size_t i;
        for(i = 0; i < m_length; i++) data[i] = move(m_data[i]);
        for(; i < length; i++) data[i] = value;
        delete[] m_data;
        m_data = data;
    }
    m_length = length;
}


template <typename T>
size_t Vector<T>::capacity() { return m_capacity; }


template <typename T>
bool Vector<T>::empty() { return !m_length; }


template <typename T>
void Vector<T>::reserve(size_t capacity)
{
    if(capacity <= m_capacity) return;
    pointer data = new value_type[capacity];
    for(size_t i = 0; i < m_length; i++) data[i] = move(m_data[i]);
    delete[] m_data;
    m_data = data;
    m_capacity = capacity;
}


// This does not using smallestGreater2Power
template <typename T>
void Vector<T>::shrink_to_fit()
{
    if(m_length == m_capacity) return;
    pointer data = new value_type[m_length];
    for(size_t i = 0; i < m_length; i++) data[i] = move(m_data[i]);
    delete[] m_data;
    m_data = data;
    m_capacity = m_length;
}


/*
 * Element access
 */
template <typename T>
auto Vector<T>::operator[] (size_t index) -> reference
{
    return m_data[index];
}


template <typename T>
auto Vector<T>::operator[] (size_t index) const -> const_reference
{
    return m_data[index];
}


template <typename T>
auto Vector<T>::at(size_t index) -> reference
{
    if(index >= m_length) throw std::out_of_range("Can not access element out of range");
    return m_data[index];
}


template <typename T>
auto Vector<T>::at(size_t index) const -> const_reference
{
    if(index >= m_length)
        throw std::out_of_range("Can not access element out of range");
    return m_data[index];
}


template <typename T>
auto Vector<T>::front() -> reference { return *m_data; }


template <typename T>
auto Vector<T>::front() const -> const_reference { return *m_data; }


template <typename T>
auto Vector<T>::back() -> reference
{
    return m_data + m_length - 1;
}


template <typename T>
auto Vector<T>::back() const -> const_reference
{
    return m_data + m_length - 1;
}


template <typename T>
auto Vector<T>::data() -> pointer { return m_data; }


template <typename T>
auto Vector<T>::data() const -> const_pointer { return m_data; }


/*
 * Modifiers
 */
template <typename T>
template <typename Iterator>
void Vector<T>::assign(Iterator first, Iterator last)
{
    size_t i = 0;
    Iterator it = first;
    for(; i < m_capacity && it != last; i++, it++) m_data[i] = *it;
    while(it++ != last) push_back(*it);
}


template <typename T>
void Vector<T>::assign(size_t length, const_reference value)
{
    if(length <= m_capacity){
        size_t i;
        for(i = 0; i < length; i++) m_data[i] = value;
        for(; i < m_length; i++) m_data[i].~value_type();
    }else{
        m_capacity = smallestGreater2Power(length);
        delete[] m_data;
        m_data = new value_type[m_capacity];
        for(size_t i = 0; i < length; i++) m_data[i] = value;
    }
    m_length = length;
}


template <typename T>
void Vector<T>::assign(initializer_list<value_type> ilist)
{
    typename initializer_list<value_type>::iterator it = ilist.begin();
    typename initializer_list<value_type>::iterator end = ilist.end();
    size_t i = 0;
    if(ilist.size() <= m_capacity){
        while(it != end) m_data[i++] = *it++;
    }else{
        m_capacity = smallestGreater2Power(ilist.size());
        delete[] m_data;
        m_data = new value_type[m_capacity];
        while(it != end) m_data[i++] = *it++;
    }
    m_length = i;
}


template <typename T>
void Vector<T>::push_back(const_reference value){
    if(m_length == m_capacity){
        m_capacity = smallestGreater2Power(m_capacity + 1);
        pointer data = new value_type[m_capacity];
        size_t i;
        for(i = 0; i < m_length; i++) data[i] = move(m_data[i]);
        delete[] m_data;
        data[i] = value;
        m_data = data;
    }else{
        m_data[m_length] = value;
    }
    m_length++;
}


template <typename T>
void Vector<T>::push_back(value_type&& value){
    if(m_length == m_capacity){
        m_capacity = smallestGreater2Power(m_capacity + 1);
        pointer data = new value_type[m_capacity];
        size_t i;
        for(i = 0; i < m_length; i++) data[i] = move(m_data[i]);
        delete[] m_data;
        data[i] = move(value);
        m_data = data;
    }else{
        m_data[m_length] = move(value);
    }
    m_length++;
}


template <typename T>
void Vector<T>::pop_back(){
    if(m_length) m_data[--m_length].~value_type();
}


template <typename T>
auto Vector<T>::insert(iterator position, const_reference value)
-> iterator
{
    value_type temp = value;
    size_t index = position - begin();
    for(size_t i = index; i < m_length; i++) swap(temp, m_data[i]);
    push_back(temp);
    return begin() + index;
}


template <typename T>
auto Vector<T>::insert(iterator position, value_type&& value)
-> iterator
{
    value_type temp = move(value);
    size_t index = position - begin();
    for(size_t i = index; i < m_length; i++) swap(temp, m_data[i]);
    push_back(temp);
    return begin() + index;
}


template <typename T>
auto Vector<T>::insert(
    iterator position, size_t length, const_reference value
) -> iterator
{
    size_t i, j;
    size_t index = position - begin();
    size_t arr_length = (length < m_length - j)? length : m_length - j;
    value_type* arr = new value_type[arr_length];

    for(i = index, i = index; j < length && i < m_length; i++, j++){
        arr[j] = move(m_data[i]);
        m_data[i] = value;
    }

    while(j++ < length) push_back(value);

    j = 0;
    while(i < arr_length) push_back(move(arr[j++]));

    delete[] arr;
    return begin() + index;
}



template <typename T>
template <typename Iterator>
auto Vector<T>::insert(iterator position, Iterator first, Iterator last)
-> iterator
{
    size_t index = position - begin();
    Vector<value_type> v;
    Iterator it = first;
    for(size_t i = index; i < m_length; i++, it++){
        v.push_back(move(m_data[i]));
        m_data[i] = *it;
    }
    while(it != last) push_back(*it);
    for(reference value: v) push_back(move(value));
    return begin() + index;
}


template <typename T>
auto Vector<T>::erase(iterator position) -> iterator {
    size_t index = position - begin();
    for(size_t i = index + 1; i < m_length; i++) swap(m_data[i-1], m_data[i]);
    pop_back();
    return begin() + index;
}


template <typename T>
auto Vector<T>::erase(iterator first, iterator last) -> iterator
{
    // Will complete it later
}


template <typename T>
void Vector<T>::swap(Vector& other){
    swap(m_length, other.m_length);
    swap(m_capacity, other.m_capacity);
    swap(m_data, other.m_data);
}


template <typename T>
void Vector<T>::clear() noexcept
{
    delete[] m_data;
    m_length = 0;
    m_capacity = 0;
    m_data = nullptr;
}


template <typename T>
template <typename...Args>
auto Vector<T>::emplace(iterator position, Args&&... args) -> iterator
{
    size_t index = position - begin();
    insert(position, value_type(args...));
    return begin() + index;
}


template <typename T>
template <typename...Args>
void Vector<T>::emplace_back(Args&&... args)
{
    push_back(value_type(args...));
}


template <typename T>
bool operator==(const Vector<T>& lhs, const Vector<T>& rhs){
    if(lhs.m_length != rhs.m_length) return false;
    size_t length = (lhs.m_length < rhs.m_length) ? lhs.m_length : rhs.m_length;
    for(size_t i = 0; i < length; i++)
        if(lhs.m_data[i] != rhs.m_data[i]) return false;
    return true;
}


template <typename T>
bool operator!=(const Vector<T>& lhs, const Vector<T>& rhs){
    return !operator== (lhs, rhs);
}


template <typename T>
bool operator< (const Vector<T>& lhs, const Vector<T>& rhs)
{
    return lexicographical_compare(
        lhs.begin(), lhs.end(), rhs.begin(), rhs.end()
    );
}


template <typename T>
bool operator<=(const Vector<T>& lhs, const Vector<T>& rhs)
{
    return !lexicographical_compare(
        rhs.begin(), rhs.end(), lhs.begin(), lhs.end()
    );
}


template <typename T>
bool operator> (const Vector<T>& lhs, const Vector<T>& rhs)
{
    return lexicographical_compare(
        rhs.begin(), rhs.end(), lhs.begin(), lhs.end()
    );
}


template <typename T>
bool operator>=(const Vector<T>& lhs, const Vector<T>& rhs)
{
    return !lexicographical_compare(
        lhs.begin(), lhs.end(), rhs.begin(), rhs.end()
    );
}


template <typename T>
void swap(Vector<T>& v1, Vector<T>& v2)
{
    swap(v1.m_length, v2.m_length);
    swap(v1.m_capacity, v2.m_capacity);
    swap(v1.m_data, v2.m_data);
}

#endif
