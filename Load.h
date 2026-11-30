#ifndef LOAD_H
#define LOAD_H

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include "Dllist.h"
#include "Area.h"
#include "Corral.h"

using namespace std;

const int totalAreas = 8;
const string nombres[totalAreas] = {"El Rancho", "La Gruta", 
                                    "El Malezal", "Los Muelles",
                                    "El Lab", "Retiro de Ogden", 
                                    "Mansion de Mochi", "Taller de Viktor"};

const int capacidades[totalAreas] = {8, 5, 4, 4, 5, 6, 5, 4};

int capacidadArea(const string& nombre) {
    for (int i = 0; i < totalAreas; i++) {
        if (nombres[i] == nombre) return capacidades[i];
    }
    return 0;
}

bool existeArea(DList<Area>& areas, const string& nombre) {
    DListIterator<Area> itr(&areas);
    for (itr.begin(); !itr.end(); ++itr) {
        if (itr().getNombre() == nombre) return true;
    }
    return false;
}

bool existeCorral(DList<Area>& areas, const string& id) {
    DListIterator<Area> itr(&areas);
    for (itr.begin(); !itr.end(); ++itr) {
        if (itr().buscarCorral(id).getID() != "") return true;
    }
    return false;
}

bool LoadRancho(const string& ruta, DList<Area>& areas) {
    ifstream file(ruta);
    string line;

    if (!file.is_open()) {
        cout << "No se pudo abrir el archivo: " << ruta << endl;
        return false;
    }

    areas.vaciarAreas();
    getline(file, line); 
    int fila = 1;

    while (getline(file, line)) {
        fila++;

        if (line.empty()){
            continue;
        }

        if (line.back() == '\r'){
            line.pop_back();
        } 

        stringstream ss(line);
        string areaName, id, type, quanStr, capStr, plortStr, foodStr;

        getline(ss, areaName, ',');
        getline(ss, id, ',');
        getline(ss, type, ',');
        getline(ss, quanStr, ',');
        getline(ss, capStr, ',');
        getline(ss, plortStr, ',');
        getline(ss, foodStr, ',');

        if (areaName.empty() || id.empty()) continue;

        int capArea = capacidadArea(areaName);
        if (capArea == 0) {
            cout << "Fila " << fila << ": el area \"" << areaName
                 << "\" no es valida, se omite el corral " << id << ".\n";
            continue;
        }

        Corral c;
        try {
            c = Corral(id, type, stoi(quanStr), stoi(capStr), stof(plortStr), stoi(foodStr));
        } catch (...) {
            cout << "Fila " << fila << ": hay datos no numericos en el corral:"
                 << id << ".\n";
            continue;
        }

        if (existeCorral(areas, id)) {
            cout << "Fila " << fila << ": el ID " << id
                 << " ya existe, se omite el corral." << endl;
            continue;
        }

        if (!existeArea(areas, areaName)) {
            areas.agregarArea(Area(areaName, capArea));
        }

        DListIterator<Area> itr(&areas);
        for (itr.begin(); !itr.end(); ++itr) {
            if (itr().getNombre() == areaName) {
                if (!itr().agregarCorral(c)) {
                    cout << "Fila " << fila << ": el area " << areaName
                         << " esta llena, no cupo el corral " << id << ".\n";
                }
                break;
            }
        }
    }

    file.close();

    // Verificacion 3: que existan las 8 areas, aunque el archivo no trajera corrales de alguna
    for (int i = 0; i < totalAreas; i++) {
        if (!existeArea(areas, nombres[i])) {
            areas.agregarArea(Area(nombres[i], capacidades[i]));
        }
    }

    return true;
}

void SaveRancho(DList<Area>& areas, const string& ruta) {
    ofstream file(ruta);

    if (!file.is_open()) {
        cout << "No se pudo crear o abrir el archivo: " << ruta << endl;
        return;
    }

    file << "Area,CorralID,TipoSlime,Cantidad,Capacidad,ValorPlort,ComidaPorSlime\n";

    DListIterator<Area> itr(&areas);
    for (itr.begin(); !itr.end(); ++itr) {
        string areaName = itr().getNombre();
        vector<Corral> corrales = itr().corralesAVector();

        for (size_t i = 0; i < corrales.size(); i++) {
            file << areaName << ","
                 << corrales[i].getID() << ","
                 << corrales[i].getType() << ","
                 << corrales[i].getQuantity() << ","
                 << corrales[i].getCapacity() << ","
                 << corrales[i].getPlortVal() << ","
                 << corrales[i].getFoodPerSlime() << "\n";
        }
    }

    file.close();
    cout << "Datos guardados correctamente en: " << ruta << endl;
}

#endif
