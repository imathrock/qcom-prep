#include<iostream>
#include<memory>

using namespace std;
template <typename T>
class Vector
{
private:
    T*arr;
    size_t _size;
    size_t _capacity;

    void destroy_and_free() noexcept {
        destroy(arr,arr+_size);
        operator delete(arr);
    }

    void reserve(size_t new_cap){
        T*new_arr = new T[new_cap];
        new_arr = static_cast<T*>(::operator new(new_cap*sizeof(T)));
        for (size_t i = 0; i < _size; i++){ new_arr[i] = move_if_noexcept(arr[i]); }
        destroy_and_free();
        arr = new_arr;
    }

public:
    // Constructor
    Vector(){
        arr = nullptr;
        _size = 0; _capacity = 0;
    };

    // Copy constructors
    Vector(const Vector& other) : _capacity(other._capacity) {
        if(_capacity == 0){ arr = nullptr; return;}
        arr = static_cast<T*>(::operator new(_capacity*sizeof(T)));
        try{
            for (; _size < other._size; ++_size){ new (arr+_size) T(other.arr[_size]); }  
        }
        catch(...){
            for (size_t i = 0; i < _size; ++i){ destroy_at(arr+i); }   
            operator delete(arr);
            throw;
        }
    };
    // copy assignment operator. 
    Vector& operator=(const Vector& other){
        if (&other!=this){
            Vector temp(other);
            swap(temp);
        }
        return *this;
    };
    
    // Move constructors
    Vector(Vector&& other) noexcept: arr(other.arr), _size(other._size), _capacity(other._capacity) {
        other.arr = nullptr;
        other._size=0; other._capacity=0;
    };
    Vector& operator=(Vector&& other) noexcept {
        if (&other==this){ return *this; }
        delete[] arr;
        arr = other.arr;
        _size = other._size; _capacity = other._capacity;
        other.arr = nullptr;
        other._size=0; other._capacity=0;
        return *this;
    };

    T* begin() { return arr; };
    T* end() {return arr+_size; };

    const T* cbegin() { return arr; };
    const T* cend() {return arr+_size; };

    bool empty() {return (this->begin() == this->end());};

    size_t size() { return this->_size; };

    size_t capacity() { return this->_capacity; };

    void push_back(T t) {
        if(_capacity == 0) {
            _capacity++;
            reserve(_capacity);
        }
        if(_size == _capacity){
            _capacity *= 2;
            reserve(_capacity);
        }
        arr[_size++] = t;
    };

    void pop_back() {
        if(_size == 0){ return; }
        _size--;
    };    

    void resize( size_t count ) {
        if(count < _size){ 
            for (; _size > count; --_size){
                arr[_size] = static_cast<T>(0);
            }
        }
        if(count > _size && count < _capacity){
            for (; _size < count; _size++){
                arr[_size] = static_cast<T>();
            }
        }
        if(count >= _capacity){
            reserve(2*count);
            _capacity = 2*count; _size = count;
        }
    };

    ~Vector(){ delete[] arr; };
};

int main(){

    return 0;
}

/*
*/