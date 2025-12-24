#ifndef __VECTOR_ARRAY_IFRN__
#define __VECTOR_ARRAY_IFRN__
class vector_array {
private:
    int *data;
    unsigned int size_, capacity_;

    void increase_capacity() {
        this->capacity_ = this->capacity_ * 2;
        int *new_data = new int[this->capacity_];
        for (int i = 0; i < this->size_; ++i) {
            new_data[i] = data[i];
        }
        delete[] this->data;
        this->data = new_data;
    }

public:
    vector_array() { // Construtor
        this->size_ = 0;
        this->capacity_ = 8;
        this->data = new int[this->capacity_];
    }

    ~vector_array() { // Destrutor
        delete[] this->data;
    }

    unsigned int size() { // Retorna a quantidade de elementos armazenados
        return this->size_;
    }

    unsigned int capacity() { // Retorna o espaço reservado para armazenar os elementos
        return this->capacity_;
    }

    int *get_data(){
        return this->data;
    }

    double percent_occupied() { // Retorna um valor entre 0.0 a 1.0 com o percentual da
        return (this->size_) / (this->capacity_);                      // memória usada.
    }

    bool insert_at(unsigned int index, int value) { // Insere elemento no índice index
        if (index < 0 || index > this->size_) { // Pode inserir após o último elemento
            return false;
        }

        if (this->size_ == this->capacity_) {
            increase_capacity();
        }

        int *new_data = new int[this->capacity_];

        for (int i = 0; i < index; i++) {
            new_data[i] = this->data[i];
        }

        new_data[index] = value;

        for (int i = index; i < this->size_; i++) {
            new_data[i + 1] = this->data[i];
        }

        delete[] this->data;
        this->data = new_data;
        this->size_++;

        return true;
    }

    bool remove_at(unsigned int index) { // Remove elemento do índice index
        if (index < 0 || index >= this->size_) {
            return false;
        }

        int *new_data = new int[this->capacity_];

        for (int i = 0; i < index; i++) {
            new_data[i] = this->data[i];
        }
        for (int i = index + 1; i < this->size_; i++) {
            new_data[i - 1] = this->data[i];
        }

        delete[] this->data;
        this->data = new_data;
        this->size_--;

        if((this->size_) * 4 <= this->capacity_){
            reduce_capacity();
        }

        return true;
    }

    bool is_empty() { // Retorna true se o vetor não contém elementos
        if (this->size_ == 0) {
            return true;
        }
        return false;
    }

    int get_at(unsigned int index) { // Retorna elemento no índice index,
        if (index < 0 or index >= this->size_) {
            return -1; // −1 se índice inválido
        }
        return this->data[index];
    }

    void clear() { // Remove todos os elementos, deixando o vetor no estado inicial
        this->size_ = 0;
        delete[] this->data;
        this->data = new int[this->capacity_];
    }

    void push_back(int value) { // Adiciona um elemento no ``final'' do vetor
        if (this->size_ == this->capacity_) {
            increase_capacity();
        }
        this->data[this->size_++] = value;
    }

    void push_front(int value) { // Adiciona um elemento no ``início'' do vetor
        if (this->size_ == this->capacity_) {
            increase_capacity();
        }

        int *new_data = new int[this->capacity_];
        new_data[0] = value;

        for (int i = 0; i < this->size_; ++i) {
            new_data[i + 1] = data[i];
        }

        delete[] this->data;
        this->data = new_data;
        this->size_++;
    }

    bool pop_back() { // Remove um elemento do ``final'' do vetor
        if (this->size_ == 0) {
            return false;
        }
        this->size_--;

        if((this->size_) * 4 <= this->capacity_){
            reduce_capacity();
        }

        return true;
    }

