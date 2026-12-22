# Preface

Any code written, if to be used, should be tested.
But although this code is probably not going to be used, it also needs to be 
tested for my satisfaction.
Still the threshold of my satisfaction is not set, and thus the tests are not
definitive of exactly what should be tested.

I want to start with basic of classes, like proper instantiation, initialisation
, different methods and overloaded operators. At some point I might add tests 
for memory leaks using Valgrind or performance comparision against the standard
containers. However since I can not spend my whole vacation to just perfect a 
single container, I will skip a lot of things.

# What things am I (or will be) testing?
- Initialisation behaviour
    - default initialisation
    - using copy constructor
    - using `initializer_list`
    - using assignment
- Destructor behaviour
- Container methods behaviour
- Container method attributes with different states of container
- Iterator behaviour


# What things I want to check, but not right now?
- Performance
- Finding bugs or leaks using tools like valgrind (although I dont think would be any memory leak because of destructors)
- Comparing the source code with actual standard implementation
