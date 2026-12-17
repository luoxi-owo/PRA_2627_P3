#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "TableEntry.h"

#include "../PRA_2627_P1/ListLinked.h"  // ¡ADAPTA A TU RUTA!

using namespace std;

template <typename V>
class HashTable: public Dict<V> {

    private:
        int n;
        int max;
        ListLinked<TableEntry<V>>* table;
        int h(string key){
            int suma=0;
            for(int i=0;i<key.length();i++){
                char c=key.at(i); //Recorre la cadena key como si fuera un vector obteniendo lo q hay en i pos
                suma+=int(c); //Convierte el caracter a numero ASCII
            }
            return suma%max;
        }
    public:
        //Consutructores
        HashTable(int size){
            this->n=0;
            this->max=size;
            table=new ListLinked<TableEntry<V>>[max];
        }

        //Destructor
        ~HashTable(){
            delete[] table;
        }
        
        int capacity(){
            return max;
        }
        
        V operator[](string key){
            return search(key);
            }

        friend std::ostream& operator<<(std::ostream &out, 
            const HashTable<V> &ht){
                out<<"Nº entradas: " << ht.n << "Capacidad: " << ht.max <<endl;
                for(int i=0;i<ht.max;i++){
                    out<<"Cubeta: "<< i << ":" << ht.table[i] << endl;
                }
                return out;
            }
        
            void insert(std::string key, V value) override {
                int index = h(key);
                if (table[index].search(TableEntry<V>(key)) != -1) {
                    throw std::runtime_error("La key ya existe");
                }
                table[index].append(TableEntry<V>(key, value));
                n++;
            }

            V search(string key)override{
                int index=h(key);
                ListLinked<TableEntry<V>>& bucket=table[index];
                for(int i=0;i<bucket.size();i++){
                    if(bucket[i].key==key){
                        return bucket[i].value;
                    }
                }
                throw std::runtime_error("No existe el key");
            }

            V remove(string key)override{
                int index=h(key);
                ListLinked<TableEntry<V>>& bucket=table[index];
                for(int i=0;i<bucket.size();i++){

                    if(bucket[i].key==key){
                        V entry=bucket[i].value;
                        bucket.remove(i);
                        n--;
                        return entry;
                    }
                }
                throw std::runtime_error("No existe el key");
            }

            int entries()override{
                return n;
            }


};

#endif