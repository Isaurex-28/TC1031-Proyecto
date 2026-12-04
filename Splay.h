/*
 * Proyecto TC1031 - clases Node y SplayTree
 * Isauro Alejandro Garza Elizondo - A01715088
 *
 * Se define la estructura de datos SplayTree junto con su clase Node,
 * la cual almacenara los corrales dentro de cada area y reorganizara
 * los nodos accedidos recientemente hacia la raiz mediante rotaciones
 */

#ifndef SplayTree_H_
#define SplayTree_H_

#include <string>
#include <sstream>
#include <iostream>
#include <vector>

template <class T> class SplayTree;

// Node actua como cada nodo dentro del árbol Splay
template <class T>
class Node {
private:
    T value; // Valor almacenado en el nodo
    Node *left, *right, *parent; // Apuntadores a hijos y padre

    Node<T>* succesor();
    Node<T>* rot_right(Node<T>*);
    Node<T>* rot_left(Node<T>*);

public:
    Node(T);
    Node(T, Node<T>*, Node<T>*, Node<T>*);
    Node<T>* add(T);
    Node<T>* find(T);
    Node<T>* remove(T);
    void removeChilds();
    void inorder(std::stringstream&) const;
    void toVector(std::vector<T>&) const;
    Node<T>* splay(Node<T>*, Node<T>*);

    friend class SplayTree<T>;
};

// Constructor con valor
template <class T>
Node<T>::Node(T val) : value(val), left(0), right(0), parent(0) {}

// Constructor con valor y apuntadores
template <class T>
Node<T>::Node(T val, Node<T> *le, Node<T> *ri, Node<T> *p)
    : value(val), left(le), right(ri), parent(p) {}

/**
 * add inserta un nuevo nodo como un BST y regresa el apuntador al 
 * nodo agregado
 *
 * @param T valor a insertar en el árbol
 * @return Node<T>* apuntador al nodo insertado
 */
template <class T>
Node<T>* Node<T>::add(T val) {
    if (val < value) {
        if (left != 0) {
            return left->add(val);
        } else {
            left = new Node<T>(val, 0, 0, this);
            return left;
        }
    } else if (val > value) {
        if (right != 0) {
            return right->add(val);
        } else {
            right = new Node<T>(val, 0, 0, this);
            return right;
        }
    } else {
        value = val; // Si el valor ya existe regresa el nodo
        return this;
    }
}

/**
 * find busca un valor en el subárbol y regresa el nodo encontrado
 * o el ultimo nodo visitado 
 *
 * @param T valor a buscar
 * @return Node<T>* apuntador al nodo encontrado o al ultimo visitado
 */
template <class T>
Node<T>* Node<T>::find(T val) {
    if (val == value) {
        return this;
    } else if (val < value) {
        if (left != 0) {
            return left->find(val);
        }
        return this;
    } else {
        if (right != 0) {
            return right->find(val);
        }
        return this;
    }
}

/**
 * succesor encuentra y desvincula el nodo sucesor inorden (el menor
 * del lado derecho) para reemplazar un nodo eliminado
 *
 * @param
 * @return Node<T>* apuntador al nodo sucesor
 */
template <class T>
Node<T>* Node<T>::succesor() {
    Node<T> *ri = right;

    // Si el derecho no tiene izquierdo, ese mismo es el sucesor
    if (right->left == 0) {
        right = right->right;
        if (right != 0) {
            right->parent = this;
        }
        ri->right = 0;
        ri->parent = 0;
        return ri;
    }

    // Busca el nodo más izquierdo del derecho
    Node<T> *p = right;
    Node<T> *child = right->left;
    while (child->left != 0) {
        p = child;
        child = child->left;
    }
    p->left = child->right;
    if (p->left != 0) {
        p->left->parent = p;
    }
    child->right = 0;
    child->parent = 0;
    return child;
}

/**
 * remove busca y elimina el nodo que contiene el valor ingresado,
 * reacomoda a sus hijos y regresa el nodo padre para hacer splay
 *
 * @param T valor del nodo a eliminar
 * @return Node<T>* apuntador al nodo padre 
 */
template <class T>
Node<T>* Node<T>::remove(T val) {
    if (val < value) {
        if (left != 0) {
            if (left->value == val) {
                Node<T> *old = left;
                if (old->right != 0) {
                    Node<T> *succ = old->succesor();
                    succ->left = old->left;
                    succ->right = old->right;
                    succ->parent = this;
                    if (succ->left != 0) succ->left->parent = succ;
                    if (succ->right != 0) succ->right->parent = succ;
                    left = succ;
                } else {
                    left = old->left;
                    if (left != 0) left->parent = this;
                }
                delete old;
                return this;
            } else {
                return left->remove(val);
            }
        }
        return this;
    } else {
        if (right != 0) {
            if (right->value == val) {
                Node<T> *old = right;
                if (old->right != 0) {
                    Node<T> *succ = old->succesor();
                    succ->left = old->left;
                    succ->right = old->right;
                    succ->parent = this;
                    if (succ->left != 0) succ->left->parent = succ;
                    if (succ->right != 0) succ->right->parent = succ;
                    right = succ;
                } else {
                    right = old->left;
                    if (right != 0) right->parent = this;
                }
                delete old;
                return this;
            } else {
                return right->remove(val);
            }
        }
        return this;
    }
}

