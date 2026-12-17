#ifndef TABLEENTRY_H
#define TABLEENTRY_H

#include <string>
#include <ostream>

using namespace std;

template <typename V> 
class TableEntry {
    public:
        string key;
        V value;

        //Constructores
        TableEntry(){
            this->key="";
        }
        TableEntry(string key){
            this->key=key;
        }
        TableEntry(string key,V value){
            this->key=key;
            this->value=value;
        }

        //Métodos
        friend bool operator==(const TableEntry<V> &te1,
            const TableEntry<V> &te2){
                return te1.key==te2.key;
            }
        
        friend bool operator!=(const TableEntry<V> &te1,
            const TableEntry<V> &te2){
                return te1.key!=te2.key;
            }
            
        friend std::ostream& operator<<(std::ostream &out,
            const TableEntry<V> &te){
                out<<"Clave: " << te.key << " Valor: " << te.value;
                return out;
            }

        friend bool operator<(const TableEntry<V> &te1, const TableEntry<V> &te2){
            if(te1.key<te2.key){
                return true;
            }
            return false;
                
        }
        friend bool operator>(const TableEntry<V> &te1, const TableEntry<V> &te2){
            if(te1.key>te2.key){
                return true;
            }
            return false;
        }
};

#endif
