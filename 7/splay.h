/*
 * splay.h
 *
 *  Created on: 8/11/2026
 *  Author: Daniel Cortizo
 */

#ifndef SPLAY_H_
#define SPLAY_H_

#include <iostream>
#include <sstream>
#include <string>

using namespace std;

template <class T> class SplayTree;

template <class T>
class SplayNode {
private:
    T elem;
    SplayNode<T> *left_child;
    SplayNode<T> *right_child;
    SplayNode<T> *parent_node;

    SplayNode<T>* rotateRight(SplayNode<T>*);
    SplayNode<T>* rotateLeft(SplayNode<T>*);

public:
    SplayNode(T);
    SplayNode(T, SplayNode<T>*, SplayNode<T>*, SplayNode<T>*);

    SplayNode<T>* splayNode(SplayNode<T>*, SplayNode<T>*);
    SplayNode<T>* insertNode(T);
    SplayNode<T>* searchNode(T);
    SplayNode<T>* deleteNode(T);

    void traverseInorder(stringstream&, bool&) const;
    void traversePreorder(stringstream&, bool&) const;

    friend class SplayTree<T>;
};

template <class T>
SplayNode<T>::SplayNode(T num) {
    elem = num;
    left_child = 0;
    right_child = 0;
    parent_node = 0;
}

template <class T>
SplayNode<T>::SplayNode(T num, SplayNode<T> *l, SplayNode<T> *r, SplayNode<T> *p) {
    elem = num;
    left_child = l;
    right_child = r;
    parent_node = p;
}

template <class T>
SplayNode<T>* SplayNode<T>::rotateRight(SplayNode<T> *pivot) {
    SplayNode<T> *child = pivot->left_child;
    pivot->left_child = child->right_child;

    if (child->right_child != 0) {
        child->right_child->parent_node = pivot;
    }

    child->right_child = pivot;
    child->parent_node = pivot->parent_node;
    pivot->parent_node = child;

    if (child->parent_node != 0) {
        if (child->parent_node->left_child == pivot) {
            child->parent_node->left_child = child;
        } else {
            child->parent_node->right_child = child;
        }
    }
    return child;
}

template <class T>
SplayNode<T>* SplayNode<T>::rotateLeft(SplayNode<T> *pivot) {
    SplayNode<T> *child = pivot->right_child;
    pivot->right_child = child->left_child;

    if (child->left_child != 0) {
        child->left_child->parent_node = pivot;
    }

    child->left_child = pivot;
    child->parent_node = pivot->parent_node;
    pivot->parent_node = child;

    if (child->parent_node != 0) {
        if (child->parent_node->left_child == pivot) {
            child->parent_node->left_child = child;
        } else {
            child->parent_node->right_child = child;
        }
    }
    return child;
}

template <class T>
SplayNode<T>* SplayNode<T>::splayNode(SplayNode<T> *root_node, SplayNode<T> *curr) {
    while (curr->parent_node != 0) {
        SplayNode<T> *dad = curr->parent_node;

        if (dad == root_node) {
            if (dad->left_child == curr) {
                rotateRight(dad);
            } else {
                rotateLeft(dad);
            }
        } else {
            SplayNode<T> *grand = dad->parent_node;
            bool currIsLeft = (dad->left_child == curr);
            bool dadIsLeft = (grand->left_child == dad);

            if (currIsLeft && dadIsLeft) {
                rotateRight(grand);
                rotateRight(dad);
            } else if (!currIsLeft && !dadIsLeft) {
                rotateLeft(grand);
                rotateLeft(dad);
            } else if (currIsLeft && !dadIsLeft) {
                rotateRight(dad);
                rotateLeft(grand);
            } else {
                rotateLeft(dad);
                rotateRight(grand);
            }
        }
    }
    return curr;
}

