#include<iostream>
#include<memory>
using namespace std;

/*
 Thinking thru the problem. A unique pointer is a pointer that can not be copied at all.
 For move operations, the pointers swap places and the old one is deleted so that any move
 is just a simple shifting pointer operation. This means the constructor needs nothing
 The copy constructor is defined as delete so that the compiler does not create it's own
 The move constructor also needs to be defined because of rule of 5 and it simply swaps pointers
 and deletes the old ones and returns *this. 

 So in a move constructor I would set the other pointer to null and set the current one to the other
 For a move assignment 
*/
template <typename T, typename Deleter = default_delete<T>>
class Unique_Ptr
{
private:
    T*ptr;
    Deleter deleter_{};
public:

    // Constructor
    Unique_Ptr() : ptr(nullptr) {};
    Unique_Ptr(T*p) : ptr(p) {};
    Unique_Ptr(T*p, Deleter deleter) : ptr(p), deleter_(deleter) {};

    // Copy constructors
    Unique_Ptr(const Unique_Ptr& other) = delete;
    Unique_Ptr& operator=(const Unique_Ptr& other) = delete;

    // Move constructors
    Unique_Ptr(Unique_Ptr&& other) noexcept: ptr(other.ptr) { 
        cout<<"move constructor\n"; 
        deleter_ = move(other.deleter_);
        other.ptr = nullptr; 
    };
    Unique_Ptr& operator=(Unique_Ptr&& other) noexcept {
        cout<<"move assignemnt\n";
        if(other.ptr != ptr){
            deleter_(ptr);
            ptr = other.ptr;
            deleter_ = move(other.deleter_);
            other.ptr = nullptr;
        }
        return *this;
    };

    T* operator->() {return ptr;};
    T& operator*() {return *ptr;};

    ~Unique_Ptr(){
        cout<<"deleter called\n";
        deleter_(ptr);
    };

    void reset() noexcept {
        cout<<"reset no arg called\n";
        deleter_(ptr);
        ptr = nullptr;
    };

    void reset(T*p) noexcept {
        cout<<"reset called\n";
        T*pp = ptr;
        ptr = p;
        if(pp != nullptr){
            deleter_(pp);
        }
    };

    // The get function is apparently needed to just return the stored raw pointer
    T* get() const noexcept {return ptr;};


};

template <typename T, typename... Args>
Unique_Ptr<T> Make_Unique(Args&&... args){
    return Unique_Ptr<T>(new T(forward<Args>(args)...));
}

class test
{
private:
    string str;
public:
    void test1(string strn);
    void test2();
};

void test::test1(string strn){
    this->str = strn;
    cout<< this->str <<" test1\n";
}

void test::test2(){
    cout<<" test2\n";
}

Unique_Ptr<test> do_test(Unique_Ptr<test> t){
    t->test1("yoyoyo");
    cout<<t.get()<<" \n";
    return t;
}

int main(){

    // This thing segfaults

    // test*tess = new test();
    // tess->test1("stringent");
    // do_test(tess);
    // tess->test1("string");
    // tess->test2();
    
    Unique_Ptr<test> tess = Make_Unique<test>();
    Unique_Ptr<test> tessy = Make_Unique<test>();
    tess->test1("stringent");
    cout<<tess.get()<<" \n";
    tess = do_test(move(tess));
    tess->test1("ugrjf");
    tess->test2();
    cout<<tess.get()<<" \n";

    cout<< sizeof(Unique_Ptr<int>) << " \n";
    cout<< sizeof(unique_ptr<int>) << " \n";
    

    // tessy = tess; // Fails to compile


    return 0;
}
