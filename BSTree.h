#ifndef BSTREE_H
#define BSTREE_H

#include <ostream>
#include <stdexcept>
#include "BSNode.h"

template <typename T> 
class BSTree {
    private:
        int nelem;
        BSNode<T> *root;

        BSNode<T>* search(BSNode<T>* n, T e) const {
            if (n == nullptr) {
                throw std::runtime_error("No encontrado na´");
            }
            else if (n->elem > e){
                return search(n->left, e);
            }
            else if (n->elem < e){
                return search(n->right, e);
            }
            else {
                return n;
            }
        }

        BSNode<T>* insert(BSNode<T>* n, T e){
            if(n==nullptr){
                return new BSNode<T>(e);
            }
            else if(n->elem==e){
                throw std::runtime_error("El elemento ya existe");
            }
            else if(n->elem>e){
                n->left=insert(n->left,e);
            }
            else{
                n->right=insert(n->right,e);
            }
            return n;
        }

        BSNode<T>* remove(BSNode<T>* n, T e){
            if(n==nullptr){
                throw std::runtime_error("No encontrado na´");
            }
            else if(n->elem<e){
                n->right=remove(n->right,e);
            }
            else if(n-> elem>e){
                n->left=remove(n->left,e);
            }
            else{
                if (n->left!=nullptr && n->right!=nullptr){
                    n->elem=max(n->left);
                    n->left=remove_max(n->left);
                }else{
                    BSNode<T>* aux=n;
                    n=(n->left!=nullptr)? n->left:n->right;
                    delete aux;
                }
            }
            return n;
        }

        T max(BSNode<T>* n) const{
            if(n==nullptr){
                throw std::runtime_error("No encontrado na´");
            }
            else if(n->right!=nullptr){
                return max(n->right);
            }else{
                return n->elem;
            }
        }

        BSNode<T>* remove_max(BSNode<T>* n) {
            if (n->right == nullptr) {
                BSNode<T>* left_child = n->left;
                delete n;
                return left_child;
            } else {
                n->right = remove_max(n->right);
                return n;
            }
        }

        void delete_cascade(BSNode<T>* n){
            if(n!=nullptr){
                delete_cascade(n->left);
                delete_cascade(n->right);
                delete n;
            }
        }

    public:
        BSTree(){
            this->nelem=0;
            this->root=nullptr;
        }
        
        int size() const{
            return nelem;
        }


        //Buscador de elemento e
        T search(T e) const{
            BSNode<T>* node= search(root,e);
            return node->elem;
        }


        T operator[](T e) const{
            return search(e);
        }

        void insert(T e){
            root=insert(root,e);
            nelem++;
        }


        friend std::ostream& operator<<(std::ostream &out,const BSTree<T> &bst){
            bst.print_inorder(out, bst.root);
            return out;
        }

        void print_inorder(std::ostream &out,BSNode<T>* n) const{
            if(n!=nullptr){
                print_inorder(out,n->left);
                out<< n->elem<<" ";
                print_inorder(out,n->right);
            }
        }

        void remove(T e){
            root=remove(root,e);
            nelem--;
        }


        ~BSTree(){
            delete_cascade(root);
        }

};

#endif