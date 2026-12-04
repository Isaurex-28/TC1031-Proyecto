/*
 * Proyecto TC1031 - algoritmo de ordenamiento Merge Sort
 * Isauro Alejandro Garza Elizondo - A01715088
 *
 * Se definen las funciones necesarias para ordenar un vector de objetos
 * Corral de mayor a menor utilizando el algoritmo Merge Sort bajo distintos
 * criterios seleccionados por el usuario
 */

#ifndef SORT_H
#define SORT_H

#include <vector>
#include "Corral.h"

using namespace std;

/**
 * compareCorrals compara dos corrales de acuerdo con el criterio elegido
 * (1: valor de plorts, 2: comida necesaria, 3: cantidad de slimes)
 *
 * @param const Corral& primer corral a comparar
 * @param const Corral& segundo corral a comparar
 * @param int criterio de comparacion
 * @return bool si el primer corral es mayor o igual al segundo segun el criterio
 */
bool compareCorrals(const Corral& a, const Corral& b, int comparison) {
    switch (comparison) {
        case 1:
            return a.getTotalPlortValue() >= b.getTotalPlortValue();
        case 2:
            return a.getTotalFoodNeeded() >= b.getTotalFoodNeeded();
        case 3:
        default:
            return a.getQuantity() >= b.getQuantity();
    }
}

/**
 * copyArray copia los elementos ordenados del vector auxiliar B
 * al vector original A 
 *
 * @param vector<Corral>& vector A
 * @param vector<Corral>& vector B
 * @param int indice inicial 
 * @param int indice final 
 * @return
 */
void copyArray(vector<Corral>& A, vector<Corral>& B, int low, int high) {
    for (int i = low; i <= high; i++) {
        A[i] = B[i];
    }
}

/**
 * mergeArray mezcla dos subarreglos ordenados de A dentro del vector
 * auxiliar B manteniendo el orden descendente
 *
 * @param vector<Corral>& vector original 
 * @param vector<Corral>& vector auxiliar 
 * @param int indice inicial 
 * @param int indice medio 
 * @param int indice final 
 * @param int criterio de comparacion
 * @return
 */
void mergeArray(vector<Corral>& A, vector<Corral>& B, int low, int mid, int high, int comparison) {
    int i = low; // Indice para la mitad izquierda
    int j = mid + 1; // Indice para la mitad derecha
    int k = low; // Indice para el vector auxiliar B

    // Compara los elementos de los 2 lados y coloca el más grande en B
    while (i <= mid && j <= high) {
        if (compareCorrals(A[i], A[j], comparison)) {
            B[k++] = A[i++];
        } else {
            B[k++] = A[j++];
        }
    }

    // Copia los elementos de la mitad restante
    while (i <= mid) B[k++] = A[i++];
    while (j <= high) B[k++] = A[j++];
}

/**
 * mergeSplit divide recursivamente el vector en dos mitades hasta llegar
 * a estructuras de un elemento y luego los recombina ordenadamente
 *
 * @param vector<Corral>& vector a ordenar
 * @param vector<Corral>& vector auxiliar 
 * @param int indice inicial
 * @param int indice final 
 * @param int criterio de comparacion
 * @return
 */
void mergeSplit(vector<Corral>& A, vector<Corral>& B, int low, int high, int comparison) {
    if (high - low < 1) return; 
    int mid = (high + low) / 2;
    mergeSplit(A, B, low, mid, comparison);
    mergeSplit(A, B, mid + 1, high, comparison);
    mergeArray(A, B, low, mid, high, comparison);
    copyArray(A, B, low, high);
}

/**
 * mergeSort prepara los vectores necesarios y manda a llamar mergeSplit
 * para regresar una copia ordenada de los corrales
 *
 * @param const vector<Corral>& vector original de corrales sin ordenar
 * @param int criterio de comparacion elegido
 * @return vector<Corral> nuevo vector con los corrales ordenados
 */
vector<Corral> mergeSort(const vector<Corral>& source, int comparison) {
    vector<Corral> v(source); // Crea una copia para no modificar el original
    if (v.empty()) return v;
    vector<Corral> tmp(v.size()); // Vector auxiliar del mismo tamano
    mergeSplit(v, tmp, 0, static_cast<int>(v.size()) - 1, comparison);
    return v;
}

#endif
