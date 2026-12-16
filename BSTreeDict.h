#ifndef BSTREEDICT_H
#define BSTREEDICT_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "BSTree.h"
#include "TableEntry.h"

template <typename V>
class BSTreeDict: public Dict<V> {

    private:
        BSTree<TableEntry<V>>* tree;    // ABB de pares clave->valor (ordenados por clave)

    public:
        BSTreeDict() {
            tree = new BSTree<TableEntry<V>>();
        }

        ~BSTreeDict() {
            delete tree;    // el destructor de BSTree libera todos los nodos
        }

        void insert(std::string key, V value) override {
            tree->insert(TableEntry<V>(key, value));        // lanza si la clave ya existe
        }

        V search(std::string key) override {
            return tree->search(TableEntry<V>(key)).value;  // compara solo la clave
        }

        V remove(std::string key) override {
            V value = search(key);                          // lanza si no existe
            tree->remove(TableEntry<V>(key));
            return value;
        }

        int entries() override {
            return tree->size();
        }

        V operator[](std::string key) {
            return search(key);
        }

        friend std::ostream& operator<<(std::ostream &out, const BSTreeDict<V> &bs) {
            out << *bs.tree;
            return out;
        }
};

#endif