/**
 * removeChilds borra recursivamente todos los hijos de un nodo
 *
 * @param
 * @return
 */
template <class T>
void Node<T>::removeChilds() {
    if (left != 0) {
        left->removeChilds();
        delete left;
        left = 0;
    }
    if (right != 0) {
        right->removeChilds();
        delete right;
        right = 0;
    }
}

/**
 * rot_right realiza una rotacion simple hacia la derecha sobre el nodo x
 * actualizando los apuntadores de hijos y padres
 *
 * @param Node<T>* nodo pivote sobre el cual se rota
 * @return Node<T>* nueva raiz del subárbol rotado
 */
template <class T>
Node<T>* Node<T>::rot_right(Node<T>* x) {
    Node<T> *y = x->left;
    x->left = y->right;
    if (y->right)
        y->right->parent = x;
    y->right = x;
    y->parent = x->parent;
    x->parent = y;
    if (y->parent) {
        if (y->parent->left && y->parent->left->value == x->value)
            y->parent->left = y;
        else
            y->parent->right = y;
    }
    return y;
}

/**
 * rot_left realiza una rotacion simple hacia la izquierda sobre el nodo x
 * actualizando los apuntadores de hijos y padres
 *
 * @param Node<T>* nodo pivote sobre el cual se rota
 * @return Node<T>* nueva raiz del subárbol rotado
 */
template <class T>
Node<T>* Node<T>::rot_left(Node<T>* x) {
    Node<T> *y = x->right;
    x->right = y->left;
    if (y->left)
        y->left->parent = x;
    y->left = x;
    y->parent = x->parent;
    x->parent = y;
    if (y->parent) {
        if (y->parent->left && y->parent->left->value == x->value)
            y->parent->left = y;
        else
            y->parent->right = y;
    }
    return y;
}

/**
 * splay sube el nodo x hasta la raiz del árbol aplicando rotaciones
 * segun su posicion respecto a su padre y abuelo
 *
 * @param Node<T>* raiz actual del árbol
 * @param Node<T>* nodo que se debe ser la raiz
 * @return Node<T>* nueva raiz del árbol
 */
template <class T>
Node<T>* Node<T>::splay(Node<T>* root, Node<T>* x) {
    while (x != 0 && x->parent != 0) {

        // Si el padre es la raiz
        if (x->parent->value == root->value) {
            if (x->parent->left && x->parent->left->value == x->value) {
                rot_right(x->parent);
            } else {
                rot_left(x->parent);
            }
        } else {
            Node<T>* p = x->parent; // Nodo padre
            Node<T>* g = p->parent; // Nodo abuelo

            if (p->left && g->left &&
                x->value == p->left->value && p->value == g->left->value) {
                rot_right(g);
                rot_right(p);
            } 

            else if (p->right && g->right &&
                x->value == p->right->value && p->value == g->right->value) {
                rot_left(g);
                rot_left(p);
            } 

            else if (p->left && g->right &&
                x->value == p->left->value && p->value == g->right->value) {
                rot_right(p);
                rot_left(g);
            } 

            else {
                rot_left(p);
                rot_right(g);
            }
        }
    }
    return x;
}

/**
 * inorder recorre el subárbol en orden y almacena la informacion de 
 * cada elemento en un stringstream
 *
 * @param std::stringstream& flujo donde se guarda la informacion
 * @return
 */
template <class T>
void Node<T>::inorder(std::stringstream &aux) const {
    if (left != 0) {
        left->inorder(aux);
    }
    aux << value.getInfo();
    if (right != 0) {
        right->inorder(aux);
    }
}

/**
 * toVector recorre el subárbol en orden y agrega cada elemento a
 * un vector que pasa como parámetro
 *
 * @param std::vector<T>& vector donde se almacenan los elementos
 * @return
 */
template <class T>
void Node<T>::toVector(std::vector<T> &out) const {
    if (left != 0) left->toVector(out);
    out.push_back(value);
    if (right != 0) right->toVector(out);
}

// SplayTree es la clase principal que administra la raiz y 
// operaciones del árbol
template <class T>
class SplayTree {
private:
    Node<T> *root; // Apuntador a la raíz del árbol

    /**
     * copyNodes copia todos los nodos de un árbol manteniendo sus 
     * enlaces padre e hijos
     *
     * @param Node<T>* nodo actual a copiar
     * @param Node<T>* apuntador al nodo padre en el nuevo árbol
     * @return Node<T>* apuntador al nodo copiado
     */
    Node<T>* copyNodes(Node<T>* src, Node<T>* parent) {
        if (src == 0) return 0;
        Node<T>* n = new Node<T>(src->value, 0, 0, parent);
        n->left = copyNodes(src->left, n);
        n->right = copyNodes(src->right, n);
        return n;
    }

