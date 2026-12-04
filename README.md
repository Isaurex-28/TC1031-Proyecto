# Proyecto Integrador TC1031 Slime Rancher Manager

## Slime Rancher
Slime Rancher es un juego Single Player cuya dinámica principal es un simulador de granja. En tu granja tienes Slimes, criaturas alienígenas infinitamente felices cuyos desechos (plorts) son útiles para los humanos. Tu función como granjero es recolectar plorts y venderlos de regreso a la tierra.

## Funcionalidad
Este proyecto busca ser una herramienta que facilite la operación del juego. Podrás administrar las diferentes áreas de tu rancho, los corrales que cada una contiene y obtener información necesaria de los slimes de cada corral, como el precio de venta actual de los plorts de un corral y la comida necesaria para mantenerlo.

El rancho tiene 8 áreas fijas, cada una con una capacidad máxima de corrales:

| Área | Capacidad de corrales |
|---|---|
| El Rancho | 8 |
| La Gruta | 5 |
| El Malezal | 4 |
| Los Muelles | 4 |
| El Lab | 5 |
| Retiro de Ogden | 6 |
| Mansion de Mochi | 5 |
| Taller de Viktor | 4 |

Al iniciar, el programa permite crear un rancho nuevo que incluye las 8 áreas vacías o cargar un rancho completo desde un archivo .csv. Después se puede ver, ordenar, buscar, agregar y eliminar corrales, y guardar los cambios en un archivo del mismo tipo.

### Formato del archivo .csv
```
Area,CorralID,TipoSlime,Cantidad,Capacidad,ValorPlort,ComidaPorSlime
```
Por ejemplo:
```
El Rancho,C01,Pink,12,20,7.5,1
```

El nombre del área debe ser uno de los 8 que tiene el juego. Los corrales con datos inválidos o cuya área ya esté llena se saltan.

### Instrucciones
compilar con: `g++ main.cpp -o main`

correr en linux: `./main`

correr en windows: `.\main.exe`

El archivo .csv debe estar en la misma carpeta que el ejecutable (o escribir la ruta completa al cargarlo).

# Justificación del Proyecto:

## SICT0302B: Toma decisiones

### Selecciona y usa una estructura lineal adecuada al problema

Utilizo una Lista Doblemente Ligada (Dllist.h) para almacenar las áreas del rancho porque son únicamente 8 areas, que tienen un orden fijo, además de que casi todas las operaciones del programa las recorren de principio a fin. Al tener un apuntador al inicio (head) y uno al final (tail) recorrer la lista se vuelve muy fácil y agregar un área al final tiene una complejidad O(1). Además agregué iteradores inicio y fin que recorren la lista sin exponer los nodos. Cada área guarda sus corrales en un Árbol Splay.


### Selecciona un algoritmo de ordenamiento adecuado al problema

Este programa usa Merge Sort (Sort.h) para ordenar todos los corrales del rancho de mayor a menor según el criterio que elija el usuario ya sea el valor total de plorts, la comida total necesaria o la cantidad de slimes.

Usé Merge Sort ya que su complejidad es O(n log n) tanto en el mejor, promedio y peor caso, mientras que un Quick Sort puede degenerar a O(n²). La comparacion utiliza >=, así que si 2 corrales empatan aparecen siempre en el mismo orden.


### Usa un árbol adecuado para resolver un problema

Usé un Árbol Splay (Splay.h) por cada área, con los corrales ordenados por su ID.

Como los ID's de los corrales generalmente se van creando en orden, un BST podría tender a degenerarse y sus busquedas podrían convertirse en O(n), por lo que elegí un Árbol Splay que se reacomoda solo por lo que sus busquedas se mantienen O(log(n)). Además, cada vez que se busca o agrega un corral, este sube a la raíz, y como en el juego se suele revisar varias veces el mismo corral, las consultas repetidas son más rápidas. El recorrido inorden entrega los corrales ordenados por ID, que es como se muestran.

## SICT0301B: Evalúa los componentes


### Hace un análisis de complejidad correcto y completo para todo el programa y sus componentes