    bool pop_front() { // Remove um elemento do ``início'' do vetor
        if (this->size_ == 0) {
            return false;
        }

        int *new_data = new int[this->capacity_];
        for (int i = 1; i < this->size_; ++i) {
            new_data[i - 1] = data[i];
        }

        delete[] this->data;
        this->data = new_data;
        this->size_--;

        if((this->size_) * 4 <= this->capacity_){
            reduce_capacity();
        }
        
        return true;
    }

    int back() { // Retorna o elemento do ``final'' do vetor
        if (this->size_ == 0) {
            return -1;
        }
        return this->data[this->size_ - 1];
    }

    int front() { // Retorna o elemento do ``início'' do vetor
        return this->data[0];
    }

    bool remove(int value) { // Remove value do vetor caso esteja presente
        for (int i = 0; i < this->size_; ++i) {
            if (value == this->data[i]) {
                return remove_at(i);
            }
        }
        return false;
    }

    int find(int value) { // Retorna o índice de value, −1 caso value não esteja presente
        for (int i = 0; i < this->size_; ++i) {
            if (value == this->data[i]) {
                return i;
            }
        }
        return -1;
    }

    int count(int value) { // Retorna quantas vezes value occorre no vetor
        int count_ = 0;
        for (int i = 0; i < this->size_; ++i) {
            if (value == this->data[i]) {
                count_++;
            }
        }
        return count_; // Retorna 0 se value não estiver presente
    }

    int sum() { // Retorna a soma dos elementos do vetor
        if (this->size_ == 0) {
            return 0; // Retorna 0 se o vetor estiver vazio
        }
        int sum_ = 0;
        for (int i = 0; i < this->size_; ++i) {
            sum_ += this->data[i];
        }
        return sum_;
    }

    void reduce_capacity(){ // redução do espaço de memória (capacidade) quando o uso da memória for menor do que um quarto (1/4) da capacidade.
        if((this->capacity_) / 2 < 8){
            return;
        }
        
        this->capacity_ /= 2;
        int *new_data = new int[this->capacity_];
        for (int i=0 ; i<this->size_ ; ++i){
            new_data[i] = this->data[i];
        }
        delete[] this->data;
        this->data = new_data;
    }

    bool remove_all(int x){
        if (this->size_ == 0) {
            return false;
        }

        bool isRemoved = false;
        int *new_data = new int[this->capacity_];
        int count = 0;
        
        for (int i = 0; i < this->size_; ++i) {
            if (x == this->data[i]) {
                isRemoved = true;
                count++;
                continue;
            }
            new_data[i - count] = data[i];
        }
        delete[] this->data;
        this->data = new_data;
        this->size_ -= count;
        
        if((this->size_) * 4 <= this->capacity_){
            reduce_capacity();
        }

        return isRemoved;
    }

    bool remove_range(int a, int b){
        if (this->size_ == 0 || a > b || b >= this->size_) {
            return false;
        }

        int *new_data = new int[this->capacity_];
        unsigned int new_size = 0;

        for (int i = 0; i < a + 1; i++) {
            new_data[new_size++] = this->data[i];
        }
        for (int i = b; i < this->size_; i++) {
            new_data[new_size++] = this->data[i];
        }
        
        delete[] this->data;
        this->data = new_data;
        this->size_ = new_size;
        
        if((this->size_) * 4 <= this->capacity_){
            reduce_capacity();
        }

        return true;
    }

    void add_another_vector(vector_array &another_v){
        int *another_data = another_v.get_data();
        unsigned int new_size = this->size_ + another_v.size();

        while (new_size >= this->capacity_) {
            increase_capacity();
        }
        
        int *new_data = new int[this->capacity_];
        
        for (int i = 0; i < this->size_; ++i){
            new_data[i] = this->data[i];
        }
        int iter = 0;
        for (int i = this->size_; i < new_size; ++i){
            new_data[i] = another_data[iter++];
        }
    
        delete[] this->data;
        this->data = new_data;
        this->size_ = new_size;
    }
};
#endif // __VECTOR_LIST_IFRN__