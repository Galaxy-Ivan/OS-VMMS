#ifndef LIST_H
#define LIST_H

#include <utility>
#include <cassert>

class List {
#define Null -1

public:
    List();
    List(int _capacity);
    ~List();
    int size() const;
    bool empty() const;
    int& front();
    int& back();
    void push_back(int x);
    void push_front(int x);
    void pop_back();
    void pop_front();
    bool isContain(int x);
    void erase(int x);
    void swap(List& rhs);
    friend void swap(List& a, List& b);

private:
    int capacity, sz;
    struct node {
        int x;
        int pre, nxt;
        node(int _x = 0) {
            x = _x;
            pre = nxt = Null;
        }
    };
    node* lis;
    int lisFront, lisBack, fre;
    int* dic;
};

#endif