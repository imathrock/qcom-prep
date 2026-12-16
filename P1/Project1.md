# Project 1
As part of preperation for the qualcomm interview I am going to make some basic projects that should help my case. 

## Unique pointer
Project overview: This project is a replicaiton of the unique pointer feature in C++ 11

a smart pointer is reponsible for an object managed via a pointer and it disposes of that object when the pointer goes out of scope. 

The object is disposed using the associated deleter when:
- the unique_ptr is destroyed.
- The object is assigned another pointer using reset or operator=

Passing unique ptr to functions mean that you have to use std::move.
Then if the pointer goes out of scope the object is destroyed so for that to not happen you have to return the pointer back. which can get ugly so you can define functions as const or use shared ptrs. 

The template for a unique pointer is given in cppreference 
```c++
template<
    class T,
    class Deleter = std::default_delete<T>
> class unique_ptr;
```

and

```c++
template <
    class T,
    class Deleter
> class unique_ptr<T[], Deleter>;
```

second one is used when we want to specify a particular deleter. 

### Implementation thought dump
The specification does not say how the pointer is implemented or stored but the provided template is to be used. 

This means I can store the pointer as a private member to the unique pointer class. 

According to the rule of 3/5/0 if a class needs a destructor, copy constructor or a copy assignment operator then it must have all 3. If it must also have move and move assignment then it must have all 5. 

```c++
#include<iostream>

using namespace std;

template <typename T>
class unq_ptr {
private:
    T*ptr;
public:

    // Constructor

    unq_ptr() noexcept : ptr(nullptr) {};

    explicit unq_ptr(T*p) : ptr(p) { cout<<"ptr created\n"; };

    // Delete copy instructions
    unq_ptr(const unq_ptr&) = delete; 
    unq_ptr& operator = (const unq_ptr&) = delete; 

    // Move constructor
    unq_ptr(unq_ptr&& other) noexcept: ptr(other.ptr){
        cout << "Move called\n";
        other.ptr = nullptr;
    };

    unq_ptr& operator=(unq_ptr&& other) noexcept{
        cout<<"Move assignment called\n";
        if(this != &other){ // Check if they're not the same object
            delete ptr;
            ptr = other.ptr;
            other.ptr = nullptr;
        }
        return *this;
    };

    // Destructor
    ~unq_ptr(){ 
        delete ptr;
        cout<<"ptr destroyed\n";
    };

    T* operator->() {return ptr;}
    T& operator*() {return *ptr;}

};
```