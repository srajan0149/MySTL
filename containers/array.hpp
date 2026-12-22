#ifndef MYSTL_ARRAY_HPP
#define MYSTL_ARRAY_HPP

#include <initializer_list>
#include <stdexcept>
#include <type_traits>

using std::initializer_list;
using std::size_t;
using std::out_of_range;
using std::conditional;


namespace mystl
{
    /***************************************************************************
     * Array iterator template template
     **************************************************************************/
    template <typename T, bool isConst, bool isReverse>
    class ArrayIterator
    {
    public:
        ///////////////////////////////////////////////////////////
        /// "Using" aliases
        ///////////////////////////////////////////////////////////
        using value_type = typename conditional<isConst, const T, T>::type;
        using reference = value_type&;
        using const_reference = const value_type&;
        using pointer = value_type*;

    private:
        pointer m_ptr = nullptr;

    public:
        ///////////////////////////////////////////////////////////
        /// Constructors
        ///////////////////////////////////////////////////////////
        ArrayIterator(){}

        ArrayIterator(const pointer ptr): m_ptr{ptr} {}

        ArrayIterator(ArrayIterator<T, true, isReverse>& it)
        {
            m_ptr = it.m_ptr;
        }

        ArrayIterator(ArrayIterator<T, false, isReverse>& it)
        {
            m_ptr = it.m_ptr;
        }

        ///////////////////////////////////////////////////////////
        /// Copy assignment operator
        ///////////////////////////////////////////////////////////
        auto operator= (ArrayIterator<T, isConst, isReverse>& it)
        -> ArrayIterator<T, isConst, isReverse>&
        {
            m_ptr = it.m_ptr;
        }

        auto operator= (ArrayIterator<T, !isConst, isReverse>& it)
        -> ArrayIterator<T, isConst, isReverse>&
        {
            m_ptr = it.m_ptr;
        }

        ///////////////////////////////////////////////////////////
        /// Element access
        ///////////////////////////////////////////////////////////
        auto operator* () const -> reference
        {
           return *m_ptr;
        }

        template <typename Int>
        auto operator[] (Int index) const -> reference
        {
            // Compiler should be able to remove other branch at compile-time
            // constexpr does not gurrantee compile time evaluation
            // and consteval is not in C++11
            if(isReverse) return *(m_ptr - index);
            else return *(m_ptr + index);
        }

        ///////////////////////////////////////////////////////////
        /// Relational operators
        ///////////////////////////////////////////////////////////
        friend bool operator==
        (const ArrayIterator it1, const ArrayIterator it2)
        {
            return it1.m_ptr == it2.m_ptr;
        }

        friend bool operator!=
        (const ArrayIterator it1, const ArrayIterator it2)
        {
            return it1.m_ptr != it2.m_ptr;
        }

        friend bool operator<
        (const ArrayIterator it1, const ArrayIterator it2)
        {
            if(isReverse) return it1.m_ptr > it2.m_ptr;
            else return it1.m_ptr < it2.m_ptr;
        }

        friend bool operator<=
        (const ArrayIterator it1, const ArrayIterator it2)
        {
            if(isReverse) return it1.m_ptr >= it2.m_ptr;
            else return it1.m_ptr < it2.m_ptr;
        }

        friend bool operator>
        (const ArrayIterator it1, const ArrayIterator it2)
        {
            if(isReverse) return it1.m_ptr < it2.m_ptr;
            else return it1.m_ptr > it2.m_ptr;
        }

        friend bool operator>=
        (const ArrayIterator it1, const ArrayIterator it2)
        {
            if(isReverse) return it1.m_ptr <= it2.m_ptr;
            else return it1.m_ptr >= it2.m_ptr;
        }

        ///////////////////////////////////////////////////////////
        /// Increment and Decrement operators
        ///////////////////////////////////////////////////////////
        auto operator++ () -> ArrayIterator
        {
            if(isReverse) m_ptr--;
            else m_ptr++;
            return *this;
        }

        auto operator-- () -> ArrayIterator
        {
            if(isReverse) m_ptr++;
            else m_ptr--;
            return *this;
        }

