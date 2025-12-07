#ifndef __VECTOR_LINKED_IFRN__
#define __VECTOR_LINKED_IFRN__
class vector_linked {
private:
    struct int_node {
        int value;
        int_node *next, *prev;
    };
    int_node *head, *tail;
    unsigned int size_, capacity_;

public:
    vector_linked() {
        this->head = nullptr;
        this->tail = nullptr;
        this->size_ = 0;
        this->capacity_ = 0;
    }
    ~vector_linked() {
    }
    unsigned int size() { // Retorna a quantidade de elementos armazenados
        return this->size_;
    }
    unsigned int capacity() { // Retorna o espaço
        return this->capacity_;
    } // reservado para armazenar os elementos
    double percent_occupied() { // Retorna um valor entre 0.0 a 1.0
        return 0;               // com o percentual da memória usada.
    }
    bool insert_at(unsigned int index, int value) { // Insere elemento no índice index
        return false;
    }
    bool remove_at(unsigned int index) { // Remove elemento do índice index
        return false;
    }
    bool is_empty() { // Retorna true se o vetor não contém elementos
        if(this->size_ == 0){
            return true;
        }
        return false;
    }
    int get_at(unsigned int index) { // Retorna elemento no índice index,
        return -1;                   // −1 se índice inválido
    }
    void clear() { // Remove todos os elementos, deixando o vetor no estado inicial
    }
    void push_back(int value) { // Adiciona um elemento no ``final'' do vetor
        int_node *new_node = new int_node;
        new_node->value = value;
        new_node->next = nullptr;
        new_node->prev = this->tail;
        if (this->head == nullptr){
            this->head = new_node;
        }else {
            this->tail->next = new_node;
        }
        this->tail = new_node;
        this->size_++;
        this->capacity_++;
    }
    void push_front(int value) { // Adiciona um elemento no ``início'' do vetor
        int_node *new_node = new int_node;
        new_node->value = value;
        new_node->next = this->head;
        new_node->prev = nullptr;
        if (this->head == nullptr){
            this->tail = new_node;
        }else {
            this->head->prev = new_node;
        }
        this->head = new_node;
        this->size_++;
        this->capacity_++;
    }
    bool pop_back() { // Remove um elemento do ``final'' do vetor
        if(this->tail == nullptr){
            return false;
        }
        if(this->head == this->tail){
            delete this->tail;
            this->head = nullptr;
            this->tail = nullptr;
        }else {
            int_node *prev_tail = this->tail->prev;
            prev_tail->next = nullptr;
            delete this->tail;
            this->tail = prev_tail;
        }
        this->size_--;
        return true;
    }
    bool pop_front() { // Remove um elemento do ``início'' do vetor
        if(this->head == nullptr){
            return false;
        }
        if(this->head == this->tail){
            delete this->tail;
            this->head = nullptr;
            this->tail = nullptr;
        }else {
            int_node *second_node = this->head->next;
            second_node->prev = nullptr;
            delete this->head;
            this->head = second_node;
        }
        this->size_--;
        return true;
    }
    int back() { // Retorna o elemento do ``final'' do vetor
        return -1;
    }
    int front() { // Retorna o elemento do ``início'' do vetor
        return -1;
    }
    bool remove(int value) { // Remove value do vetor caso esteja presente
        return false;
    }
    int find(int value) { // Retorna o índice de value, −1 caso value não esteja presente
        return -1;
    }
    int count(int value) { // Retorna quantas vezes value occorre no vetor
        return 0;
    }
    int sum() { // Retorna a soma dos elementos do vetor
        return 0;
    }
};
#endif // __VECTOR_LINKED_IFRN__