#### Lista doblemente ligada de áreas (Dllist.h)

* `agregarArea`: O(1) Utiliza el apuntador tail para siempre insertar al final de la lista.
* `estaVacia`: O(1) Ya que solo revisa `head` y `tail`.
* `begin`, `end`y `operador ++`: O(1) Únicamente se va moviendo un apuntador paso por paso
* Recorrer la lista: O(n) Recorre cada área una vez 
* `vaciarAreas`: O(a) Libera cada nodo 

#### Árbol Splay de corrales (uno por area del rancho) (Splay.h)

* `add`:  O(log n), O(n) en el peor donde se tenga que recorrer todo el arbol, crea un nuevo nodo.
* `find`: O(log n), O(n) en el peor caso donde se recorre el arbol completo.
* `remove`: O(log n), O(n) si recorre el arbol completo, reemplaza el nodo con su sucesor. 
* `size` O(n) es necesario que recorra el arbol completo para contar los nodos.
* `toVector` y `inorder` O(n) recorre el arbol en orden.

#### Ordenamiento de corrales (Sort.h)

MergeSort tiene una complejidad de tiempo de O(n log(n)) en su mejor, peor y caso promedio.
Al dividir las comparaciones puede reordenar los nodos en un solo paso, sin la necesidad de hacer swaps.

### Complejidad final del programa
La función que tiene una mayor complejidad es LoadRancho en `Load.h` con una complejidad de $O(N(A*C+A)+A^2)$ en su peor caso.
Dónde:
* N es el número de lineas del archivo .csv
* A es el número de áreas (aunque en este proyecto son máximo 8)
* C es el número de corrales que tiene cada área

La función recorre todas las líneas del códgo (N) y por cada línea realiza los siguientes análisis
* `capacidadArea` que recorre todas las áreas permitidas para obtener sus capacidades (A)
* `existeCorral` que recorre el Splay  a través de `buscarCorral` de cada una de las áreas para determinar si ya existen corrales con el ID proporcionado (A*C)
* `existeArea` recorre la lista de areas para verificar si alguna de ellas ya fue insertada y si no, la inserta con `agregarArea` (A) 
* Para insertar los corrales recorre una vez más la lista de áreas para determinar el splay al que pertenece (A)

Por último se realiza una verificación para agregar las áreas que pudieron haber faltado desde el .csv
* Se recorren las áreas una primera vez y se compara nuevamente recorriendo las áreas para saber si el área en cuestión ya fue agregada ($A^2$)

## SICT0303B: Implementa acciones científicas

### Implementa mecanismos para consultar información de las estructuras correctos y útiles dentro de un programa

El programa tiene la opción de ver todas las áreas con sus corrales y cuántos de su capacidad están ocupados, buscar un corral por ID en todo el rancho y obtener reportes ordenados de los corrales según el valor total de plorts, la comida necesaria o la cantidad de slimes. Con estos reportes el jugador puede decidir qué corrales le dejan más ganancia y cuánta comida necesita conseguir.

### Implementa mecanismos de lectura de archivos correctos y útiles dentro de un programa

El rancho se carga desde un archivo .csv elegido por el usuario al iniciar el programa con`LoadRancho` en Load.h. Durante la lectura se verifica que el área sea una de las 8 válidas, que los campos numéricos sí sean números y que el área no esté llena. Las filas con errores se omiten con un aviso.

### Implementa mecanismos de escritura de archivos correctos y útiles dentro de un programa

El rancho completo, con las modificaciones que se hayan hecho, se guarda en un archivo .csv con el mismo formato que se lee, mediante `SaveRancho` en Load.h. Así el archivo guardado se puede volver a cargar después y no hay que recapturar los corrales cada vez que se corre el programa.

## Referencias
* Para la lectura y escritura de archivos:  https://www.w3schools.com/cpp/ref_fstream_fstream.asp
* Para alguna excepciones (try/catch): https://www.w3schools.com/cpp/cpp_exceptions.asp
* Para la verificación desde las líneas: https://www.geeksforgeeks.org/cpp/stdstoi-function-in-cpp/
