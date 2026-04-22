#ifndef EVIL_HPP
#define EVIL_HPP

#include <iostream>
#include <algorithm>
using namespace std;

class Evil{
private:
        int st, ed, val;
        int *data;

public:
    // Default constructor
    Evil() : st(0), ed(0), val(0), data(nullptr) {
        data = new int[1];
        data[0] = 0;
    }

    // Parameterized constructor
    Evil(int s, int e, int v) : st(s), ed(e), val(v), data(nullptr) {
        int n = (ed - st + 1);
        if (n <= 0) {
            // Fallback to a single element to keep class invariant
            n = 1;
            st = e; // keep size consistent if invalid range
        }
        data = new int[n];
        for (int i = 0; i < n; ++i) data[i] = 0;
    }

    // Copy constructor
    Evil(const Evil &other) : st(other.st), ed(other.ed), val(other.val), data(nullptr) {
        int n = ed - st + 1;
        if (n <= 0) n = 1; // safety
        data = new int[n];
        for (int i = 0; i < n; ++i) data[i] = other.data[i];
    }

    // Assignment operator overload
    Evil &operator=(const Evil &other) {
        if (this == &other) return *this;
        // Free current resources
        delete[] data;
        st = other.st; ed = other.ed; val = other.val;
        int n = ed - st + 1;
        if (n <= 0) n = 1;
        data = new int[n];
        for (int i = 0; i < n; ++i) data[i] = other.data[i];
        return *this;
    }

    // Subscript operator overload (non-const)
    int &operator[](int i){
        if (i < st || i > ed) return data[0];
        return data[i - st];
    }

    // Subscript operator overload (const)
    const int &operator[](int i) const{
        if (i < st || i > ed) return data[0];
        return data[i - st];
    }

    // Prefix ++
    Evil &operator++(){
        ++val;
        return *this;
    }

    // Postfix ++
    Evil operator++(int){
        Evil tmp(*this);
        ++val;
        return tmp;
    }

    // Output operator overload
    friend ostream &operator<<(ostream &os, const Evil &e){
        os << e.val << " ";
        int n = e.ed - e.st + 1;
        if (n <= 0) n = 1;
        for (int i = 0; i < n; ++i) os << e.data[i] << " ";
        os << '\n';
        return os;
    }

    // Destructor
    ~Evil(){
        delete[] data;
        data = nullptr;
    }

    void Print(){
            cout << val << " ";
            for(int i = 0;i < ed-st+1;++i)
                cout << data[i] <<" ";
            cout << endl;
        }
};

#endif//EVIL_HPP
