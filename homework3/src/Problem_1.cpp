#include<iostream>
#include<cmath>
using namespace std;

template <class T> class Chain;
template <class T> class ChainIterator;
template <class T> class Polynomial;

template <class T>
class ChainNode {
    friend class Chain<T>;
    friend class ChainIterator<T>;
    friend class Polynomial<T>;
public:
    ChainNode() {};
    ChainNode(const T& data) {
        this->data = data;
    }
    ChainNode(const T& data, ChainNode<T>* link) {
        this->data = data;
        this->link = link;
    }
private:
    T data;
    ChainNode<T>* link;
};

template <class T>
class ChainIterator {
public:
    ChainIterator(ChainNode<T>* current) {
        this->current = current;
    }
    T& operator*() const {
        return current->data;
    }
    T* operator->() const {
        return &current->data;
    }
    ChainIterator<T>& operator++() {
        current = current->link;
        return *this;
    }
    ChainIterator<T> operator++(int) {
        ChainIterator<T> old = *this;
        current = current->link;
        return old;
    }
    bool operator!= (const ChainIterator<T>& c) const{
        return current != c.current;
    }
    bool operator== (const ChainIterator<T>& c) const{
        return current == c.current;
    }
private:
    ChainNode<T>* current;
};

template <class T>
class Chain {
    friend class Polynomial<T>;
public:
    typedef ChainIterator<T> iterator;

    Chain() {
        header = GetNode();
        header->link = header;
        last = header;
    }
    ~Chain() {
        Clear();
        RetNode(header);
        last = nullptr;
    }

    iterator Begin()const {
        return iterator(header->link);
    }
    iterator End() const {
        return iterator(header);
    }

    void InsertBack(const T& element) {
        ChainNode<T>* newNode = GetNode(element, header);
        last->link = newNode;
        last = newNode;
    }

    void Clear() {
        if (header->link != header) {
            ChainNode<T>* first = header->link;
            last->link = av;
            av = first;
            header->link = header;
            last = header;
        }
    }
    static ChainNode<T>* GetNode(const T& element = T(), ChainNode<T>* next=nullptr) {
        if (av != nullptr) {
            ChainNode <T>* node = av;
            av = av->link;
            node->data = element;
            node->link = next;
            return node;
        }
        return new ChainNode<T>(element, next);
    }
    static void RetNode(ChainNode<T>*& x) {
        x->link = av;
        av = x;
        x = nullptr;
    }
    void SetHeaderExp(int e) {
        header->data.exp = e;
    }
    void AddSortedTerm(const T& e) {//乘法排序儲存
        if (e.coef == 0)return;
        ChainNode<T>* prev = header;
        ChainNode<T>* curr = header->link;

        while (curr != header && curr->data.exp > e.exp) {
            prev = curr;
            curr = curr->link;
        }

        if (curr !=header && curr->data.exp == e.exp) {
            curr->data.coef += e.coef;
            if (curr->data.coef == 0) {
                prev->link = curr->link;
                if (curr == last) {
                    last = prev;
                }
                RetNode(curr);
            }
            return;
        }
        ChainNode<T>* newNode = GetNode(e, curr);
        prev->link = newNode;
        if (curr == header) {
            last = newNode;
        }
    }
private:
    ChainNode<T>* header;//頭
    ChainNode<T>* last;//尾
    static ChainNode<T>* av;//靜態可用串列
};

template<class T>
ChainNode<T>* Chain<T>::av = nullptr;

template<class T>
class Term {
    friend class Polynomial<T>;
public:
    T coef;
    int exp;
};

