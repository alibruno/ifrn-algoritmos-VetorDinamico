#include <iostream>
#include <cassert>
#include "vector-array.hpp"

int main(){
    /* 
        Nesse arquivo, foi construido testes para validar as novas funcionalidades implementadas, sendo:
            1. Redução de memória
            2. Remoção de todas as ocorrências de um mesmo valor
            3. Remoção de todos os elementos em uma faixa
            4. Inserção de um vetor no final de outro vetor.
    */

    // Implementações para a classe vector-array.

    // 1. Redução de memória -> reduce_capacity()
    vector_array v;

    for (int i = 0; i < 100; i++) {
        v.push_back(i);
    }
    assert(v.capacity() == 128);
    for (int i = 0; i < 68; i++) {
        v.pop_back();
    }
    /* 
        O array antes da segunda iteração estava com 100 elementos, agora está com 32.
        A condição para diminuição do tamanho se tornará verdadeira após a execução do último pop_back():
            32*4 <= 128 (capacidade atual);
        A capacidade deverá ser reduzida pela metade (64).
    */
    assert(v.capacity() == 64);
    
    for (int i = 0; i < 24; i++) {
        v.pop_back();
    }
    assert(v.capacity() == 16);
    assert(v.size() == 8);
    
    for (int i = 0; i < 4; i++) {
        v.pop_back();
    }    
    assert(v.capacity() == 8);
    assert(v.size() == 4);
    
    for (int i = 0; i < 4; i++) {
        v.pop_back();
    }
    assert(v.capacity() == 8);
    assert(v.size() == 0);

    v.clear();

    // 2. Remoção de todas as ocorrências de um mesmo valor
    for (int i = 0; i < 5; i++) {
        v.push_back(i);
    }
    v.push_back(0);
    for (int i = 5; i < 10; i++) {
        v.push_back(i);
    }
    v.push_front(0);

    assert(v.size() == 12);
    assert(v.remove_all(0));
    assert(v.size() == 9);
    
    assert(!v.remove_all(0));
    assert(!v.remove_all(25));

    v.clear();

    // 3. Remoção de todos os elementos em uma faixa
    for (int i = 0; i < 5; i++) {
        v.push_back(i + 1);
    }
    assert(v.size() == 5);
    assert(!v.remove_range(3,1));
    assert(!v.remove_range(5,8));
    assert(v.remove_range(1,3));
    assert(v.size() == 4);

    v.clear();
    assert(!v.remove_range(2,4));

    for (int i = 0; i < 10; i++) {
        v.push_back(i + 1);
    }       
    assert(v.size() == 10);
    assert(v.remove_range(1,8));
    assert(v.size() == 4);

    v.clear();

    // 4. Inserção de um vetor no final de outro vetor.
    vector_array another_v;
    for (int i = 0; i < 10; i++) {
        v.push_back(i);
    }

    for (int i = 10; i < 20; i++) {
        another_v.push_back(i);
    }
    assert(v.capacity() == 16);
    assert(another_v.capacity() == 16);
    
    v.add_another_vector(another_v);
    
    assert(v.capacity() == 32);
    assert(v.size() == 20);
    for (int i = 0; i < 20; i++) {
        assert(v.get_at(i) == i);
    }

    return 0;
}