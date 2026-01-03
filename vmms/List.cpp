#include "List.h"

List::List() {
    capacity = 0;
    sz = 0;
    lis = nullptr;
    dic = nullptr;
    lisFront = Null;
    lisBack = Null;
    fre = Null;
}

List::List(int _capacity) {
    assert(_capacity > 0);
    capacity = _capacity;
    sz = 0;
    lis = new node[capacity + 1];
    dic = new int[capacity];
    fre = 0;
    for (int i = 0; i < capacity; ++i) {
        dic[i] = Null;
    }

    for (int i = 0; i < capacity + 1; ++i) {
        lis[i].nxt = ((i + 1 < capacity + 1) ? i + 1 : Null);
        lis[i].pre = i - 1;  // lis[i].pre = ((i - 1 >= 0) ? i - 1 : -1);
    }  // 将所有的连进 fre
    lisFront = Null;  // fre 只关心储存，lis 关心头尾
    lisBack = Null;
}

List::~List() {
    delete[] lis;
    delete[] dic;
}

int List::size() const {
    return sz;
}

bool List::empty() const
{
    return sz == 0;
}

int& List::front()
{
    assert(sz > 0);
    return lis[lisFront].x;
}

int& List::back()
{
    assert(sz > 0);
    return lis[lisBack].x;
}

void List::push_back(int x) {
    assert(sz < capacity);
    assert(0 <= x && x < capacity);
    assert(dic[x] == Null);
    ++sz;
    if (lisBack == Null) {
        lisFront = lisBack = fre;
        fre = lis[fre].nxt;
        lis[fre].pre = Null;
        lis[lisBack] = node(x);
    }
    else {
        lis[lisBack].nxt = fre;
        lis[fre].pre = lisBack;
        fre = lis[fre].nxt;
        lis[fre].pre = Null;
        lisBack = lis[lisBack].nxt;
        lis[lisBack].nxt = Null;
        lis[lisBack].x = x;
    }
    dic[x] = lisBack;
}

void List::push_front(int x) {
    assert(sz < capacity);
    assert(0 <= x && x < capacity);
    assert(dic[x] == Null);
    ++sz;
    if (lisFront == Null) {
        lisFront = lisBack = fre;
        fre = lis[fre].nxt;
        lis[fre].pre = Null;
        lis[lisFront] = node(x);
    }
    else {
        int temp = lis[fre].nxt;
        lis[lisFront].pre = fre;
        lis[fre].nxt = lisFront;
        lisFront = fre;
        fre = temp;
        lis[fre].pre = Null;
        lis[lisFront].pre = Null;
        lis[lisFront].x = x;
    }
    dic[x] = lisFront;
}

void List::pop_back() {
    assert(sz > 0);
    --sz;
    dic[lis[lisBack].x] = Null;
    lis[lisBack].nxt = fre;
    lis[fre].pre = lisBack;
    fre = lisBack;
    lisBack = lis[lisBack].pre;
    lis[fre].pre = Null;
    if (lisBack != Null)
        lis[lisBack].nxt = Null;
    else
        lisFront = Null;
}

void List::pop_front() {
    assert(sz > 0);
    --sz;
    dic[lis[lisFront].x] = Null;
    int oldFront = lisFront;
    lisFront = lis[lisFront].nxt;
    lis[oldFront].pre = Null;
    lis[oldFront].nxt = fre;
    lis[fre].pre = oldFront;
    fre = oldFront;
    if (lisFront != Null)
        lis[lisFront].pre = Null;
    else
        lisBack = Null;
}

bool List::isContain(int x) {
    return dic[x] != Null;
}

void List::erase(int x) {
    if (!isContain(x))
        return;
    int pos = dic[x];
    if (pos == lisFront)
        pop_front();
    else if (pos == lisBack)
        pop_back();
    else {
        --sz;
        dic[x] = Null;
        int l = lis[pos].pre, r = lis[pos].nxt;
        lis[l].nxt = r;
        lis[r].pre = l;
        lis[pos].pre = Null;
        lis[pos].nxt = fre;
        lis[fre].pre = pos;
        fre = pos;
    }
}

void List::swap(List& rhs) {
    using std::swap;

    swap(capacity, rhs.capacity);
    swap(sz, rhs.sz);
    swap(lis, rhs.lis);
    swap(lisFront, rhs.lisFront);
    swap(lisBack, rhs.lisBack);
    swap(fre, rhs.fre);
    swap(dic, rhs.dic);
}

void swap(List& a, List& b) {
    using std::swap;

    swap(a.capacity, b.capacity);
    swap(a.sz, b.sz);
    swap(a.lis, b.lis);
    swap(a.lisFront, b.lisFront);
    swap(a.lisBack, b.lisBack);
    swap(a.fre, b.fre);
    swap(a.dic, b.dic);
}