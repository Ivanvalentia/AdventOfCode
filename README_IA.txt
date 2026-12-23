
Se han utilizado 3 herramientas de IA: Gemini, Claude y GitHub Copilot.
En este documento .txt explicamos para que se han utilizado.




A continuación publicamos el informe del uso de Gemini creado por Gemini de nuestro uso para los códigos del Advent Of Code:

TRANSPARENCIA EN EL USO DE INTELIGENCIA ARTIFICIAL GENERATIVA
=============================================================

Herramienta empleada:
- Google Gemini

Propósito del uso:
1. Análisis de los problemas del día 1 y día 6 del Advent of Code 2026:
   - Revisión del enfoque algorítmico si es adecuado para el día del calendario, eligiendo el Día 1 (Tablas Hash) y el Día 6 (Grafos y BFS).
2. Comprensión y verificación de conceptos:
   - Explicación del cálculo del siguiente número primo para el tamaño de la tabla hash (método de la división) y análisis del factor de carga con ejemplos.
   - Explicación detallada del recorrido en anchura (BFS), la lectura del grafo desde fichero (parsing de líneas con guion y comas) y el uso de grados de vértices para localizar el centro de la cuadrícula de diversos problemas.
3. Depuración y organización del repositorio:
   - Diagnóstico y resolución de avisos del compilador.
   - Aclaración del aviso LF/CRLF de Git en Windows.

Prompts principales utilizados:
1. "Si este fuera mi input, ¿la tabla hash no estará sobredimensionada?"
2. "¿Con qué métodos se pueden resolver además de la tabla Hash?"
3. "Vale, ¿me podrías explicar muy detalladamente qué es lo que hace el código de ejemplo que te he dado?"
4. "Yo estoy haciendo el 1 y el 6, ¿me podrías ayudar a corregir los fallos?"
5. "¿Por qué deberia resolverlo fuera de la clase?"
6. "¿Podría implementar esta función dentro de esta otra función?"
7. "¿Por qué no me retorna lo que quiero esta función?"
8. "¿Qué es exactamente lo que me permite hacer esta función? ¿Y podría cambiar el último if?"

Nota adicional:
- El código final ha sido creado, revisado, reorganizado, compilado y probado localmente con el input correspondiente para cada reto por los integrantes del grupo antes de su subida al repositorio.




=============================================================

Herramienta empleada:
- Claude (Anthropic)

Propósito del uso:
1. Revisión del enfoque de los problemas del Advent of Code 2026:
   - Valoración de qué problemas encajaban mejor con cada técnica o estructura de datos vista en la asignatura. A partir de ese análisis elegimos el Día 7 para árboles y recursión.
2. Comprensión y verificación de conceptos:
   - Uso de struct, lectura del input con getline/stringstream y con ifstream, y paso de argumentos por línea de comandos (argc y argv).
3. Corrección y depuración del código:
   - Revisión del código del Día 7 escrito por nosotros, indicando los errores de compilación y de lógica para que los corrigiéramos.
   - Propuesta de cómo separar el código en ficheros y clases siguiendo el estilo de las prácticas.

Prompts principales utilizados:
1. "Tengo el siguiente código, sin generar código, ¿cómo mejoramos la estructura del programa?"
2. "¿Como podemos plantear los struct del código y cómo se utilizan después?"
3. "En leerInput, ¿cómo sabe qué archivo debe leer?"
4. "He hecho este código, ¿qué es lo que está mal y hay que cambiar?"
5. "¿Cómo se podría organizar el código en clases siguiendo la lógica de árbol que hemos visto en el curso?"
6. "¿Cómo puedo llegar a ver en el main si me meten una ruta con el archivo o este se llama de otra manera?"

Nota adicional:
- La lógica de resolución del Día 7 la programamos nosotros. Todo el código entregado ha sido revisado, comentado, compilado y probado por los integrantes del grupo.




=============================================================

Herramienta empleada:
- GitHub Copilot

Propósito del uso:
- Generación de algunos de los commits del repositorio.





