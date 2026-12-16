#ifndef DICT_H
#define DICT_H

#include <string>

template <typename V>
class Dict {
    public:
        // Inserta key->value. Lanza std::runtime_error si key ya existe
        virtual void insert(std::string key, V value) = 0;

        // Devuelve el valor asociado a key. Lanza std::runtime_error si no existe
        virtual V search(std::string key) = 0;

        // Elimina key->value y devuelve value. Lanza std::runtime_error si no existe
        virtual V remove(std::string key) = 0;

        // Número de entradas del diccionario
        virtual int entries() = 0;

        virtual ~Dict() = default;
};

#endif
