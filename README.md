# **AdventOfCode2026**

## Días entregados:

### Día 1: *Dusty Shed*
    - Se ha realizado el Día 1 parte 1 mediante la técnica de Tabla Hash.
    
    - La motivación personal ha sido por la claridad del problema para resolverlo utilizando el método de las Tablas Hash, 
    un problema sin complejidad y sencillo de entender.

    (Este código es automático y solo requiere del archivo input.txt en la misma carpeta que el .cpp) 
---    
    
### Día 6: *Obscured Airfield*
    - Se ha realizado el Día 6 parte 1 mediante la técnica de Grafos.
    
    - La motivación personal ha sido por la forma que tiene el enunciado, refiriendose directamente un grafo, lo que nos
    permite aplicar el algoritmo BFS.

    (Este código es automático y solo requiere del archivo input.txt en la misma carpeta que el .cpp) 
---

### Día 7
    Se ha realizado el Día 7 mendiante la técnica de Árboles. Se necesita meter en el input el archivo .txt con el puzzle.
    Se ha realizado el Día 7 mendiante la técnica de Árboles.

    Dentro de la carpeta Dia7 nos podemos encontrar con tres ficheros:
        BSNode.h - Node del árbol.
        ArbolUbicaciones.h - Clase del árbol de dependencias: resolver, size, imprimir y destructor.
        Día7.cpp - Lectura del input, construcción del árbol y main.
    
    Dentro de la misma carpeta, también nos podemos encontrar con dos ficheros .txt:
        input.txt - Dado por el AdventOfCode
        prueba.txt - Enunciado del AdventOfCode

    Para poder ejecutar el programa necesitas adjuntar el archivo input.txt.
    En mi caso primero he compilado con:
        g++ -std=c++17 -Wall -o dia07 Día7.cpp
    Y después he ejecutado:
        dia07 input.txt

    Hemos elegido el ejercicio del dia 7 porque nos dimos cuenta que la posisicón de cada ubicación depende de otras,
    y como hemos visto, es la forma natural de un árbol. Por lo que, nos parecio un buen ejemplo para aplicar los
    árboles vistos en la Práctica 2.
---
