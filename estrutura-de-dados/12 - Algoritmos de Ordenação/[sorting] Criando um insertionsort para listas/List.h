// Lista duplamente encadeada circular com node sentinela
#ifndef LIST_H
#define LIST_H
#include "Node.h"

class List {
private:
    Node *m_head {nullptr}; // ponteiro para o node sentinela
    int m_size {0}; // numero de elementos na lista atualmente

public:
    // Construtor default: cria uma lista vazia, ou sejaaa, 
    // com o ponteiro m_head apontando para o node sentinela
    List() { // O(1)
        m_head = new Node(0, nullptr, nullptr);
        m_head->anterior = m_head->proximo = m_head;
    }

    // insere um elemento no final da lista
    void push_back(const int& val) { // O(1)
        Node *aux = new Node(val, m_head->anterior, m_head);
        aux->anterior->proximo = aux;
        m_head->anterior = aux;
        m_size++;
    }

    // retorna o numero de elementos na lista
    int size() const { // O(1)
        return m_size;
    }

    // retorna true se e somente se lista eh vazia
    bool empty() const { // O(1)
        return m_size == 0;
    }

    // deixa a lista vazia novamente, liberando memoria
    void clear() { // O(n)
        Node *aux = m_head->anterior;
        while(aux != m_head) {
            Node *temp = aux;
            aux = aux->anterior;
            delete temp;
        }
        m_head->anterior = m_head->proximo = m_head;
        m_size = 0;
    }

    // Destrutor
    ~List() { // O(n)
        clear();
        delete m_head;
    }

    // iterador para a lista
    class iterator {
    private:
        Node *pointer {nullptr};
    public:
        iterator(Node *ptr) {
            pointer = ptr;
        }
        iterator& operator++() {
            pointer = pointer->proximo;
            return *this;
        }
        bool operator!=(const iterator& it) {
            return this->pointer != it.pointer;
        }
        int& operator*() {
            return pointer->value;
        }
    };

    // retorna um iterador para o primeiro elemento da lista
    iterator begin() {
        return iterator(m_head->proximo);
    }

    // retorna um iterador para uma posicao apos o ultimo elemento
    iterator end() {
        return iterator(m_head);
    }

    /**
     * Funcao que ordena os elementos da lista em ordem crescente.
     * Esta funcao ordena a lista usando o algoritmo insertionsort.
     * Para implementar esta funcao, voce deve satisfazer as 
     * seguintes restricoes:
     * 1 - Nao eh permitido usar arrays ou outras estruturas de
     *     dados auxiliares, inclusive, nao eh permitido instanciar
     *     nodes adicionais. Voce pode declarar variaveis ponteiro
     *     auxiliares para te ajudar.
     * 2 - Seu algoritmo deve ter complexidade de pior caso O(n^2), 
     *     assim como a versao original dele para vetores.
     * 3 - Nao eh permitido usar funcoes auxiliares. 
     *     Da para fazer tudo dentro da funcao insertionsort.
     * Dica: Note que você precisara caminhar pela lista. Voce nao
     * precisa de iterador para caminhar pela lista, pois ja esta
     * dentro da classe. Para caminhar pela lista use ponteiros, igual
     * fizemos em sala. 
     */
    void insertionsort() {
        Node* ino = m_head;
        Node* voltano = m_head;
        for (int i = 0; i < m_size; i++){
            ino = ino->proximo;
            int temp = ino->value;
            voltano = ino->anterior;
            while (voltano != m_head && temp < voltano->value){
                voltano->proximo->value = voltano->value;
                voltano = voltano->anterior;
            }
            
            voltano->proximo->value = temp;
        }
    }
};

#endif