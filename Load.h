/*
 * Proyecto TC1031 - funciones de lectura y escritura de archivos
 * Isauro Alejandro Garza Elizondo - A01715088
 *
 * Se definen las constantes de las areas del rancho y las funciones
 * para cargar y guardar los datos de y en archivos .csv
 */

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

// Número máximo de areas permitidas en el rancho
const int totalAreas = 8; 

//Nombres de las areas del rancho
const string nombres[totalAreas] = {"El Rancho", "La Gruta", 
                                    "El Malezal", "Los Muelles",
                                    "El Lab", "Retiro de Ogden", 
                                    "Mansion de Mochi", "Taller de Viktor"};


// Capacidad de corrales por area
const int capacidades[totalAreas] = {8, 5, 4, 4, 5, 6, 5, 4}; 

/**
 * capacidadArea regresa la capacidad máxima de corrales que tiene
 * un area según su nombre
 *
 * @param string nombre del área a consultar
 * @return int capacidad del area (0 si el area no es valida)
 */
int capacidadArea(const string& nombre) {
    for (int i = 0; i < totalAreas; i++) {
        if (nombres[i] == nombre) return capacidades[i];
    }
    return 0;
}

/**
 * existeArea verifica si un área ya se encuentra registrada en la
 * lista doblemente ligada del rancho
 *
 * @param DList<Area>& lista de areas del rancho
 * @param string nombre del area a buscar
 * @return bool si el area ya existe en la lista
 */
bool existeArea(DList<Area>& areas, const string& nombre) {
    DListIterator<Area> itr(&areas);
    for (itr.begin(); !itr.end(); ++itr) {
        if (itr().getNombre() == nombre) return true;
    }
    return false;
}

/**
 * existeCorral recorre todas las areas del rancho y busca en sus
 * splay trees si ya existe un corral con el ID proporcionado
 *
 * @param DList<Area>& lista de areas del rancho
 * @param string ID del corral a buscar
 * @return bool si el corral ya existe en alguna area
 */
bool existeCorral(DList<Area>& areas, const string& id) {
    DListIterator<Area> itr(&areas);
    for (itr.begin(); !itr.end(); ++itr) {
        if (itr().buscarCorral(id).getID() != "") return true;
    }
    return false;
}

/**
 * LoadRancho lee un archivo .csv linea por linea, valida los datos de
 * cada corral y los inserta en sus respectivas areas dentro de la DList
 *
 * @param string ruta o nombre del archivo .csv
 * @param DList<Area>& lista de areas donde se cargaran los datos
 * @return bool si el archivo se pudo abrir y cargar correctamente
 */
bool LoadRancho(const string& ruta, DList<Area>& areas) {
    ifstream file(ruta);
    string line;

    // Verifica que el archivo exista y se pueda abrir
    if (!file.is_open()) {
        cout << "No se pudo abrir el archivo: " << ruta << endl;
        return false;
    }

    areas.vaciarAreas(); // Limpia cualquier dato previo en la lista
    getline(file, line); // Omite la primera linea de encabezados
    int fila = 1;

    while (getline(file, line)) {
        fila++;

        if (line.empty()){
            continue;
        }

        // Elimina el caracter de retorno de carro
        if (line.back() == '\r'){
            line.pop_back();
        } 

        stringstream ss(line);
        string areaName, id, type, quanStr, capStr, plortStr, foodStr;

        // Separa los campos de la fila usando la coma como delimitador
        getline(ss, areaName, ',');
        getline(ss, id, ',');
        getline(ss, type, ',');
        getline(ss, quanStr, ',');
        getline(ss, capStr, ',');
        getline(ss, plortStr, ',');
        getline(ss, foodStr, ',');

        if (areaName.empty() || id.empty()) continue;

        // Valida que el area pertenezca a las permitidas en el juego
        int capArea = capacidadArea(areaName);
        if (capArea == 0) {
            cout << "Fila " << fila << ": el area \"" << areaName
                 << "\" no es valida, se omite el corral " << id << ".\n";
            continue;
        }

        // Convierte los valores numéricos y construye el objeto Corral
        Corral c;
        try {
            c = Corral(id, type, stoi(quanStr), stoi(capStr), 
            stof(plortStr), stoi(foodStr));
        } catch (...) {
            cout << "Fila " << fila << ": hay datos no numericos en el corral:"
                 << id << ".\n";
            continue;
        }

        // Evita insertar corrales con IDs duplicados
        if (existeCorral(areas, id)) {
            cout << "Fila " << fila << ": el ID " << id
                 << " ya existe, se omite el corral." << endl;
            continue;
        }

        // Si el área aún no esta en la lista, la crea
        if (!existeArea(areas, areaName)) {
            areas.agregarArea(Area(areaName, capArea));
        }

        // Busca el area correspondiente e inserta el corral en su splay tree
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

    // Agrega las otras areas que no venian incluidas en el archivo .csv
    for (int i = 0; i < totalAreas; i++) {
        if (!existeArea(areas, nombres[i])) {
            areas.agregarArea(Area(nombres[i], capacidades[i]));
        }
    }

    return true;
}

/**
 * SaveRancho recorre todas las areas y sus corrales para escribir
 * el estado actual del rancho en un archivo .csv
 *
 * @param DList<Area>& lista de areas del rancho a guardar
 * @param string ruta o nombre del archivo de salida
 * @return
 */
void SaveRancho(DList<Area>& areas, const string& ruta) {
    ofstream file(ruta);

    if (!file.is_open()) {
        cout << "No se pudo crear o abrir el archivo: " << ruta << endl;
        return;
    }

    // Escribe la fila de encabezados del archivo .csv
    file << "Area,CorralID,TipoSlime,Cantidad,Capacidad,ValorPlort,ComidaPorSlime\n";

    // Recorre cada area y convierte su splay tree a vector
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
