/*
 * Proyecto TC1031 - clase Corral
 * Isauro Alejandro Garza Elizondo - A01715088
 *
 * Se define la clase Corral, que actuarña como nodo en cada uno de 
 * los splay trees de las areas
 */

#ifndef CORRAL_H
#define CORRAL_H

#include <iostream>
#include <string>
#include <sstream>

using namespace std;

class Corral {
private:
    string id; // ID del corra
    string type; // Tipo de Slime que almacena
    int quantity; // Cantidad de Slimes actual
    int capacity; // Cantidad de Slimes máxima
    float plortVal; // Valor del Plort (por Slime)
    int foodPerSlime;// Comida que requierre cada slime

public:
    // Construcor por default
    Corral();
    // Constructor con parámetros
    Corral(string, string, int, int, float, int);

    // Getters
    string getID();
    string getType();
    int getQuantity() const;
    int getCapacity();
    float getPlortVal();
    int getFoodPerSlime();

    float getTotalPlortValue() const;
    int getTotalFoodNeeded() const;
    string getInfo() const;

    // Operadores comparativos
    bool operator==(Corral other);
    bool operator<(Corral other);
    bool operator>(Corral other);
};

// Constructor por default
Corral::Corral() : id(""), type(""), quantity(0), capacity(0), 
                    plortVal(0.0f), foodPerSlime(0) {}

/**
 * Constructor con parámetros
 *
 * Inicializa los atributos de Corral
 *
 * @param string nombre del area, string tipo de Slime
 * @param int cantidad de slimes, int capacidad del coral
 * @param float valor del plort, int cantidad de comida
 * @return
 */
Corral::Corral(string _id, string _type, int _quan, int _cap, 
                float _plortVal, int _food) : id(_id), type(_type), 
                quantity(_quan), capacity(_cap), plortVal(_plortVal), 
                foodPerSlime(_food) {}

/** 
 * getID regresa el ID del Corral
 * 
 * @param
 * @return string ID del Corral
 */
string Corral::getID() {
    return id;
}

/** 
 * getType regresa el tipo de slime que almacena el corral
 * 
 * @param
 * @return string tipo de slime
 */
string Corral::getType() {
    return type;
}

/** 
 * getQuantity regresa la cantidad actual de slimes
 * 
 * @param
 * @return int cantidad de slimes
 */
int Corral::getQuantity() const {
    return quantity;
}

/** 
 * getCapacity regresa la capacidad del corral
 * 
 * @param
 * @return int capacidad del corral
 */
int Corral::getCapacity() {
    return capacity;
}

/** 
 * getPlortVal regresa el valor de venta de cada plort
 * 
 * @param
 * @return float valor del plort
 */
float Corral::getPlortVal() {
    return plortVal;
}

/** 
 * getFoodPerSlime regresa la cantidad de comida que necesita cada
 * slime
 * 
 * @param
 * @return int comida por slime
 */
int Corral::getFoodPerSlime() {
    return foodPerSlime;
}

/** 
 * getTotalPlortVal multiplica el valor de cada plort por la 
 * cantidad de slimes para obtener un estimado de ganancias en el corral
 * 
 * @param
 * @return float valor total del corral
 */
float Corral::getTotalPlortValue() const {
    return quantity * plortVal;
}

/** 
 * getTotalFoodNeeded multiplica la cantidad de comida por los slimes
 * del corral para saber cuanta comida se necesita para sustentarlo
 * 
 * @param
 * @return int comida necesaria en el corral
 */
int Corral::getTotalFoodNeeded() const {
    return quantity * foodPerSlime;
}

/** 
 * getNombre regresa un string con toda la información del corral
 * (id, cantidad actual, capacidad, precio del plort, precio total
 * del corral, comida necesaria)
 * 
 * @param
 * @return string con toda la información del corral
 */
string Corral::getInfo() const {
    stringstream aux;
    aux << "\nCorral [" << id << "]\nSlime: " << type
        << "\nCantidad: " << quantity << "/" << capacity
        << "\nPrecio del Plort: $" << plortVal
        << "\nPrecio Total: $" << getTotalPlortValue()
        << "\nComida total: " << getTotalFoodNeeded() << "\n";
    return aux.str();
}

/** 
 * Operador == compara si un corral es igual a otro
 * con base en su ID
 * 
 * @param Corral el otro corral a comparar
 * @return bool si los corrales son iguales
 */
bool Corral::operator==(Corral other) {
    return id == other.id;
}

/** 
 * Operador < compara si el id de un corral es "menor al otro"
 * 
 * @param Corral el otro corral a comparar
 * @return bool si el corral es menor
 */
bool Corral::operator<(Corral other) {
    return id < other.id;
}

/** 
 * Operador < compara si el id de un corral es "mayor al otro"
 * 
 * @param Corral el otro corral a comparar
 * @return bool si el corral es mayor
 */
bool Corral::operator>(Corral other) {
    return id > other.id;
}


#endif
