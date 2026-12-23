#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include <string>
#include <vector>
#include "Dict.h"
#include "TableEntry.h"
#include "ListLinked.h"

template <typename V>
class HashTable : public Dict<V> {
private:
    int n; // Numero actual de elementos almacenados
    int max; // Nmero de cubetas
    ListLinked<TableEntry<V>>* table; // Array de listas enlazadas 


    // Comprobamos si n es primo

    bool esPrimo(int num) const {
        if (num <= 1) return false;
        for (int i = 2; i <= num / 2; i++) {
            if (num % i == 0) return false;
        }
        return true;
    }


    // Devuelve el siguiente numero primo.
 
    int siguientePrimo(int num) const {
        if (num % 2 == 0) num++;
        while (!esPrimo(num)) num += 2;
        return num;
    }


    // Funcion hash por metodo de la division.
    
    int h(std::string key) const {
        int sum = 0;
        for (size_t i = 0; i < key.length(); ++i) {
            sum += int(key.at(i));
        }
        return sum % max;
    }

public:


    // Constructor.

    HashTable(int size) : n(0) {
        this->max = siguientePrimo(size);
        this->table = new ListLinked<TableEntry<V>>[max];
    }


    // Destructor.

    ~HashTable() override {
        delete[] table;
    }

    int capacity() const {
        return max;
    }

    int entries() override {
        return n;
    }

    V operator[](std::string key) {
        return search(key);
    }

    void insert(std::string key, V value) override {
        int index = h(key);
        int pos = table[index].search(TableEntry<V>(key));
        if (pos != -1) {
            throw std::runtime_error("Key '" + key + "' already exists!");
        }
        table[index].prepend(TableEntry<V>(key, value));
        n++;
    }

    V search(std::string key) override {
        int index = h(key);
        int pos = table[index].search(TableEntry<V>(key));
        if (pos == -1) {
            throw std::runtime_error("Key '" + key + "' not found!");
        }
        return table[index].get(pos).value;
    }

    V remove(std::string key) override {
        int index = h(key);
        int pos = table[index].search(TableEntry<V>(key));
        if (pos == -1) {
            throw std::runtime_error("Key '" + key + "' not found!");
        }
        V value = table[index].get(pos).value;
        table[index].remove(pos);
        n--;
        return value;
    }
    

    // Devuelve todas las entradas de la tabla para usarlas fuera de la clase.

    std::vector<TableEntry<V>> getAllEntries() const {
        std::vector<TableEntry<V>> result;
        for (int i = 0; i < max; ++i) {
            for (int j = 0; j < table[i].size(); ++j) {
                result.push_back(table[i].get(j));
            }
        }
        return result;
    }

    friend std::ostream& operator<<(std::ostream &out, const HashTable<V> &th) {
        out << "HashTable [entries: " << th.n << ", capacity: " << th.max << "]\n";
        out << "==============\n\n";
        for (int i = 0; i < th.max; ++i) {
            out << "== Cubeta " << i << " ==\n\n";
            out << th.table[i] << "\n\n";
        }
        out << "==============\n";
        return out;
    }
};

#endif