template <class T>
SplayNode<T>* SplayNode<T>::insertNode(T num) {
    if (num < elem) {
        if (left_child == 0) {
            left_child = new SplayNode<T>(num, 0, 0, this);
            return left_child;
        }
        return left_child->insertNode(num);
    } else {
        if (right_child == 0) {
            right_child = new SplayNode<T>(num, 0, 0, this);
            return right_child;
        }
        return right_child->insertNode(num);
    }
}

template <class T>
SplayNode<T>* SplayNode<T>::searchNode(T num) {
    if (num < elem && left_child != 0) {
        return left_child->searchNode(num);
    }
    if (num > elem && right_child != 0) {
        return right_child->searchNode(num);
    }
    return this;
}

template <class T>
SplayNode<T>* SplayNode<T>::deleteNode(T num) {
    SplayNode<T> *target = 0;
    SplayNode<T> *replacement = 0;

    if (num < elem && left_child != 0) {
        if (left_child->elem == num) {
            target = left_child;
            if (target->right_child != 0) {
                replacement = target->right_child;
                replacement->parent_node = this;
            } else if (target->left_child != 0) {
                replacement = target->left_child;
                replacement->parent_node = this;
            }
            left_child = replacement;
            delete target;
            return this;
        }
        return left_child->deleteNode(num);
    }

    if (num > elem && right_child != 0) {
        if (right_child->elem == num) {
            target = right_child;
            if (target->right_child != 0) {
                replacement = target->right_child;
                replacement->parent_node = this;
            } else if (target->left_child != 0) {
                replacement = target->left_child;
                replacement->parent_node = this;
            }
            right_child = replacement;
            delete target;
            return this;
        }
        return right_child->deleteNode(num);
    }

    return this;
}

template <class T>
void SplayNode<T>::traverseInorder(stringstream &out, bool &first) const {
    if (left_child != 0) {
        left_child->traverseInorder(out, first);
    }
    if (!first) {
        out << " ";
    }
    out << elem;
    first = false;
    if (right_child != 0) {
        right_child->traverseInorder(out, first);
    }
}

template <class T>
void SplayNode<T>::traversePreorder(stringstream &out, bool &first) const {
    if (!first) {
        out << " ";
    }
    out << elem;
    first = false;
    if (left_child != 0) {
        left_child->traversePreorder(out, first);
    }
    if (right_child != 0) {
        right_child->traversePreorder(out, first);
    }
}

template <class T>
class SplayTree {
private:
    SplayNode<T> *tree_root;

public:
    SplayTree();
    bool find(T);
    void add(T);
    void remove(T);
    string inorder() const;
    string preorder() const;
};

template <class T>
SplayTree<T>::SplayTree() {
    tree_root = 0;
}

template <class T>
bool SplayTree<T>::find(T num) {
    if (tree_root == 0) {
        return false;
    }
    SplayNode<T> *nodeFound = tree_root->searchNode(num);
    tree_root = tree_root->splayNode(tree_root, nodeFound);
    return (tree_root->elem == num);
}

template <class T>
void SplayTree<T>::add(T num) {
    if (tree_root == 0) {
        tree_root = new SplayNode<T>(num);
        return;
    }
    SplayNode<T> *inserted = tree_root->insertNode(num);
    tree_root = tree_root->splayNode(tree_root, inserted);
}

template <class T>
void SplayTree<T>::remove(T num) {
    if (tree_root == 0) {
        return;
    }
    SplayNode<T> *parentRef = tree_root->deleteNode(num);
    tree_root = tree_root->splayNode(tree_root, parentRef);
}

template <class T>
string SplayTree<T>::inorder() const {
    stringstream out;
    out << "[";
    if (tree_root != 0) {
        bool first = true;
        tree_root->traverseInorder(out, first);
    }
    out << "]";
    return out.str();
}

template <class T>
string SplayTree<T>::preorder() const {
    stringstream out;
    out << "[";
    if (tree_root != 0) {
        bool first = true;
        tree_root->traversePreorder(out, first);
    }
    out << "]";
    return out.str();
}

#endif /* SPLAY_H_ */
