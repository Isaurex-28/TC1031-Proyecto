#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include "Load.h"
#include "Sort.h"

using namespace std;

void crearRancho(DList<Area>& areas){
    areas.vaciarAreas();
    for(int i = 0; i < totalAreas; i++){
        areas.agregarArea(Area(nombres[i], capacidades[i]));
    }
}

void verAreas(DList<Area>& rancho){

    if(rancho.estaVacia()){
        cout << endl << "No hay datos" << endl;
        return;
    }

    cout << endl;
    DListIterator<Area> itr(&rancho);
    for(itr.begin(); !itr.end(); ++itr){
        cout << itr().getInfo() << endl;
    }
}

void ordenarCorrales(DList<Area>& rancho){
    vector<Corral> todos;

    DListIterator<Area> itr(&rancho);
    for(itr.begin(); !itr.end(); ++itr){
        vector<Corral> temp = itr().corralesAVector();
        for(unsigned int i = 0; i < temp.size(); i++){
        todos.push_back(temp[i]);
        }
    }

    if(todos.empty()){
        cout << endl << "No hay corrales para ordenar" << endl;
        return;
    }

    int criterio;

    cout << endl << "Ordenar corrales por:" << endl;
    cout << "1.- Valor total de Plorts" << endl;
    cout << "2.- Comida total necesaria" << endl;
    cout << "3.- Cantidad de Slimes" << endl;
    cout << "Escribe el numero: "; cin >> criterio; cin.ignore();

    if(criterio < 1 || criterio > 3){
        cout << endl << "Criterio no valido" << endl;
        return;
    }

    vector<Corral> ordenados = mergeSort(todos, criterio);
    cout << endl << "--- Corrales Ordenados ---" << endl;
    for(unsigned int i = 0; i < ordenados.size(); i++){
        cout << ordenados[i].getInfo();
    }
}

void buscarCorral(DList<Area>& rancho){
    string id;
    bool encontrado = false;

    cout << endl << "Que corral deseas buscar?" << endl;
    cout << "ID (ej. C04): "; getline(cin, id);

    DListIterator<Area> itr(&rancho);
    for(itr.begin(); !itr.end() && !encontrado; ++itr){
        Corral res = itr().buscarCorral(id);
        if(res.getID() != ""){
            cout << endl << "Encontrado en [" << itr().getNombre() << "]:" << endl;
            cout << res.getInfo();
            encontrado = true;
        }
    }

    if(!encontrado){
        cout << endl << "No existe ningun corral con el ID " << id << endl;
    }
}
void agregarCorral(DList<Area>& rancho){
    int opcion;
    string id;
    string tip;
    int can;
    int cap;
    float pri;
    int com;

    cout << endl << "Areas disponibles:" << endl;
    int num = 1;
    DListIterator<Area> lista(&rancho);
    for(lista.begin(); !lista.end(); ++lista){
        cout << num << ".- " << lista().getNombre() << endl;
        num++;
    }

    cout << endl << "Numero del Area: ";
    if(!(cin >> opcion)){
        cin.clear();
        opcion = 0;
    }
    cin.ignore();

    if(opcion < 1 || opcion > totalAreas){
        cout << endl << "Area no valida" << endl;
        return;
    }

    cout << "ID del Corral (ej. C11): "; getline(cin, id);

    if(id.empty() || existeCorral(rancho, id)){
        cout << endl << "El ID esta vacio o ya existe un corral con ese ID" << endl;
        return;
    }

    cout << "Tipo de Slime: "; getline(cin, tip);
    cout << "Cantidad de Slimes: "; cin >> can;
    cout << "Capacidad del Corral: "; cin >> cap;
    cout << "Valor del Plort: $"; cin >> pri;
    cout << "Comida por Slime: "; cin >> com;
    cin.ignore();

    Corral nuevo(id, tip, can, cap, pri, com);
    int pos = 1;
    bool agregado = false;

    DListIterator<Area> itr(&rancho);
    for(itr.begin(); !itr.end() && !agregado; ++itr){
        if(pos == opcion){
            agregado = true;
            if(itr().agregarCorral(nuevo)){
                cout << endl << "Corral agregado a " << itr().getNombre() << endl;
            }
            else{
                cout << endl << "El area esta llena" << endl;
            }
        }
        pos++;
    }
}

void eliminarCorral(DList<Area>& rancho){
    string id;
    bool eliminado = false;

    cout << endl << "Que corral deseas eliminar?" << endl;
    cout << "ID: "; getline(cin, id);

    DListIterator<Area> itr(&rancho);
    for(itr.begin(); !itr.end() && !eliminado; ++itr){
        if(itr().eliminarCorral(id)){
            cout << endl << "Corral " << id << " eliminado de "
                 << itr().getNombre() << endl;
            eliminado = true;
        }
    }

    if(!eliminado){
        cout << endl << "No se encontro el corral " << id << endl;
    }
}

void guardarRancho(DList<Area>& rancho){
    string archivo;

    cout << endl << "Nombre del archivo para guardar (ej. slimes_guardado.csv): ";
    getline(cin, archivo);
    SaveRancho(rancho, archivo);
}

void menuRancho(DList<Area>& rancho){
    int op;
    bool menu = true;

    while(menu){
        cout << endl << "===== SLIME RANCHER MANAGER =====" << endl;
        cout << "1.- Ver areas y corrales" << endl;
        cout << "2.- Ordenar corrales" << endl;
        cout << "3.- Buscar corral" << endl;
        cout << "4.- Agregar nuevo corral" << endl;
        cout << "5.- Eliminar corral" << endl;
        cout << "6.- Guardar rancho en archivo" << endl;
        cout << "7.- Salir" << endl;
        cout << "Escribe el numero: ";
        if(!(cin >> op)){
            cin.clear();
            op = 0;
        }
        cin.ignore();

        switch(op){
            case 1:{
                verAreas(rancho);
                break;
            }
            case 2:{
                ordenarCorrales(rancho);
                break;
            }
            case 3:{
                buscarCorral(rancho);
                break;
            }
            case 4:{
                agregarCorral(rancho);
                break;
            }
            case 5:{
                eliminarCorral(rancho);
                break;
            }
            case 6:{
                guardarRancho(rancho);
                break;
            }
            case 7:{
                menu = false;
                break;
            }
            default:
                cout << "Opcion no valida" << endl;
        }
    }
}

int main(){
    DList<Area> rancho;

    bool menu = true;
    while(menu){
        int inicio;
        cout << endl << "==== BIENVENIDO ====" << endl;
        cout << "1.- Crear Rancho" << endl;
        cout << "2.- Cargar Rancho (archivo .csv)" << endl;
        cout << "3.- Salir" << endl;
        cout << "Escribe el numero: ";
        if(!(cin >> inicio)){
            cin.clear();
            inicio = 0;
        }
        cin.ignore();

        switch(inicio){
            case 1:{
                crearRancho(rancho);
                menuRancho(rancho);
                menu = false;
                break;
            }
            case 2:{
                string archivo;
                cout << endl << "Nombre del archivo (incluye .csv): ";
                getline(cin, archivo);
                if(LoadRancho(archivo, rancho)){
                    menuRancho(rancho);
                    menu = false;
                }
                break;
            }
            case 3:{
                menu = false;
                break;
            }
            default:
                cout << "Opcion no valida" << endl;
        }
    }
    return 0;
}
