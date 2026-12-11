#pragma once
/*
  dlist.hpp
  Doubly-linked lists of ints
 */
#include <vector>

/* dlist
   Doubly-linked list class. 
*/
class dlist {
  public:
    struct node
    {
        int value;
        node* next;
        node* prev;
    };
  
    /* head(), tail()
       Returns the head/tail nodes of the list. These functions are provided
       for you.
    */
    node* head() const { return hd; }
    node* tail() const { return tl; }

    /* constructor
       You do not need to add any code to the constructor, since lists start
       as empty.
    */
    dlist() { }

    // **************** Implement ALL the following functions ****************

    /* destructor
       Delete all nodes in the list.

       Must run in O(n) time.
    */
   
~dlist() {
    node* current = hd;

    while (current != nullptr) {
        node* nextNode = current->next;
        delete current;
        current = nextNode;
    }

    hd = nullptr;
    tl = nullptr;
}
    dlist(const dlist& original) {
    node* current = original.hd;

    while (current != nullptr) {
        push_back(current->value);
        current = current->next;
    }
}

    dlist& operator=(const dlist& original) {
    if (this == &original) {
        return *this;
    }

    // Delete existing nodes
    while (hd != nullptr) {
        pop_front();
    }

    // Copy nodes from the original list
    node* current = original.hd;

    while (current != nullptr) {
        push_back(current->value);
        current = current->next;
    }

    return *this;
}

   
node* at(int i) const {
    if (hd == nullptr) {
        return nullptr;
    }

    if (i < 0) {
        return hd;
    }

    node* current = hd;
    int index = 0;

    while (current->next != nullptr && index < i) {
        current = current->next;
        index++;
    }

    return current;
}



void insert(node* a, int value) {
    node* newNode = new node;
    newNode->value = value;

    if (a == nullptr) {
        newNode->prev = nullptr;
        newNode->next = hd;

        if (hd != nullptr) {
            hd->prev = newNode;
        } else {
            tl = newNode;
        }

        hd = newNode;n
        return;
    }

    newNode->prev = a;
    newNode->next = a->next;

    if (a->next != nullptr) {
        a->next->prev = newNode;
    } else {
        tl = newNode;
    }

    a->next = newNode;
}

void erase(node* which) {
    if (which == nullptr) return;

    // Connect the previous node to the next node
    if (which->prev != nullptr) {
        which->prev->next = which->next;
    } else {
        hd = which->next;  // Head removal 
    }

    // Connect the next node to the prev node
    if (which->next != nullptr) {
        which->next->prev = which->prev;
    } else {
        tl = which->prev;  // Tail removal
    }

    delete which;
}

    void erase(int i) {
        node* target = at(i);
        erase(target);
    };

   void remove(int x) {
    node* current = hd;

    while (current != nullptr) {
        if (current->value == x) {
            erase(current);
            return;
        }

        current = current->next;
    }
}
    void push_back(int value) {
        insert(tl, value);
    };

    void push_front(int value){
        insert(nullptr, value);
    }
   
    void pop_front() {
        erase(hd);
    };

    void pop_back() {
        erase(tl);
    };

    int size() const {
    int count = 0;
    node* current = hd;

    while (current != nullptr) {
        count++;
        current = current->next;
    }

    return count;
}

   bool empty() const {
    return hd == nullptr;
}

std::vector<int> to_vector() const {
    std::vector<int> result;
    node* current = hd;

    while (current != nullptr) {
        result.push_back(current->value);
        current = current->next;
    }

    return result;
}

  private:
    node* hd = nullptr; // Pointer to the first node
    node* tl = nullptr; // Pointer to the last node

    // Add any other private members you need
};