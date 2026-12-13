#ifndef MYSTL_VECTOR_HPP
#define MYSTL_VECTOR_HPP

#include <initializer_list>

using std::size_t;
using std::initializer_list;

namespace mystl
{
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
        size_t m_length = 0;
        size_t m_size = 0;
        size_t m_capacity = 0;
        pointer m_data = nullptr;

    public:
        // Constructors
        Vector();
        Vector(size_t length);
        Vector(size_t length, const value_type& value);
        template <typename Iterator>
        Vector(Iterator begin, Iterator end);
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
        size_t size();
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
        void assign(Iterator begin, Iterator end);
        void assign(size_t length, const value_type& value);
        void assign(initializer_list<value_type> ilist);
        void push_back(const value_type& value);
        void push_back(value_type&& value);
        void pop_back();
        iterator insert(const_iterator position, const value_type& value);
        iterator insert(const_iterator position, value_type&& value);
        iterator insert(
            const_iterator position, size_t length, const value_type& value
        );
        template <typename Iterator>
        iterator insert(const_iterator position, Iterator begin, Iterator end);
        iterator erase(const_iterator position);
        iterator erase(const_iterator begin, const_iterator end);
        void swap(Vector& other);
        void clear() noexcept;
        template <typename...Args>
        iterator emplace(const_iterator position, Args&&... args);
        template <typename...Args>
        iterator emplace_back(Args&&... args);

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


#endif
