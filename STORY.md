# Idea of this file
I have been trying to experiment with a new concept (atleast for me) - writing
the choices that I make like a story, with a timeline.

I am a believer that almost every choice a programmer makes in a program is 
caused by multiple factors and comments do not honestly credit those factors,
and neither they should. Comments are for explaining how things work not why
they are there in the first place. Not every design choice needs to be 
documented unless it is met with a constraint. I am just blabbering some cool
words at this point. You can think this md file as a journal of a 
(old-fashioned) programmer.

# Idea of the project
I have been thinking of doing some "good" project in C++ for a while now. With 
lack of sufficient time (though somehow I have sufficient time for playing 
minecraft for nights) and not iteresting ideas, I have waited quite long for 
this moment. 

I have also been wanting to learn the complexities of C++ and the exhaustive 
STL, and suddenly there was a great project - re-implementing the whole STL
from scratch. What I meant was implementing containers and algorithms, not the 
whole STL but as it turns out I also want to re-implement iterators which is 
kind of headspinning after learning multiple concepts like `friend`, 
`non-member functions` and returning `lvalue` vs `rvalue`. I think I am way 
ahead of how I wanted to tell the story.

# Roadmap
Ohk, in my mind I want to implement all of containers and algorithms. I check 
out the containers, we have sequence containers, associative containers and unordered-associative containers. I have some idea of these data structures, 
but implementing them from scratch will require some work. And note that I 
wont look into the actual implementation code from the library. I will just 
learn how these data structures are generally implemented using abstract or 
pseudocodes and then go on to implement them on my own. I will also check what
members and non-member functions they implement from 
[cplusplus.com](https://cplusplus.com/) and 
[cppreference.com](https://cppreference.com/) so that I can provide those 
interfaces. ~~But I will also leave out redundant stuff like aliasing `cbegin` 
to `begin`.~~ (Check PS at Iterators section)

That was my road map.

# Array
I have to implement array now. I need to learn revise `class`es, `public`, 
`private`, `template`s, member functions and why all of the class template 
definition should be in a single file. And 
[learncpp.com](https://www.learncpp.com/) is really a good resource for that.

Though I was just revisiting, so somethings like `constexpr`, I still dont 
know much but from the name I have some intuition. By the way during 
implementation of getters (public functions returning private variables) I was
kind of thinking that whether these getters create a new stack frame as normal
functions do. I just think that is very inefficient if all you have to do is 
return a private member.

As an experiment I actually implemented a simple class with a constexpr member
function returning a private member variable and checked out the assembly. But
C++ assembly output is kind of way complicated to understand than normal C 
programs. I think that is particularly because of the encapsulation and other
features that classes provide. In `-O0` compilation, I found out where the 
member function was being called, but I could not in `-O3` compilation. I just
thought we can discover that later.

I also found out about returning an `lvalue` vs `rvalue` which apparantly I 
had never heard. Of course I have not heard of a lot of things in C++, but 
things is kinda very elegant but also tedious, since now I have to write 
repeat the same function definition with just ampersand moved from one 
location to another. But still its pretty cool concept.

Then there was this thing:
```cpp
template <typename T, std::size_t N>
class Array{
    // Other definitions and declarations
    friend bool operator== (Array<T, N>& lhs, Array<T, N>& rhs);
    // Some more definitions and declarations
}
```
Is there any issue with this? I didn't thought so. But apparantly we get an
"friend operator declaration non-template function warning" from compiler. I 
fixed that warning in 
[1a63424](https://github.com/srajan0149/MySTL/commit/1a634243032975c7113f980eac4c4586834c44b8)
but I still don't really understand actual cause. That is also on my list to 
understand. C++ is really complex. I think the main reason is that they want to
solve almost every problem the programmer has in programming. I don't think 
every problem needs to be solved. Just look at the initialisation nightmare in 
C++.

During some other work, I wanted to check on different ways of initialisation 
of `vector` and I found some stackoverflow comment pointing to a 
[youtube video](https://youtu.be/7DTlWPgX6zs) from CppCon 2018. Its an absolute
nightmare really!

There is one more thing - Iterators. I understand what iterators are, just like
pointers but the nuances in OOP sense is something I am struggling with. 
Although I didn't thought of implementing iterators before, the nuances of 
different classes of iterators and the implementation for each of the container
iterators requires me to re-implement them also. I may be wrong in multiple 
ways, but I want to implment them. Temporarily I implemented an iterator as a
member class of Array, for some reason I felt overwhelmed to overload the 
operators and figuring out whether to use references or copy initialiser. Its
good, but complicated.

After implementing, I wrote a simple test case to check for `begin() == end()` 
for zero size array and .... it didn't work. Some type conversion was ill 
formed and there were wrong return types which I fixed in [af6dbf5](https://github.com/srajan0149/MySTL/commit/af6dbf5958d5e2cde132e0fd4c0d22ac4cf57d54).

Until now I have not written test cases so exhaustively as I might need here. 
It should be a good experience for me but that is tedious. I will instead go on
implementing iterators and other containers before writing good test cases. Of 
course I can use some testing frameworks, but I just don't want to. So yeah 
thats it.

# Iterators
I need a deeper into C++ iterator classes before I go on implementing them and
other containers, so I found another CppCon video by the same person as the
last video - [Back to Basics: Iterators in C++ - Nicolai Josuttis - CppCon 2023](https://youtu.be/26aW6aBVpk0)

PS: The iterator youtube video was absolutely amazing and clarified a lot of 
things. I came to know that `begin()` and `cbegin()` have different use cases. 
`cbegin()` returns a `const_iterator` so that the underlying value can not be 
modified while iterating. And earlier there used to be iterator base class 
which was used to derive iterators for different containers, nowadays the 
iterator base class is for pure abstraction and [everything that behaves like an iterator is an iterator](https://youtu.be/26aW6aBVpk0?t=1950)