        template <typename Int>
        friend auto operator+ (const ArrayIterator& it, Int n) -> ArrayIterator
        {
            if(isReverse) return it.m_ptr - n;
            else return it.m_ptr + n;
        }

        template <typename Int>
        friend auto operator- (const ArrayIterator& it, Int n) -> ArrayIterator
        {
            if(isReverse) return it.m_ptr + n;
            else return it.m_ptr - n;
        }

        friend auto operator-
        (const ArrayIterator& it1, const ArrayIterator& it2) -> size_t
        {
            if(isReverse) return it2.m_ptr - it1.m_ptr;
            else return it1.m_ptr - it2.m_ptr;
        }

        ///////////////////////////////////////////////////////////
        /// Pointer getter
        ///////////////////////////////////////////////////////////
        auto ptr() const -> pointer
        {
            return m_ptr;
        }
    };


    /***************************************************************************
     * Array template
     **************************************************************************/
    template <typename T, size_t N>
    class Array
    {
    public:
        using value_type = T;
        using reference = T&;
        using const_reference = const T&;
        using pointer = T*;
        using const_pointer = const T*;

        using iterator = ArrayIterator<T, false, false>;
        using const_iterator = ArrayIterator<T, true, false>;
        using reverse_iterator = ArrayIterator<T, false, true>;
        using const_reverse_iterator = ArrayIterator<T, true, true>;

    private:
        pointer m_data = new value_type[N];

    public:
        Array();
        Array(initializer_list<value_type> ilist);

        ~Array();

        // Copy and move assignment operator
        Array& operator= (const Array& arr);
        Array& operator= (Array&& arr);
        Array& operator= (initializer_list<value_type> ilist);

        // Element access
        reference operator[] (size_t index);
        const_reference operator[] (size_t index) const;
        reference at(size_t index);
        const_reference at(size_t index) const;
        reference front();
        const_reference front() const;
        reference back();
        const_reference back() const;

        // Iterators
        iterator begin();
        const_iterator begin() const;
        iterator end();
        const_iterator end() const;
        const_iterator cbegin() const;
        const_iterator cend() const;
        reverse_iterator rbegin();
        const_reverse_iterator rbegin() const;
        reverse_iterator rend();
        const_reverse_iterator rend() const;
        const_reverse_iterator crbegin() const;
        const_reverse_iterator crend() const;

        // Capacity
        bool empty() const;
        size_t length() const;

        // Operations
        void fill(const_reference value);
        void fill(value_type&& value);
        void swap(Array& other);
    };

    /***************************************************************************
     * Constructors and Destructor
     **************************************************************************/
    template <typename T, size_t N>
    Array<T, N>::Array(){}

    template <typename T, size_t N>
    Array<T, N>::Array(initializer_list<value_type> ilist)
    {
        typename initializer_list<value_type>::iterator it = ilist.begin();
        typename initializer_list<value_type>::iterator last = ilist.end();
        for(size_t i = 0; i < N && it != last; i++, it++) m_data[i] = *it;
    }

    template <typename T, size_t N>
    Array<T, N>::~Array()
    {
        delete[] m_data;
    }


    /***************************************************************************
     * Copy and move assignment operators
     **************************************************************************/
    template <typename T, size_t N>
    auto Array<T, N>::operator= (const Array<T, N>& arr) -> Array<T, N>&
    {
        for(size_t i = 0; i < N; i++) m_data[i] = arr.m_data[i];
        return *this;
    }

    template <typename T, size_t N>
    auto Array<T, N>::operator= (Array<T, N>&& arr) -> Array<T, N>&
    {
        delete[] m_data;
        m_data = arr.m_data;
        arr.m_data = nullptr;
        return *this;
    }

    template <typename T, size_t N>
    auto Array<T, N>::operator= (initializer_list<value_type> ilist)
    -> Array<T, N>&
    {
        typename initializer_list<value_type>::iterator it = ilist.begin();
        typename initializer_list<value_type>::iterator last = ilist.end();
        for(size_t i = 0; i < N && it != last; i++, it++) m_data[i] = *it;
        return *this;
    }


