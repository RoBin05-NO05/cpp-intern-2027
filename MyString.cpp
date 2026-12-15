#include <cstddef>
#include <cstring>
#include <iostream>

class MyString {
public:
    MyString();
    explicit MyString(const char* s);
    MyString(const MyString& other);
    MyString& operator=(const MyString& other);
    ~MyString();

    size_t size() const { return len; }
    const char* c_str() const { return data_; }

private:
    char* data_;
    size_t len;
};

void take(MyString s) { std::cout << "take: " << s.c_str() << "\n"; }

int main() {
    MyString a("hello");
    MyString b = a;                  // 拷贝构造
    MyString c;
    c = a;                           // 拷贝赋值
    c = c;                           // 自赋值
    take(a);                         // 传值

    std::cout << a.c_str() << " " << a.size() << "\n";
    std::cout << b.c_str() << " " << b.size() << "\n";
    std::cout << c.c_str() << " " << c.size() << "\n";

    MyString empty;
    std::cout << "empty size=" << empty.size() << "\n";
    return 0;
}

MyString::MyString(){
    MyString::data_ = new char[1];
    MyString::data_[0] = '\0';
    MyString::len = 0;
}

MyString::MyString(const char* s){
    MyString::len = strlen(s);
    MyString::data_ = new char[len + 1];
    strcpy(data_, s);
}

MyString::MyString(const MyString& s){
    MyString::len = s.len;
    MyString::data_ = new char[len + 1];
    strcpy(MyString::data_, s.data_);
}

MyString& MyString::operator=(const MyString& other){
    if(this != &other){
        char* newData = new char[other.len + 1];
        strcpy(newData,other.data_);
        delete[] this->data_;
        this->len = other.len;
        this->data_ = newData;
    }
    return *this;
}

MyString::~MyString(){
    delete[] MyString::data_;
}