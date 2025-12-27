#ifndef __VECTOR_LINKED_IFRN__
#define __VECTOR_LINKED_IFRN__
#include <iostream>
class vector_linked {
private:
    struct int_node {
        int value;
        int_node *next, *prev;
    };
    int_node *head, *tail;
    unsigned int size_;

public:
    vector_linked() {
        this->head = nullptr;
        this->tail = nullptr;
        this->size_ = 0;
    }

    ~vector_linked() {
        int_node *current = this->head;
        while (current != nullptr) {
            int_node *to_remove = current;
            current = current->next;
            delete to_remove;
        }
    }

    unsigned int size() { // Retorna a quantidade de elementos armazenados
        return this->size_;
    }

    unsigned int capacity() { // Retorna o espaço reservado para armazenar os elementos
        return this->size_;
    }

    int_node *get_head(){
        return this->head;
    }

    double percent_occupied() {               // Retorna um valor entre 0.0 a 1.0
        return 1.0; // com o percentual da memória usada.
    }

    bool insert_at(unsigned int index, int value) { // Insere elemento no índice index
        if (this->head == nullptr || index > this->size_) { // Pode inserir após o último elemento
            return false;
        }

        int_node *current = this->head;
        if (index == this->size_) {
            current = this->tail;
        }
        else {
            for (int i = 0; i < index; ++i) {
                current = current->next;
            }
        }

        int_node *new_node = new int_node;

        new_node->value = value;
        if (index == this->size_) {
            new_node->prev = current;
            new_node->next = nullptr;
            current->next = new_node;
            this->tail = new_node;
        }
        else if (index == 0) {
            new_node->prev = nullptr;
            new_node->next = current;
            current->prev = new_node;
            this->head = new_node;
        }
        else {
            new_node->prev = current->prev;
            new_node->next = current;
            current->prev->next = new_node;
            current->prev = new_node;
        }
        this->size_++;
        return true;
    }

    bool remove_at(unsigned int index) { // Remove elemento do índice index
        if (this->head == nullptr || index >= this->size_) {
            return false;
        }

        int_node *current = this->head;
        for (int i = 0; i < index; ++i) {
            current = current->next;
        }

        current->prev->next = current->next;
        current->next->prev = current->prev;
        delete current;
        this->size_--;
        return true;
    }

    bool is_empty() { // Retorna true se o vetor não contém elementos
        if (this->size_ == 0) {
            return true;
        }
        return false;
    }

    int get_at(unsigned int index) { // Retorna elemento no índice index,
        if (this->head == nullptr || index >= this->size_) {
            return -1; // −1 se índice inválido
        }
        int_node *current = this->head;
        for (int i = 0; i < index; ++i) {
            current = current->next;
        }
        return current->value;
    }

    void clear() { // Remove todos os elementos, deixando o vetor no estado inicial
        // Destrutor
        int_node *current = this->head;
        while (current != nullptr) {
            int_node *to_remove = current;
            current = current->next;
            delete to_remove;
        }
        // Construtor
        this->head = nullptr;
        this->tail = nullptr;
        this->size_ = 0;
    }

    void push_back(int value) { // Adiciona um elemento no ``final'' do vetor
        int_node *new_node = new int_node;
        new_node->value = value;
        new_node->next = nullptr;
        new_node->prev = this->tail;
        if (this->head == nullptr) {
            this->head = new_node;
        }
        else {
            this->tail->next = new_node;
        }
        this->tail = new_node;
        this->size_++;
    }

    void push_front(int value) { // Adiciona um elemento no ``início'' do vetor
        int_node *new_node = new int_node;
        new_node->value = value;
        new_node->next = this->head;
        new_node->prev = nullptr;
        if (this->head == nullptr) {
            this->tail = new_node;
        }
        else {
            this->head->prev = new_node;
        }
        this->head = new_node;
        this->size_++;
    }

