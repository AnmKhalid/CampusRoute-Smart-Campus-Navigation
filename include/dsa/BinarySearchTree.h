#pragma once
#include <cstddef>
#include <utility>

namespace campusroute::dsa {

template <typename Key, typename Value>
class BinarySearchTree {
    struct Node { Key key; Value value; Node* left; Node* right; Node(const Key& k,const Value& v):key(k),value(v),left(nullptr),right(nullptr){} };
    Node* root_{nullptr}; std::size_t size_{0};
    static void destroy(Node* n) { if (!n) return; destroy(n->left); destroy(n->right); delete n; }
    Node* insertNode(Node* n,const Key& k,const Value& v,bool& inserted) {
        if (!n) { inserted=true; return new Node(k,v); }
        if (k < n->key) n->left=insertNode(n->left,k,v,inserted);
        else if (n->key < k) n->right=insertNode(n->right,k,v,inserted);
        else { n->value=v; }
        return n;
    }
    static Node* minNode(Node* n) { while (n && n->left) n=n->left; return n; }
    Node* eraseNode(Node* n,const Key& k,bool& removed) {
        if (!n) return nullptr;
        if (k < n->key) n->left=eraseNode(n->left,k,removed);
        else if (n->key < k) n->right=eraseNode(n->right,k,removed);
        else {
            removed=true;
            if (!n->left) { Node* r=n->right; delete n; return r; }
            if (!n->right) { Node* l=n->left; delete n; return l; }
            Node* s=minNode(n->right); n->key=s->key; n->value=s->value;
            bool dummy=false; n->right=eraseNode(n->right,s->key,dummy);
        }
        return n;
    }
    template <typename F> static void inorderNode(Node* n,F f) { if(!n)return; inorderNode(n->left,f); f(n->key,n->value); inorderNode(n->right,f); }
public:
    BinarySearchTree()=default; ~BinarySearchTree(){destroy(root_);}
    BinarySearchTree(const BinarySearchTree&)=delete; BinarySearchTree& operator=(const BinarySearchTree&)=delete;
    bool insert(const Key& k,const Value& v){bool inserted=false;root_=insertNode(root_,k,v,inserted);if(inserted)++size_;return inserted;}
    bool erase(const Key& k){bool removed=false;root_=eraseNode(root_,k,removed);if(removed)--size_;return removed;}
    Value* find(const Key& k){Node* n=root_;while(n){if(k<n->key)n=n->left;else if(n->key<k)n=n->right;else return &n->value;}return nullptr;}
    const Value* find(const Key& k)const{Node* n=root_;while(n){if(k<n->key)n=n->left;else if(n->key<k)n=n->right;else return &n->value;}return nullptr;}
    template<typename F> void inorder(F f)const{inorderNode(root_,f);}
    void clear() noexcept { destroy(root_); root_=nullptr; size_=0; }
    std::size_t size()const noexcept{return size_;}
};

} // namespace campusroute::dsa
