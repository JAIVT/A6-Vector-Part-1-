#include "vector.hpp"
int main() {
    dsa::Vector<int> v; v.push_back(42);
    return v.size() == 1 ? 0 : 1;
}
