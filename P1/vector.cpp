#include<iostream>
using namespace std;
/*
I believe this thing will also follow the rule of 5. 
*/
template <typename T>
class Vector
{
private:
    T*arr;
    size_t _size;
    size_t _capacity;
public:
    // Constructor
    Vector() :_size(0), _capacity(1) { arr = new T[_capacity](); };

    // Copy constructors
    Vector<T>(const Vector<T>& other) : _size(other._size), _capacity(other._capacity) {
        arr = new T[_capacity]();
        for (size_t i = 0; i < other._size; i++){ arr[i] = other.arr[i]; }
    };
    Vector<T>& operator=(const Vector<T>& other){
        if (&other==this){ return *this;}
        delete[] arr;
        arr = new T[other._capacity]();
        _size = other._size; _capacity = other._capacity;
        for (size_t i = 0; i < other._size; i++){ arr[i] = other.arr[i]; }
        return *this;
    };
    
    // Move constructors
    Vector<T>(Vector<T>&& other) noexcept: arr(other.arr), _size(other._size), _capacity(other._capacity) {
        other.arr = nullptr;
        other._size=0; other._capacity=0;
    };
    Vector<T>& operator=(Vector<T>&& other) noexcept {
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

    // size_t max_size() { return this->_capacity; };

    size_t capacity() { return this->_capacity; };

    void clear() { for (size_t i = 0; i < _size; i++){ arr[i] = 0; } };

    void insert(size_t pos ,T t) { 
        if(_size < pos) arr[pos] = t; _size++;
        else{
            if()
            for (size_t i = _size; i > pos; i--){
                arr[i+1] = arr[i];
            }
        }
        arr[pos] = t;  
    };

    void insert_range(){

    };

    void push_back(T t) {
        if(_size == _capacity){
            _capacity *= 2;
            T*new_arr = new T[_capacity];
            for (size_t i = 0; i < _size; i++){ new_arr[i] = arr[i]; }
            delete[] arr;
            arr = new_arr;
        }
        arr[_size++] = t;
    };

    void pop_back() {
        if(_size == 0){ return; }
        _size--;
    };    

    void swap();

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
            T*new_arr = new T[2*count]();
            for (size_t i = 0; i < _size; i++){
                new_arr[i] = arr[i];
            }
            delete[] arr;
            arr = new_arr;
            _capacity = 2*count; _size = count;
        }
    };

    T& front() {

    };
    T& back() {
         
    };

    ~Vector(){ delete[] arr; };
};

int main(){
    return 0;
}