template <class T>
class Polynomial {
    friend istream& operator>>(istream& is, Polynomial<T>& x) {
        int n, e;
        T c;
        is >> n;
        for (int i = 0; i < n; i++) {
            is >> c >> e;
            if (e < 0) {
                cout << "輸入錯誤請重新輸入\n";
                i--;
            }
            else {
                Term<T> term;
                term.coef = c;
                term.exp = e;
                x.poly.InsertBack(term);
            }
        }
        return is;
    }
    friend ostream& operator<<(ostream& os, const Polynomial<T>& x) {
        auto it = x.poly.Begin();
        auto endit = x.poly.End();
        if (it==endit) {
            os << "0";
            return os;
        }
        if (it->exp == 0) {
            os << it->coef;
        }
        else {
            os << it->coef << "x^" << it->exp;
        }
        for (++it; it != endit; ++it){
            if (it->exp != 0) {
                if (it->coef > 0) {
                    os << " + " << it->coef << "x^" << it->exp;
                }
                else {
                    os << " - " << it->coef*(-1) << "x^" << it->exp;
                }
            }
            else {
                if (it->coef > 0) {
                    os << " + " << it->coef;
                }
                else {
                    os << " - " << it->coef*(-1);
                }
            }
        }
        return os;
    }
public:
    Polynomial() {//建構
        poly.SetHeaderExp(-1);
    }
    Polynomial(const Polynomial<T>& a) {//複製
        poly.SetHeaderExp(-1);
        for (auto it = a.poly.Begin(); it != a.poly.End(); ++it) {
            poly.InsertBack(*it);
        }
    }
    const Polynomial<T>& operator=(const Polynomial<T>& a) {//賦值
        if (this == &a)return *this;
        poly.Clear();
        poly.SetHeaderExp(-1);
        for (auto it = a.poly.Begin(); it != a.poly.End(); ++it) {
            poly.InsertBack(*it);
        }
        return *this;
    }
    ~Polynomial() {}//poly(Chain<Term<T>>)離開作用區時會呼叫~Chain()處理不需要再重複回收
    Polynomial<T> operator+(const Polynomial<T>& b) const {//+
        Polynomial<T> c;
        auto itA = poly.Begin(), endA = poly.End();
        auto itB = b.poly.Begin(), endB = b.poly.End();
        while (itA != endA && itB != endB) {
            if (itA->exp == itB->exp) {
                T sum = itA->coef + itB->coef;
                if (sum != 0) {
                    Term<T> term;
                    term.coef = sum;
                    term.exp = itA->exp;
                    c.poly.InsertBack(term);
                }
                ++itA;
                ++itB;
            }
            else if (itA->exp > itB->exp) {
                c.poly.InsertBack(*itA);
                ++itA;
            }
            else if (itA->exp < itB->exp) {
                c.poly.InsertBack(*itB);
                ++itB;
            }
        }
        while (itA != endA) {
            c.poly.InsertBack(*itA);
            ++itA;
        }
        while (itB != endB) {
            c.poly.InsertBack(*itB);
            ++itB;
        }
        return c;
    }
    Polynomial<T> operator-(const Polynomial<T>& b) const {//-
        Polynomial<T> d;
        auto itA = poly.Begin(), endA = poly.End();
        auto itB = b.poly.Begin(), endB = b.poly.End();
        while (itA != endA && itB != endB) {
            if (itA->exp == itB->exp) {
                T sum = itA->coef - itB->coef;
                if (sum != 0) {
                    Term<T> term;
                    term.coef = sum;
                    term.exp = itA->exp;
                    d.poly.InsertBack(term);
                }
                ++itA;
                ++itB;
            }
            else if (itA->exp > itB->exp) {
                d.poly.InsertBack(*itA);
                ++itA;
            }
            else if (itA->exp < itB->exp) {
                Term<T> term;
                term.coef = -(itB->coef);
                term.exp = itB->exp;
                d.poly.InsertBack(term);
                ++itB;
            }
        }
        while (itA != endA) {
            d.poly.InsertBack(*itA);
            ++itA;
        }
        while (itB != endB) {
            Term<T> term;
            term.coef = -(itB->coef);
            term.exp = itB->exp;
            d.poly.InsertBack(term);
            ++itB;
        }
        return d;
    }
    Polynomial<T> operator*(const Polynomial<T>& b) const {//*
        Polynomial<T> ride;
        for (auto itA = poly.Begin(), endA = poly.End(); itA != endA; ++itA) {
            for (auto itB = b.poly.Begin(), endB = b.poly.End(); itB != endB; ++itB) {
                T c = itA->coef * itB->coef;
                int e = itA->exp + itB->exp;
                if (c != 0) {
                    Term<T> term;
                    term.coef = c;
                    term.exp = e;
                    ride.poly.AddSortedTerm(term);
                }
            }
        }
        return ride;
    }
    float Eval(float x) const {
        float sum = 0;
        for (auto it = poly.Begin(), endit = poly.End(); it != endit; ++it) {
            sum += it->coef * powf(x, it->exp);
        }
        return sum;
    }
private:
    Chain<Term<T>> poly;
};
int main() {
    Polynomial<float> A,B;
    cout << "請輸入A有幾項(再輸入係數 指數):";
    cin >> A;
    cout << "請輸入B有幾項(再輸入係數 指數):";
    cin >> B;
    cout << "輸入x:";
    float x;
    cin >> x; 
    cout << "A:" << A << "\n";
    cout << "B:" << B << "\n";
    cout << "相加:" << A+B << "\n";
    cout << "相減:" << A-B << "\n";
    cout << "相乘:" << A*B << "\n";
    cout << "x帶入A:" << A.Eval(x) << "\n";
    cout << "x帶入B:" << B.Eval(x) << "\n";
    return 0;
}