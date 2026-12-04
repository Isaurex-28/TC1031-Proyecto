/*
 * Proyecto TC1030 - clases DLink, DList y DListIterator
 * Isauro Alejandro Garza Elizondo - A01715088
 *
 * Se define la clase DList que actua como una lista doblemente ligada
 * Las diferentes áreas se almacenarán en una lista de este tipo 
 * (cada rancho)
 */


#ifndef DLIST_H_
#define DLIST_H_

#include <string>
#include <sstream>

using namespace std;

template <class T> class DList;
template <class T> class DListIterator;

// DLink actua como cada nodo de la lista
template <class T>
class DLink {
private:
    // Constructor con valor
    DLink(T);

    T value; // Valor almacenado en el nodo
    DLink<T> *previous; // Apuntador al nodo previo
    DLink<T> *next; // Apuntador al nodo siguiente

    friend class DList<T>;
    friend class DListIterator<T>;
};

// Constructor con el valor a almacenar
template <class T>
DLink<T>::DLink(T val) : value(val), previous(0), next(0) {}

//Dlist es la clase principal de la lista que almacena los nodos
template <class T>
class DList {

private:
    DLink<T> *head; //Apuntador al nodo inicial
    DLink<T> *tail; //Apuntador al nodo final
    int size; // Tamaño de la lista

public:
    DList();
    DList(const DList<T>&);
    ~DList();

    void agregarArea(T);
    bool estaVacia() const;
    void vaciarAreas();

    DList<T>& operator=(const DList<T>&);

    friend class DListIterator<T>;
};

//Constructor por default
template <class T>
DList<T>::DList() : head(0), tail(0), size(0) {}

/**
 * Constructor por copia
 *
 * Construye una nueva lista copiando una ya existente
 *
 * @param DList Lista a copiar
 * @return
 */
template <class T>
DList<T>::DList(const DList<T> &source) : head(0), tail(0), size(0) {
    DLink<T> *p = source.head;
    while (p != 0) {
        agregarArea(p->value);
        p = p->next;
    }
}

/**
 * Destructor
 * Vacia todas las areas y borra
 * los apuntadores y nodos
 *
 * @param 
 * @return
 */
template <class T>
DList<T>::~DList() {
    vaciarAreas();
}

/**
 * estaVacia Devuelve si una lista está vacía
 *
 * Compara si el apuntador inical y final son nulos
 *
 * @param
 * @return bool si la lista está vacía
 */
template <class T>
bool DList<T>::estaVacia() const {
    return (head == 0 && tail == 0);
}

/**
 * agregarArea Agrega una nueva nueva área (nodo) a la lista
 *
 *
 * @param T valor a agregar
 * @return
 */
template <class T>
void DList<T>::agregarArea(T val) {
    // Se crea un nuevo nodo con el valor
    DLink<T> *newLink = new DLink<T>(val);

    // Si la lista está vacía será tanto el primer como último nodo
    if (estaVacia()) {
        head = newLink;
        tail = newLink;
    } 
    // Si no, se agrega al final de la lista y se le asigna el apuntador
    else {
        tail->next = newLink;
        newLink->previous = tail;
        tail = newLink;
    }
    // Incrementa el tamaño de la lista
    size++;
}

/**
 * vaciarAreas actua como el destructor real de la lista
 *
 * Borra nodo por nodo recorriendo la lista, y reasingnando
 * los apuntadores para no perderse
 *
 * @param 
 * @return
 */
template <class T>
void DList<T>::vaciarAreas() {
    DLink<T> *p = head, *q;
    while (p != 0) {
        q = p->next;
        delete p;
        p = q;
    }
    head = 0;
    tail = 0;
    size = 0;
}

/** 
 * Operador = asigna una lista externa a la lista acutal
 * 
 * Si las listas son diferentes, vacia la actual y copia la lista
 * externa a la lista actual
 * 
 * @param Corral la otra lista
 * @return DList& apuntador a lista en la que estamos trabajando
 */
template <class T>
DList<T>& DList<T>::operator=(const DList<T> &source) {
    if (this != &source) {
        vaciarAreas();
        DLink<T> *p = source.head;
        while (p != 0) {
            agregarArea(p->value);
            p = p->next;
        }
    }
    return *this;
}

// DListIterator actua como un iterador para recorrer los nodos de la lista
template <class T>
class DListIterator {
public:
    DListIterator(DList<T>*);

    bool begin();
    bool end();
    T&   operator() ();
    bool operator++ ();

private:
    DLink<T> *current; // Apuntador al nodo actual
    DLink<T> *previous; // Apuntador al nodo previo
    DList<T> *theList; // Apuntador a la lista que se recorre
};

/**
 * Constructor con apuntador a la lista
 *
 * Asigna la lista a recorrer e inicializa el iterador al inicio
 *
 * @param DList<T>* apuntador a la lista a recorrer
 * @return
 */
template <class T>
DListIterator<T>::DListIterator(DList<T> *aList) : theList(aList) {
    begin();
}

/**
 * begin Coloca el iterador al inicio de la lista
 * Asigna current al primer nodo (head) y previous en nulo
 *  
 * @param
 * @return bool si la lista tiene elementos para recorrer
 */
template <class T>
bool DListIterator<T>::begin() {
    previous = 0;
    current = theList->head;
    return (current != 0);
}

/**
 * Operador () devuelve el valor del nodo actual
 * permite acceder y modificar el valor almacenado en current
 * 
 * @param
 * @return T& referencia al valor del nodo actual
 */
template <class T>
T& DListIterator<T>::operator() () {
    return current->value;
}

/**
 * end Regresa si el iterador llegó al final de la lista
 * verifica si current es nulo y revisa si se agregaron nodos después 
 * de previous
 * 
 * @param
 * @return bool si se alcanzó el final de la lista
 */
template <class T>
bool DListIterator<T>::end() {
    // Si current es nulo y hay un nodo previo, revisa el siguiente nodo
    if (current == 0 && previous != 0) {
        current = previous->next;
    }
    return (current == 0);
}

/**
 * Operador ++ avanza el iterador al siguiente nodo
 * actualiza previous al nodo actual y mueve current 
 * al siguiente apuntador
 * 
 * @param
 * @return bool si el nuevo nodo actual es válido
 */
template <class T>
bool DListIterator<T>::operator++ () {
	// Si current es nulo, se ubica al inicio o después de previous
	if (current == 0) {
		if (previous == 0) {
			current = theList->head;
		} else {
			current = previous->next;
		}
	} 
	// Si no, avanza los apuntadores al siguiente nodo
	else {
		previous = current;
		current = current->next;
	}
	return (current != 0);
}

#endif
