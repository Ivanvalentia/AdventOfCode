#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <stdexcept>
#include "Headers/HashTable.h"


// Recibe las entradas y multiplica los 3 IDs mas repetidos.

long long multiplicarTop3(const std::vector<TableEntry<int>>& entradas) {
    TableEntry<int> top1("", 0), top2("", 0), top3("", 0);

    for (const TableEntry<int>& actual : entradas) {
        if (actual.value > top1.value) {
            top3 = top2;
            top2 = top1;
            top1 = actual;
        } else if (actual.value > top2.value) {
            top3 = top2;
            top2 = actual;
        } else if (actual.value > top3.value) {
            top3 = actual;
        }
    }

    return std::stoll(top1.key) * std::stoll(top2.key) * std::stoll(top3.key);
}

int main() {
    std::ifstream archivo("input.txt");
    if (!archivo.is_open()) {
        std::cerr << "Error: No se pudo abrir input.txt\n";
        return 1;
    }

    // Pasamos 1000 como tamaño.
    // El constructor de HashTable lo ajustara automaticamente al siguiente numero primo.

    HashTable<int> frecuencias(1000);

    std::string id;
    while (archivo >> id) {
        try {

            // Si ya esta este ID, aumentamos su frecuencia en 1.

            int count = frecuencias.search(id);
            frecuencias.remove(id);
            frecuencias.insert(id, count + 1);

        } catch (const std::runtime_error&) {

            // Si hay excepcion no hay este ID, asi que lo insertamos.

            frecuencias.insert(id, 1);
        }
    }
    archivo.close();


    // Resolvemos el problema fuera de la clase.

    std::vector<TableEntry<int>> todas = frecuencias.getAllEntries();
    long long resultado = multiplicarTop3(todas);

    std::cout << "\nResultado: " << resultado << "\n";
    return 0;
}