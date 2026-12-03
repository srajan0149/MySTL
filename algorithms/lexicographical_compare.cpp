#include "algorithms.hpp"

namespace mystl
{
    // Lexicographical comparison
    template <typename It1, typename It2>
    bool lexicographical_compare(
        It1 it1_begin, It1 it1_end,
        It2 it2_begin, It2 it2_end
        )
    {
        while(it1_begin != it1_end || it2_begin != it2_end){
            if(*it1_begin < *it2_begin) return true;
            if(*it1_begin > *it2_begin) return false;

            it1_begin++; it2_begin++;
        }

        return (it1_begin == it1_end) && (it2_begin != it2_end);
    }


    template <typename It1, typename It2, typename Compare>
    bool lexicographical_compare(
        It1 it1_begin, It1 it1_end,
        It2 it2_begin, It2 it2_end,
        Compare cmp
        )
    {
        while(it1_begin != it1_end || it2_begin != it2_end){
            if(cmp(*it1_begin, *it2_begin)) return true;
            if(cmp(*it2_begin, *it1_begin)) return false;
        }

        return (it1_begin == it1_end) && (it2_begin != it2_end);
    }
}
