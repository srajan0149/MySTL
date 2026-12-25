# Containers Library for MySTL

There are three classes of containers:
- sequence containers
- associative containers
- unordered associative containers

## Sequence containers
Implementing data structures which can be accessed sequentially

| Name of container | Short description | Status |
| --- | --- | --- |
| `Array` | fixed size continguous array | completed |
| `deque` | double-ended queue | pending |
| `forward_list` | singly-linked list | pending |
| `list` | doubly-linked list | pending |
| `Vector` | resizable contiguous array | started |

## Associative containers
Sorted data structures implementation that can be quickly searched in O(logn) 
complexity.

| Name of container | Short description | Status |
| --- | --- | --- |
| `set` | collection of unique keys, sorted by keys | pending |
| `map` | collection of key-value pairs, sorted by keys and keys are unique | pending |
| `multiset` | collection of keys, sorted by keys | pending |
| `multimap` | collection of key-value pairs, sorted by keys | pending |

## Unordered associative containers
Unordered associative containers implement unsorted (hashed) data structures 
that can be quickly searched (O(1) average, O(n) worst-time complexity)

| Name of container | Short description | Status |
| --- | --- | --- |
| `unordered_set` | collection of unique keys, hashed by keys | pending |
| `unordered_map` | collection of key-value pairs, hashed by keys | pending |
| `unordered_multiset` | collection of keys, hashed by keys | pending |
| `unordered_mutlimap` | collection of key-value pairs, hashed by keys | pending |


# Array
```cpp
template <typename T, std::size_t N>
Array<T, N>;
```
## Breaking changes from `std::array`
- `N = 0` (empty array) not allowd; It will give a static error if you try to 
do that.
- `size()` method is renamed to `length()`.
- It is named `Array`, not `array` as in standard library.
- `max_size()` method is absent.