    /***************************************************************************
     * Element access
     **************************************************************************/
    template <typename T, size_t N>
    auto Array<T, N>::operator[] (size_t index) -> reference
    {
        return m_data[index];
    }

    template <typename T, size_t N>
    auto Array<T, N>::operator[] (size_t index) const -> const_reference
    {
        return m_data[index];
    }


    template <typename T, size_t N>
    auto Array<T, N>::at(size_t index) -> reference
    {
        if(index >= N) throw out_of_range("Can not access element of range");
        return m_data[index];
    }

    template <typename T, size_t N>
    auto Array<T, N>::at(size_t index) const -> const_reference
    {
        if(index >= N) throw out_of_range("Can not access element of range");
        return m_data[index];
    }


    template <typename T, size_t N>
    auto Array<T, N>::front() -> reference
    {
        return m_data[0];
    }

    template <typename T, size_t N>
    auto Array<T, N>::front() const -> const_reference
    {
        return m_data[0];
    }


    template <typename T, size_t N>
    auto Array<T, N>::back() -> reference
    {
        return m_data[N-1];         // But what if N = 0
    }

    template <typename T, size_t N>
    auto Array<T, N>::back() const -> const_reference
    {
        return m_data[N-1];
    }


    /***************************************************************************
     * Iterators
     **************************************************************************/
    template <typename T, size_t N>
    auto Array<T, N>::begin() -> iterator
    {
        return m_data;
    }

    template <typename T, size_t N>
    auto Array<T, N>::begin() const -> const_iterator
    {
        return m_data;
    }


    template <typename T, size_t N>
    auto Array<T, N>::end() -> iterator
    {
        return m_data + N;
    }

    template <typename T, size_t N>
    auto Array<T, N>::end() const -> const_iterator
    {
        return m_data + N;
    }



    template <typename T, size_t N>
    auto Array<T, N>::cbegin() const -> const_iterator
    {
        return m_data;
    }

    template <typename T, size_t N>
    auto Array<T, N>::cend() const -> const_iterator
    {
        return m_data + N;
    }


    template <typename T, size_t N>
    auto Array<T, N>::rbegin() -> reverse_iterator
    {
        return m_data + N - 1;
    }

    template <typename T, size_t N>
    auto Array<T, N>::rbegin() const -> const_reverse_iterator
    {
        return m_data + N - 1;
    }


    template <typename T, size_t N>
    auto Array<T, N>::rend() -> reverse_iterator
    {
        return m_data - 1;
    }

    template <typename T, size_t N>
    auto Array<T, N>::rend() const -> const_reverse_iterator
    {
        return m_data - 1;
    }



    template <typename T, size_t N>
    auto Array<T, N>::crbegin() const -> const_reverse_iterator
    {
        return m_data + N - 1;
    }

    template <typename T, size_t N>
    auto Array<T, N>::crend() const -> const_reverse_iterator
    {
        return m_data - 1;
    }


    /***************************************************************************
     * Capacity
     **************************************************************************/
    template <typename T, size_t N>
    auto Array<T, N>::empty() const -> bool
    {
        return !N;
    }


    template <typename T, size_t N>
    auto Array<T, N>::length() const -> size_t
    {
        return N;
    }


    /***************************************************************************
     * Operations
     **************************************************************************/
    template <typename T, size_t N>
    auto Array<T, N>::fill(const_reference value) -> void
    {
        for(size_t i = 0; i < N; i++) m_data[i] = value;
    }

    template <typename T, size_t N>
    auto Array<T, N>::fill(value_type&& value) -> void
    {
        value_type temp = move(value);
        for(size_t i = 0; i < N; i++) m_data[i] = value;
    }


    template <typename T, size_t N>
    auto Array<T, N>::swap(Array<T, N>& other) -> void
    {
        pointer temp = other.m_data;
        other.m_data = m_data;
        m_data = temp;
    }

}   // namespace mystl
#endif
