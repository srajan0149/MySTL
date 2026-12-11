#ifndef MYSTL_ARRAY_HPP
#define MYSTL_ARRAY_HPP

#include <cstdlib>
#include <cstring>
#include <initializer_list>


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

        T* m_data = nullptr;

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
        class const_iterator;
        class reverse_iterator;
        class const_reverse_iterator;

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

#include "array.cpp"
#include "iterator.cpp"

#endif
