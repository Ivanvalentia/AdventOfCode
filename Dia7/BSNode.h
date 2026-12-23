#ifndef BSNODE_H
#define BSNODE_H

// Nodo de un árbol binario: guarda un elemento y un puntero a cada hijo.

template <typename T>

class BSNode {
    public:
        T elem;              // elemento almacenado en el nodo
        BSNode<T>* left;     // izquierdo
        BSNode<T>* right;    // derecho

        BSNode(T elem, BSNode<T>* left = nullptr, BSNode<T>* right = nullptr) {
            this->elem = elem;
            this->left = left;
            this->right = right;
        }
};

#endif