    bool pop_back() { // Remove um elemento do ``final'' do vetor
        if (this->tail == nullptr) {
            return false;
        }
        if (this->head == this->tail) {
            delete this->tail;
            this->head = nullptr;
            this->tail = nullptr;
        }
        else {
            int_node *prev_tail = this->tail->prev;
            prev_tail->next = nullptr;
            delete this->tail;
            this->tail = prev_tail;
        }
        this->size_--;
        return true;
    }

    bool pop_front() { // Remove um elemento do ``início'' do vetor
        if (this->head == nullptr) {
            return false;
        }
        if (this->head == this->tail) {
            delete this->tail;
            this->head = nullptr;
            this->tail = nullptr;
        }
        else {
            int_node *second_node = this->head->next;
            second_node->prev = nullptr;
            delete this->head;
            this->head = second_node;
        }
        this->size_--;
        return true;
    }

    int back() { // Retorna o elemento do ``final'' do vetor
        if (this->tail == nullptr) {
            return -1;
        }
        return this->tail->value;
    }

    int front() { // Retorna o elemento do ``início'' do vetor
        if (this->head == nullptr) {
            return -1;
        }
        return this->head->value;
    }

    bool remove(int value) { // Remove value do vetor caso esteja presente
        if (this->head == nullptr) {
            return false;
        }
        int_node *current = this->head;
        for (int i = 0; i < this->size_; ++i) {
            if (current->value == value) {
                current->prev->next = current->next;
                current->next->prev = current->prev;
                delete current;
                this->size_--;
                return true;
            }
            current = current->next;
        }
        return false;
    }

    int find(int value) { // Retorna o índice de value, −1 caso value não esteja presente
        int_node *current = this->head;
        for (int i = 0; i < this->size_; ++i) {
            if (current->value == value) {
                return i;
            }
            current = current->next;
        }
        return -1;
    }

    int count(int value) { // Retorna quantas vezes value occorre no vetor
        int sum = 0;
        int_node *current = this->head;
        for (int i = 0; i < this->size_; ++i) {
            if (current->value == value) {
                sum++;
            }
            current = current->next;
        }
        return sum;
    }

    int sum() { // Retorna a soma dos elementos do vetor
        int sum = 0;
        int_node *current = this->head;
        for (int i = 0; i < this->size_; ++i) {
            sum += current->value;
            current = current->next;
        }
        return sum;
    }
    
    bool remove_all(int x){
        if (this->head == nullptr) {
            return false;
        }
        int count = 0;
        int_node *current = this->head;
        int_node *current_next_pointer = current->next;
        for (int i = 0; i < this->size_ - 1; ++i) {
            if (current->value == x) {
                current_next_pointer = current->next;
                current->prev->next = current_next_pointer;
                current->next->prev = current->prev;
                delete current;
                current = current_next_pointer->prev;
                count++;
                continue;
                std::cout << count << std::endl;
            }
            current = current->next;
            current_next_pointer = current->next;
        }
        this->size_ -= count;
        return count != 0;
    }

    bool remove_range(int a, int b){
        if (this->size_ == 0 || a > b || b >= this->size_) {
            return false;
        }

        int count = 0;
        int_node *current = this->head;

        for (int i = 0; i < this->size_; ++i) {
            if (current == nullptr){
                break;
            }
            if (i > a && i < b) {
                int_node *current_next_pointer = current->next;

                current->prev->next = current_next_pointer;
                current->next->prev = current->prev;
                delete current;

                current = current_next_pointer;
                count++;
                continue;
            }
            current = current->next;
        }
        this->size_ -= count;
        return count != 0;
    }

    void add_another_vector(vector_linked &another_v){
        unsigned int size_another= another_v.size();
        int_node *this_current = this->tail;
        int_node *obj_current = another_v.get_head();

        for (int i = 0; i < size_another; ++i) {
            this_current->next = obj_current;
            obj_current->prev = this_current;
            obj_current->next = nullptr;
            this_current = obj_current;
            obj_current = obj_current->next;
        }
        
    }
};
#endif // __VECTOR_LINKED_IFRN__