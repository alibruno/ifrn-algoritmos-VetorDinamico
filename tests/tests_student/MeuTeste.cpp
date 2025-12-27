#include <iostream>
#include <cassert>
#include "vector-array.hpp"
#include "vector-linked.hpp"

int main(){
    /* 
        Nesse arquivo, foi construido testes para validar as novas funcionalidades implementadas, sendo:
            1. Redução de memória
            2. Remoção de todas as ocorrências de um mesmo valor
            3. Remoção de todos os elementos em uma faixa
            4. Inserção de um vetor no final de outro vetor.
    */

    // Implementações para a classe vector-array.
    vector_array va;

    // 1. Redução de memória -> reduce_capacity()

    for (int i = 0; i < 100; i++) {
        va.push_back(i);
    }
    assert(va.capacity() == 128);
    for (int i = 0; i < 68; i++) {
        va.pop_back();
    }
    /* 
        O array antes da segunda iteração estava com 100 elementos, agora está com 32.
        A condição para diminuição do tamanho se tornará verdadeira após a execução do último pop_back():
            32*4 <= 128 (capacidade atual);
        A capacidade deverá ser reduzida pela metade (64).
    */
    assert(va.capacity() == 64);
    
    for (int i = 0; i < 24; i++) {
        va.pop_back();
    }
    assert(va.capacity() == 16);
    assert(va.size() == 8);
    
    for (int i = 0; i < 4; i++) {
        va.pop_back();
    }    
    assert(va.capacity() == 8);
    assert(va.size() == 4);
    
    for (int i = 0; i < 4; i++) {
        va.pop_back();
    }
    assert(va.capacity() == 8);
    assert(va.size() == 0);

    va.clear();

    // 2. Remoção de todas as ocorrências de um mesmo valor
    for (int i = 0; i < 5; i++) {
        va.push_back(i);
    }
    va.push_back(0);
    for (int i = 5; i < 10; i++) {
        va.push_back(i);
    }
    va.push_front(0);

    assert(va.size() == 12);
    assert(va.remove_all(0));
    assert(va.size() == 9);
    
    assert(!va.remove_all(0));
    assert(!va.remove_all(25));

    va.clear();

    // 3. Remoção de todos os elementos em uma faixa
    for (int i = 0; i < 5; i++) {
        va.push_back(i + 1);
    }
    assert(va.size() == 5);
    assert(!va.remove_range(3,1));
    assert(!va.remove_range(5,8));
    assert(va.remove_range(1,3));
    assert(va.size() == 4);

    va.clear();
    assert(!va.remove_range(2,4));

    for (int i = 0; i < 10; i++) {
        va.push_back(i + 1);
    }       
    assert(va.size() == 10);
    assert(va.remove_range(1,8));
    assert(va.size() == 4);

    va.clear();

    // 4. Inserção de um vetor no final de outro vetor.
    vector_array another_v;
    for (int i = 0; i < 10; i++) {
        va.push_back(i);
    }

    for (int i = 10; i < 20; i++) {
        another_v.push_back(i);
    }
    assert(va.capacity() == 16);
    assert(another_v.capacity() == 16);
    
    va.add_another_vector(another_v);
    
    assert(va.capacity() == 32);
    assert(va.size() == 20);
    for (int i = 0; i < 20; i++) {
        assert(va.get_at(i) == i);
    }

    va.clear();
    another_v.clear();
    
    // Implementações para a classe vector-linked.
    vector_linked vl;
    
    // 1. Redução de memória -> reduce_capacity()
    //      Não é necessário implementar.
    // 2. Remoção de todas as ocorrências de um mesmo valor
    /*
    for (int i = 0; i < 5; i++) {
        vl.push_back(i);
    }
    vl.push_back(0);
    for (int i = 5; i < 10; i++) {
        vl.push_back(i);
    }
    vl.push_front(0);
    assert(vl.size() == 12);
    assert(vl.remove_all(0));
    assert(vl.size() == 9);
    
    
    assert(!vl.remove_all(0));
    std::cout << 2 << std::endl;
    assert(!vl.remove_all(25));
    std::cout << 3 << std::endl;

    vl.clear();
    */
    // 3. Remoção de todos os elementos em uma faixa
    for (int i = 0; i < 5; i++) {
        vl.push_back(i + 1);
    }
    assert(vl.size() == 5);
    assert(!vl.remove_range(3,1));
    assert(!vl.remove_range(5,8));
    assert(vl.remove_range(1,3));
    assert(vl.size() == 4);

    vl.clear();
    assert(!vl.remove_range(2,4));

    for (int i = 0; i < 10; i++) {
        vl.push_back(i + 1);
    }       
    assert(vl.size() == 10);
    assert(vl.remove_range(1,8));
    assert(vl.size() == 4);

    vl.clear();

    // 4. Inserção de um vetor no final de outro vetor.
    /*
    vector_linked another_vl;
    for (int i = 0; i < 10; i++) {
        vl.push_back(i);
    }

    for (int i = 10; i < 20; i++) {
        another_vl.push_back(i);
    }
    
    vl.add_another_vector(another_vl);
    
    assert(vl.size() == 20);
    for (int i = 0; i < 20; i++) {
        assert(vl.get_at(i) == i);
    }

    vl.clear();
    another_vl.clear();
    */
   
    return 0;
}