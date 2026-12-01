// NAO MEXA NESTE ARQUIVO. ELE JA ESTA FINALIZADO.
#ifndef NODE_H
#define NODE_H
#include <iostream>

struct Node {
    int value;  // valor
    Node *anterior; // ponteiro para o node anterior
    Node *proximo; // ponteiro para o proximo node

    Node(const int &val, Node *anterior, Node *proximo) {
        value = val;
        this->anterior = anterior;
        this->proximo = proximo;
    }
};

#endif 