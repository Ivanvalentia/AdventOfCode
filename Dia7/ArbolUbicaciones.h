#ifndef ARBOLUBICACIONES_H
#define ARBOLUBICACIONES_H

#include <ostream>
#include <string>
#include <stdexcept>
#include "BSNode.h"

// Coordenadas de una ubicación.
struct Punto {
    long x, y;
};

// Elemento que guarda cada nodo.
struct Ubicacion {
    std::string nombre;   // nombre de la ubicación
    int tipo;             // 0 = absoluta, 1 = relativa, 2 = punto medio
    Punto p;              // tipo 0: coordenadas, tipo 1: desplazamiento
};

// Árbol de dependencias: la raíz es la ubicación buscada y los hijos de cada nodo son las ubicaciones que necesita.
class ArbolUbicaciones {

    private:
        BSNode<Ubicacion>* root;   // raíz del árbol

        // Calcula la posición del subárbol de raíz n.
        Punto resolver(BSNode<Ubicacion>* n) const {
            Punto res;
            Punto Coordenadas1, Coordenadas2;

            if (n == nullptr) {
                throw std::runtime_error("Nodo vacio");
            }

            if (n->elem.tipo == 0) {
                // Posición absoluta.
                return n->elem.p;
            }

            if (n->elem.tipo == 2) {
                // Punto medio.
                Coordenadas1 = resolver(n->left);
                Coordenadas2 = resolver(n->right);

                res.x = (Coordenadas1.x + Coordenadas2.x) / 2;
                res.y = (Coordenadas1.y + Coordenadas2.y) / 2;
                return res;

            } else {
                // Desplazamiento del origen.
                Coordenadas1 = n->elem.p;
                Coordenadas2 = resolver(n->left);

                res.x = Coordenadas1.x + Coordenadas2.x;
                res.y = Coordenadas1.y + Coordenadas2.y;
                return res;
            }
        }

        // Cuenta los nodos del subárbol de raíz n.
        int size(BSNode<Ubicacion>* n) const {
            if (n == nullptr) {
                return 0;                                       // subárbol vacío
            }
            return 1 + size(n->left) + size(n->right);
        }

        // Imprime el subárbol de raíz n.
        void imprimir(std::ostream& out, BSNode<Ubicacion>* n, int nivel) const {
            if (n != nullptr) {
                for (int i = 0; i < nivel; i++) {
                    out << "   ";
                }
                out << n->elem.nombre << std::endl;
                imprimir(out, n->left, nivel + 1);
                imprimir(out, n->right, nivel + 1);
            }
        }

        // Libera la memoria del subárbol de raíz n.
        void borrar(BSNode<Ubicacion>* n) {
            if (n != nullptr) {
                borrar(n->left);
                borrar(n->right);
                delete n;
            }
        }

    public:

        // Crea el árbol a partir de una raíz ya construida.
        ArbolUbicaciones(BSNode<Ubicacion>* raiz) {
            root = raiz;
        }

        // Destructor.
        ~ArbolUbicaciones() {
            borrar(root);
        }

        // Posición de la ubicación raíz.
        Punto resolver() const {
            return resolver(root);
        }

        // Número de nodos del árbol.
        int size() const {
            return size(root);
        }

        // Muestra la forma del árbol.
        void imprimir(std::ostream& out) const {
            imprimir(out, root, 0);
        }
};

#endif
