#include <cstddef>
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

using Num = vector<int>; //custom alias

Num fromString(const string& s) {
    Num v; 
    for (int i = s.size()-1; i>=0; i--) {
        v.push_back(s[i]-'0');
    }
    return v;
}

string toString(const Num& v) {
    string s;
    for (int i = v.size() - 1; i >= 0; i--) {
        s += char('0'+v[i]);
    }
    return s;
}

Num add(const Num& x, const Num& y){
    Num r;
    int carry = 0;
    size_t n = max(x.size(), y.size());
    for (size_t i = 0; i < n; i ++) {
        int s = carry;
        if(i<x.size()) s += x[i];
        if(i<y.size()) s += y[i];
        r.push_back(s%10);
        carry = s/10;
    }
    if(carry) r.push_back(carry);
    return r;
}

// making an assumption that x>=y
Num subtract(const Num& x, const Num& y) { 
    Num r;
    int borrow = 0;
    for (size_t i = 0; i<x.size(); i++){
        int s = x[i] - borrow;
        if (i<y.size()) s -= y[i];
        if (s < 0) { s += 10; borrow = 1;}
        else {borrow = 0;}
        r.push_back(s);
    }
    return r;
}

// left shift used for multiplication
Num shift(const Num& x, int k) {
    Num r(k, 0);  // Vector constructor 
    r.insert(r.end(), x.begin(), x.end());
    return r;
}

Num karatsuba(Num x, Num y) {
    // pad both to the same length n
    size_t n = max(x.size(), y.size());
    x.resize(n, 0);
    y.resize(n, 0);

    // base case
    if (n == 1)
        return fromString(to_string(x[0]*y[0]));

    // Split at m digits from left
    size_t m = n/2;
    Num b(x.begin(), x.begin()+m);
    Num a(x.begin() +m, x.end());
    Num d(y.begin(), y.begin()+m);
    Num c(y.begin() + m, y.end());

    // Recursion: 3 multiplies
    Num ac = karatsuba(a, c);
    Num bd = karatsuba(b, d);
    Num p = karatsuba(add(a, b), add(c,d));

    Num mid = subtract(subtract(p, ac), bd);

    Num r = add(add(shift(ac, 2*m), shift(mid, m)), bd);
    return r;
}

int main() {
    string s1, s2;
    cin >> s1 >> s2;
    Num result = karatsuba(fromString(s1), fromString(s2));
    cout << toString(result) << endl;
    return 0;
}