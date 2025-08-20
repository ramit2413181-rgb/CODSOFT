#include <iostream>
using namespace std;

int main(){
    double  nums1;
    cout << "Enter nums1";
    cin >> nums1;
    char ch;
    cout << "Enter arithmetic operator";
    cin >> ch;
    double nums2;
    cout << "Enter nums2";
    cin >> nums2;
    if(ch == '+'){
        cout << nums1 + nums2;
    }
    if(ch == '-'){
        cout << nums1 - nums2;
    }
    if(ch == '*'){
        cout << nums1*nums2;
    }
    if(ch == '/'){
        cout << nums1/nums2;
    }
    
    return 0;
}