    /**
     * countNodes cuenta el nñumero total de nodos 
     *
     * @param Node<T>* nodo raiz 
     * @return int cantidad de nodos
     */
    int countNodes(Node<T>* n) const {
        if (n == 0) return 0;
        return 1 + countNodes(n->left) + countNodes(n->right);
    }

public:
    SplayTree();
    SplayTree(const SplayTree<T>&);
    SplayTree<T>& operator=(const SplayTree<T>&);
    ~SplayTree();

    bool empty() const;
    int size() const;
    void add(T);
    bool find(T);
    T getRootNode() const;
    void remove(T);
    void removeAll();
    void toVector(std::vector<T>&) const;
    std::string inorder() const;
};

// Constructor por default
template <class T>
SplayTree<T>::SplayTree() : root(0) {}

/**
 * Constructor por copia
 *
 * Construye un nuevo árbol Splay copiando los nodos de otro existente
 *
 * @param const SplayTree<T>& árbol a copiar
 * @return
 */
template <class T>
SplayTree<T>::SplayTree(const SplayTree<T> &source) {
    root = copyNodes(source.root, 0);
}

/**
 * Operador = asigna un árbol externo al árbol actual
 *
 * Si los árboles son diferentes, borra el actual y copia los nodos del otro
 *
 * @param const SplayTree<T>& árbol fuente a copiar
 * @return SplayTree<T>& árbol actual
 */
template <class T>
SplayTree<T>& SplayTree<T>::operator=(const SplayTree<T> &source) {
    if (this != &source) {
        removeAll();
        root = copyNodes(source.root, 0);
    }
    return *this;
}

/**
 * Destructor
 * Elimina todos los nodos del árbol
 *
 * @param
 * @return
 */
template <class T>
SplayTree<T>::~SplayTree() {
    removeAll();
}

/**
 * empty verifica si el árbol esta vacío
 *
 * @param
 * @return bool si la raiz es nula
 */
template <class T>
bool SplayTree<T>::empty() const {
    return (root == 0);
}

/**
 * size regresa el número total de nodos en el árbol contando 
 * desde la raíz
 *
 * @param
 * @return int tamano del árbol
 */
template <class T>
int SplayTree<T>::size() const {
    return countNodes(root);
}

/**
 * add inserta un elemento en el árbol y lo sube a la raíz usando splay
 *
 * @param T valor a insertar
 * @return
 */
template <class T>
void SplayTree<T>::add(T val) {
    if (root != 0) {
        Node<T>* added = root->add(val);
        root = root->splay(root, added);
    } else {
        root = new Node<T>(val);
    }
}

/**
 * remove elimina un elemento del árbol y reacomoda la nueva raiz con splay
 *
 * @param T valor a eliminar
 * @return
 */
template <class T>
void SplayTree<T>::remove(T val) {
    if (root != 0) {
        //  Si el elemento a borrar esta en la raiz
        if (val == root->value) {
            if (root->right != 0) {
                Node<T> *succ = root->succesor();
                succ->left = root->left;
                succ->right = root->right;
                succ->parent = 0;
                if (succ->left) succ->left->parent = succ;
                if (succ->right) succ->right->parent = succ;
                delete root;
                root = succ;
            } else {
                Node<T> *old = root;
                root = root->left;
                if (root != 0) root->parent = 0;
                delete old;
            }
        } else {
            Node<T>* p = root->remove(val);
            if (p != 0) {
                root = root->splay(root, p);
            }
        }
    }
}

/**
 * removeAll borra todos los nodos hijos y elimina la raiz del árbol
 *
 * @param
 * @return
 */
template <class T>
void SplayTree<T>::removeAll() {
    if (root != 0) {
        root->removeChilds();
    }
    delete root;
    root = 0;
}

/**
 * find busca un elemento en el árbol, sube el nodo encontrado (o el ultimo
 * visitado) a la raiz mediante splay y verifica si coincide con el buscado
 *
 * @param T valor a buscar
 * @return bool si el elemento está en el árbol
 */
template <class T>
bool SplayTree<T>::find(T val) {
    if (root != 0) {
        Node<T>* found = root->find(val);
        root = root->splay(root, found);
        return (root->value == val);
    }
    return false;
}

/**
 * getRootNode regresa el valor almacenado en la raiz del árbol
 *
 * @param
 * @return T valor de la raiz
 */
template <class T>
T SplayTree<T>::getRootNode() const {
    return root->value;
}

/**
 * toVector llena un vector con todos los elementos del árbol inorden
 *
 * @param std::vector<T>& vector donde se guardaran los elementos
 * @return
 */
template <class T>
void SplayTree<T>::toVector(std::vector<T> &out) const {
    if (root != 0) {
        root->toVector(out);
    }
}

/**
 * inorder regresa un string con la informacion de todos los elementos
 * del árbol ordenados de menor a mayor por su ID
 *
 * @param
 * @return std::string cadena con el recorrido inorden
 */
template <class T>
std::string SplayTree<T>::inorder() const {
    std::stringstream aux;
    if (!empty()) {
        root->inorder(aux);
    }
    return aux.str();
}

#endif /* SplayTree_H_ */
