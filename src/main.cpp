#include<iostream>
#include<memory>
#include"MySharedPtr.hpp"
using std::cout;

class MyDeleter{
    public:
    void operator()(int* ptr){
        delete ptr;
    }
};

int main(){
    MySharedPtr<int> ptr1;
    MySharedPtr<int> ptr2{new int{20}};

    cout<<ptr2.use_count()<<"\n";

    ptr1 = ptr2;

    cout<<ptr2.use_count()<<"\n";
    cout<<ptr1.use_count()<<"\n";

}