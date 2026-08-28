#include <iostream>
#include <vector>
#include <numeric>
#include <atomic>
int main(){
    std::vector<int> v(1000); std::iota(v.begin(), v.end(), 1);
    std::atomic<long> a{0};
    for(int x : v) a += x;
    std::cout << "C++ ok: sum=" << a.load() << " std=" << __cplusplus << "\n";
}
