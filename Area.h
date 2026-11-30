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
    string name;
    SplayTree<Corral> corrales;
    int capacity;

public:
    Area(string, int);

    string getNombre();
    string getInfo();
    vector<Corral> corralesAVector();

    bool agregarCorral(const Corral&);
    Corral buscarCorral(string);
    bool eliminarCorral(string);
};

Area::Area(string _name, int _cap) : name(_name), capacity(_cap) {}

string Area::getNombre(){ 
    return name; 
}

string Area::getInfo(){
    stringstream aux;
    aux << "\n\nArea: " << name << "\nCorrales: ("
        << corrales.size() << " de " << capacity << ")\n";
    aux << corrales.inorder();
    return aux.str();
}

vector<Corral> Area::corralesAVector(){
    vector<Corral> out;
    corrales.toVector(out);
    return out;
}

bool Area::agregarCorral(const Corral& c) {
    if (corrales.size() >= capacity) {
        return false;
    }
    corrales.add(c);
    return true;
}

Corral Area::buscarCorral(string _id) {
    Corral dummy(_id, "", 0, 0, 0.0f, 0);
    if (corrales.find(dummy)) {
        return corrales.getRootNode();
    }
    return Corral();
}

bool Area::eliminarCorral(string _id) {
    Corral dummy(_id, "", 0, 0, 0.0f, 0);
    if (corrales.find(dummy)) {
        corrales.remove(dummy);
        return true;
    }
    return false;
}

#endif
