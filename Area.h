/*
 * Proyecto TC1031 - clase Area
 * Isauro Alejandro Garza Elizondo - A01715088
 *
 * Se define la clase Area, que almacena un SplayTree con corrales
 * se definen atributos utiles como su nombre y su capacidad, y se 
 * inlcuyen funciones operativas
 */

#ifndef AREA_H
#define AREA_H

#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include "Splay.h"
#include "Corral.h"

using namespace std;

class Area {
private:
    string name; //Nombre del area
    SplayTree<Corral> corrales; //SplayTree que almacenará los corrales
    int capacity; // Capacidad del area

public:
    Area(string, int);

    string getNombre();
    string getInfo();
    vector<Corral> corralesAVector();

    bool agregarCorral(const Corral&);
    Corral buscarCorral(string);
    bool eliminarCorral(string);
};

/**
 * Constructor con parámetros
 *
 * Inicializa los atributos de Area, como el usuario no accede a crear
 * areas, no hay necesidad de un constructor default
 *
 * @param string nombre del area
 * @param int capacidad del area (no. de corrales)
 * @return
 */
Area::Area(string _name, int _cap) : name(_name), capacity(_cap) {}


/** 
 * getNombre regresa el nombre del area
 * 
 * @param
 * @return string nombre del área
 */
string Area::getNombre(){ 
    return name; 
}


/** 
 * getInfo regresa un string con la información del área
 * (nombre y capacidad) y los corrales que almacena
 * 
 * @param 
 * @return string con la informacion
 */
string Area::getInfo(){
    stringstream aux;
    aux << "\n\nArea: " << name << "\nCorrales: ("
        << corrales.size() << " de " << capacity << ")\n";
    aux << corrales.inorder();
    return aux.str();
}


/** 
 * corralesAVector regresa un vector con los corrales del splay
 * (utiliza función de Splay.h)
 * 
 * @param 
 * @return vector<Corral> con los corrales del area
 */
vector<Corral> Area::corralesAVector(){
    vector<Corral> out;
    corrales.toVector(out);
    return out;
}

/** 
 * agregarCorral regresa un valor booleano que indica si fue posible
 * agregar un corral tras verificar la capacidad
 * (manda a llamar la función de Splay.h)
 * 
 * @param 
 * @return bool
 */
bool Area::agregarCorral(const Corral& c) {
    if (corrales.size() >= capacity) {
        return false;
    }
    corrales.add(c);
    return true;
}

/** 
 * buscarCorral regresa un objeto de tipo Corral que coincide
 * con el ID que pasa como parámetro. Manda a llamar la función de
 * Splay.h, y regresa la raíz del splay (find automaticamente sube
 * el nodo a la raíz)
 * 
 * @param string ID del corral a buscar
 * @return Corral encontrado
 */
Corral Area::buscarCorral(string _id) {
    Corral dummy(_id, "", 0, 0, 0.0f, 0);
    if (corrales.find(dummy)) {
        return corrales.getRootNode();
    }
    return Corral();
}

/** 
 * eliminarCorral regresa un valor booleano que indica si fue posible
 * eliminar un corral tras buscarlo por su ID
 * (manda a llamar las funciones de Splay.h)
 * 
 * @param string ID del corral a buscar
 * @return bool
 */
bool Area::eliminarCorral(string _id) {
    Corral dummy(_id, "", 0, 0, 0.0f, 0);
    if (corrales.find(dummy)) {
        corrales.remove(dummy);
        return true;
    }
    return false;
}

#endif
