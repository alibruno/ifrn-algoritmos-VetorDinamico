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
    return 0;
}