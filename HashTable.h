#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "TableEntry.h"

#include "../PRA_2627_P1/ListLinked.h"  // ListLinked de la Práctica 1

template <typename V>
class HashTable: public Dict<V> {

    private:
        int n;                              // número de entradas
        int max;                            // número de cubetas
        ListLinked<TableEntry<V>>* table;   // array de cubetas (listas enlazadas)

        // Función hash: suma de los códigos ASCII de la clave, módulo max
        int h(std::string key) {
            int sum = 0;
            for (int i = 0; i < (int) key.size(); i++)
                sum += int(key.at(i));
            return sum % max;
        }

    public:
        HashTable(int size) {
            table = new ListLinked<TableEntry<V>>[size];
            n = 0;
            max = size;
        }

        ~HashTable() {
            delete[] table;     // cada ListLinked libera sus nodos en su destructor
        }

        int capacity() {
            return max;
        }

        void insert(std::string key, V value) override {
            int b = h(key);
            if (table[b].search(TableEntry<V>(key)) != -1)
                throw std::runtime_error("Key '" + key + "' already exists!");
            table[b].prepend(TableEntry<V>(key, value));
            n++;
        }

        V search(std::string key) override {
            int b = h(key);
            int pos = table[b].search(TableEntry<V>(key));   // compara solo la clave
            if (pos == -1)
                throw std::runtime_error("Key '" + key + "' not found!");
            return table[b].get(pos).value;
        }

        V remove(std::string key) override {
            int b = h(key);
            int pos = table[b].search(TableEntry<V>(key));
            if (pos == -1)
                throw std::runtime_error("Key '" + key + "' not found!");
            n--;
            return table[b].remove(pos).value;
        }

        int entries() override {
            return n;
        }

        V operator[](std::string key) {
            return search(key);
        }

        friend std::ostream& operator<<(std::ostream &out, const HashTable<V> &th) {
            out << "HashTable [entries: " << th.n << ", capacity: " << th.max << "]" << std::endl;
            out << "==============" << std::endl << std::endl;
            for (int i = 0; i < th.max; i++) {
                out << "== Cubeta " << i << " ==" << std::endl << std::endl;
                out << th.table[i] << std::endl << std::endl;
            }
            out << "==============" << std::endl;
            return out;
        }
};

#endif
