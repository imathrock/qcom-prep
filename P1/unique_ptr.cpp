#include<iostream>
using namespace std;

template <typename T>
class Unique_Ptr{
private:
    T*ptr;
public:
    explicit Unique_Ptr() noexcept: ptr(nullptr) { cout<<"nullptr\n";};
    explicit Unique_Ptr(T*p) noexcept: ptr(p) {cout<<"constructor called\n";};

    // Copy constructor 
    Unique_Ptr(const Unique_Ptr& other) = delete;
    Unique_Ptr& operator=(const Unique_Ptr& other) = delete;
 
    // Move constructor
    Unique_Ptr(Unique_Ptr&& other) noexcept : ptr(other.ptr) {
        cout<<"Move called\n";
        other.ptr = nullptr;
    }
 
    Unique_Ptr& operator=(Unique_Ptr&& other) noexcept // move assignment
    {
        cout<<"Move assignment called\n";
        if(this!= &other){
            std::swap(ptr, other.ptr);
            delete ptr;
        }
        return *this;
    };
    
    ~Unique_Ptr() {
        delete ptr;
        cout<<"deleter called\n";
    }
};


class test
{
private:
    string str;
public:
    void tester(string input);
    void testing();
};

void test::tester(string input )
{
    this->str = input;
    cout<<this->str<< " is the string\n";
}
void test::testing()
{
    cout<<"Testing called\n";
}

void do_test(test*t){
    // t->tester("tester");
    cout<< "doing a test\n";
    delete(t);
}

int main(){
    // test*tess = new test();
    // tess->tester("stringent");
    
    // do_test(tess);

    // tess->tester("string");
    
    Unique_Ptr<test> tess = <test>();

    tess->testing();

    return 0;
}