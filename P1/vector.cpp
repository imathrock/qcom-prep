#include<iostream>
#include<memory>
#include<utility>
using namespace std;

/*
Thought dump.
This class should also follow the rule of 5 and all of the constructors destructors 
copy constructor/assignment and move constructor/assignment need to be initialized. I will only look at
other functions once these are done. 

The members: 
I'd need a template pointer to an array. I'd need something that tells us how big the vector is and 
what it's capacity is.

4 more functions need to be defined. 

the copy constructor would return a vector. Takes in an argument of a const lvalue reference because we mustnt 
change the address.

move constructors take in a rvalue reference because the object to be moved is an xvalue.
Move assignment returns a reference to the moved object. just like copy. 

Let's write the constructors and destructors. To begin with we are assuming that the template has no inherent
constructor of it's own so we must simply allocate memory and do a static cast. 

Thinking about the constructor, If the capacity is 0 then no need to copy. If it's not, then we need to allocate memory
and then copy the data as is into the new array. 


*/

template <typename T>
class Vector
{
private:
    T*data_;
    size_t size_;
    size_t capacity_;

    void destroy_and_free() noexcept {
        destroy(data_,data_+size_);
        operator delete(data_);
    };

    void swap(Vector& other) noexcept{
        std::swap(size_,other.size_);
        std::swap(capacity_,other.capacity_);
        std::swap(data_,other.data_);
    }

public:
    // Takes no arguments
    Vector(){
        data_ = nullptr;
        size_ = 0; capacity_ = 0;
    };

    ~Vector(){ destroy_and_free(); };

    // copy constructor 
    Vector(const Vector& other) : size_(other.size_), capacity_(other.capacity_) {
        if(capacity_ == 0) {data_=nullptr; return;}
        data_ = static_cast<T*>(::operator new(capacity_*sizeof(T))); 
        size_t i = 0;
        try{
            for(; i < other.size_; i++){ ::new (data_+i) T(other.data_[i]); }
        }
        catch(...){
            destroy(data_,data_+i);
            operator delete(data_);
            throw;
        }
    };

    // copy assignment 
    Vector& operator=(const Vector& other){
        if(&other!=this){
            Vector temp(other);
            swap(temp);
        }
        return *this;
    };

    // move constructor
    Vector(Vector&& other) noexcept : size_(other.size_), capacity_(other.capacity_) {
        data_ = other.data_;
        other.data_ = nullptr; other.size_ = 0; other.capacity_ = 0;
    };
    
    // move assignment
    Vector& operator=(Vector&& other) noexcept {
        if(&other!=this){
            destroy(data_,data_+size_);
            operator delete(data_);
            size_ = other.size_; capacity_ = other.capacity_; data_ = other.data_;
            other.data_ = nullptr; other.size_ = 0; other.capacity_ = 0;
        }
        return *this;
    };

    void reserve(size_t new_cap){
        if(new_cap <= capacity_) return;
        T* new_data = static_cast<T*>(::operator new(new_cap*sizeof(T)));
        for(size_t i = 0; i < size_; i++){ ::new (new_data+i) T(move_if_noexcept(data_[i])); }
        destroy_and_free();
        data_ = new_data;
        capacity_ = new_cap;
    }

    size_t size() const { return size_; };
    size_t capacity() const { return capacity_; };

    void push_back(const T& t){
        if(size_ == capacity_) { 
            if(capacity_ == 0) capacity_++;
            reserve(capacity_*2); 
        }
        ::new (data_+size_) T(t);
        size_++;
    };
    
    void push_back(T&& t){
        if(size_ == capacity_) {    
            reserve(capacity_ == 0 ? 1 : capacity_ * 2); 
        }
        ::new (data_+size_) T(std::move(t));
        size_++;
    };

    void pop_back(){
        if(size_!=0){ 
            size_--;
            destroy_at(data_+size_);
        }
    }

    T& operator[](size_t i){ return data_[i]; };
    const T& operator[](size_t i) const { return data_[i]; };

    T* begin(){ return data_; };
    T* end(){ return data_+size_; };
    
    const T* cbegin() const { return data_; };
    const T* cend() const { return data_+size_; };

    bool empty() const { return (size_ == 0); };

    void resize(size_t count){
        if(count < size_ ){
            std::destroy(data_+count,data_+size_);
            size_ = count;
        } 
        if(count > size_){
            if(count>capacity_){ reserve(count);} 
            for (; size_ < count; size_++){
                ::new (data_+size_) T();
            }
        }
    };

    template <typename... Args>
    T& emplace_back(Args&&... args){
        if(size_ == capacity_) { 
            reserve(capacity_ == 0 ? 1 : capacity_ * 2); 
        }
        ::new (data_+size_) T(std::forward<Args>(args)...);
        size_++;
        return data_[size_-1];
    };

};

class inte
{
private:
    int data;
public:
    inte(/* args */);
    ~inte();
};


int main(){
    Vector<int> test1;
    Vector<int> test2;

    test1 = test2;
    Vector<int> test3 = test1;
    
    test1 = move(test2);
    Vector<int> test4 = move(test1);
    cout<< "Copy and Move constructors work\n";

    test1.push_back(5);
    for (size_t i = 0; i < test1.size(); i++){
        cout<< test1[i] << "\n";
    }

    test1.push_back(test1[0]);
    
    cout<<"\n";
    
    for (size_t i = 0; i < 10; i++){
        test1.push_back(i);
    }
    for (size_t i = 0; i < test1.size(); i++){
        cout<< test1[i] << " ";
    }

    cout<<"\n";
    test1.pop_back();
    for (size_t i = 0; i < test1.size(); i++){
        cout<< test1[i] << " ";
    }

    cout<<"\n";
    test1.pop_back();
    test1.pop_back();
    for (size_t i = 0; i < test1.size(); i++){
        cout<< test1[i] << " ";
    }

    cout<<"\n";
    
    test1.resize(15);
    for (size_t i = 0; i < test1.size(); i++){
        cout<< test1[i] << " ";
    }
    cout<<"\n";
    
    for (size_t i = 0; i < 5; i++){
        test1.emplace_back(i);
    }

    for (size_t i = 0; i < test1.size(); i++){
        cout<< test1[i] << " ";
    }
    cout<<"\n";

    return 0;
}