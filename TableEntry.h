#ifndef TABLEENTRY_H
#define TABLEENTRY_H

#include <string>
#include <ostream>

template <typename V>
class TableEntry {
    public:
        std::string key;    // clave del par
        V value;            // valor del par

        // Entrada con clave "" y sin valor
        TableEntry() : key(""), value() {}

        // Entrada solo con clave (sin valor)
        TableEntry(std::string key) : key(key), value() {}

        // Entrada con el par clave->valor
        TableEntry(std::string key, V value) : key(key), value(value) {}

        // Dos entradas son iguales si tienen la misma clave (el valor no cuenta)
        friend bool operator==(const TableEntry<V> &te1, const TableEntry<V> &te2) {
            return te1.key == te2.key;
        }

        friend bool operator!=(const TableEntry<V> &te1, const TableEntry<V> &te2) {
            return !(te1 == te2);
        }

        // Orden por clave (orden lexicográfico de std::string), para el ABB
        friend bool operator<(const TableEntry<V> &te1, const TableEntry<V> &te2) {
            return te1.key < te2.key;
        }

        friend bool operator>(const TableEntry<V> &te1, const TableEntry<V> &te2) {
            return te1.key > te2.key;
        }

        friend std::ostream& operator<<(std::ostream &out, const TableEntry<V> &te) {
            out << "('" << te.key << "' => " << te.value << ")";
            return out;
        }
};

#endif
