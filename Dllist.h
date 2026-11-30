#ifndef DLIST_H_
#define DLIST_H_

#include <string>
#include <sstream>

using namespace std;

template <class T> class DList;
template <class T> class DListIterator;

template <class T>
class DLink {
private:
    DLink(T);

    T value;
    DLink<T> *previous;
    DLink<T> *next;

    friend class DList<T>;
    friend class DListIterator<T>;
};

template <class T>
DLink<T>::DLink(T val) : value(val), previous(0), next(0) {}

template <class T>
class DList {
public:
    DList();
    DList(const DList<T>&);
    DList<T>& operator=(const DList<T>&);
    ~DList();

    void agregarArea(T);
    bool estaVacia() const;
    void vaciarAreas();

private:
    DLink<T> *head;
    DLink<T> *tail;
    int size;

    friend class DListIterator<T>;
};

template <class T>
DList<T>::DList() : head(0), tail(0), size(0) {}

template <class T>
DList<T>::~DList() {
    vaciarAreas();
}

template <class T>
bool DList<T>::estaVacia() const {
    return (head == 0 && tail == 0);
}

template <class T>
void DList<T>::agregarArea(T val) {
    DLink<T> *newLink = new DLink<T>(val);

    if (estaVacia()) {
        head = newLink;
        tail = newLink;
    } else {
        tail->next = newLink;
        newLink->previous = tail;
        tail = newLink;
    }
    size++;
}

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

template <class T>
DList<T>::DList(const DList<T> &source) : head(0), tail(0), size(0) {
    DLink<T> *p = source.head;
    while (p != 0) {
        agregarArea(p->value);
        p = p->next;
    }
}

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

template <class T>
class DListIterator {
public:
    DListIterator(DList<T>*);

    bool begin();
    bool end();
    T&   operator() ();
    bool operator++ ();

private:
    DLink<T> *current;
    DLink<T> *previous;
    DList<T> *theList;
};

template <class T>
DListIterator<T>::DListIterator(DList<T> *aList) : theList(aList) {
    inicio();
}

template <class T>
bool DListIterator<T>::begin() {
    previous = 0;
    current = theList->head;
    return (current != 0);
}

template <class T>
T& DListIterator<T>::operator() () {
    return current->value;
}

template <class T>
bool DListIterator<T>::end() {
    if (current == 0 && previous != 0) {
        current = previous->next;
    }
    return (current == 0);
}

template <class T>
bool DListIterator<T>::operator++ () {
    if (current == 0) {
        current = (previous == 0) ? theList->head : previous->next;
    } else {
        previous = current;
        current = current->next;
    }
    return (current != 0);
}

#endif
