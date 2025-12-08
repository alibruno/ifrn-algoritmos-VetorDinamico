#include "vector-linked.hpp"
#include <iostream>
#include <cassert>

int main(int argc, char *argv[]) {
    vector_linked v;
    int i = 0;
    assert(v.is_empty());
    for (int i = 0 ; i< 10 ; ++i){
        v.push_back(i);
        assert(v.back()== i);
    }
    std::cout << v.get_at(10) << std::endl;
    assert(not v.is_empty());
    v.pop_back();
    std::cout << v.back() << std::endl;
    assert(v.back() == 8);
    v.pop_front();
    std::cout << v.back() << std::endl;
    assert(v.back() == 8);
    v.push_front(10);
    std::cout << v.back() << std::endl;
    assert(v.back() == 8);
    v.insert_at(0, 11);
    std::cout << v.back() << std::endl;
    assert(v.back() == 8);
    std::cout << v.back() << std::endl;
    v.insert_at(10, 11);
    std::cout << v.back() << std::endl;
    assert(v.size() == 11);
    std::cout << v.back() << std::endl;
    assert(v.back() == 11);
    v.clear();
    v.push_back(13);
    std::cout << v.back() << std::endl;
    assert(v.front() == v.back());
    v.push_back(23);
    std::cout << v.back() << std::endl;
    assert(v.front() != v.back());
    assert(v.back()== 23);
    v.insert_at(1, 33);
    assert(v.back() == 23);
    v.push_back(44);
    assert(v.back() == 44);
    return 0;
}