/*
 * https://stackoverflow.com/a/213135
 * Using this answer as base, I will be using typename anywhere and everywhere
 * I can use them
 */

#ifndef MYSTL_ALGORITHMS_HPP
#define MYSTL_ALGORITHMS_HPP


namespace mystl
{
template <typename It1, typename It2>
bool lexicographical_compare(
    It1 it1_begin, It1 it1_end,
    It2 it2_begin, It2 it2_end
    );


template <typename It1, typename It2, typename Compare>
bool lexicographical_compare(
    It1 it1_begin, It1 it1_end,
    It2 it2_begin, It2 it2_end,
    Compare cmp
    );
}


#include "lexicographical_compare.inl"

#endif
