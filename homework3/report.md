# 41443113

# 作業一

## 解題說明
實作多項式抽象資料型態，並使用帶標頭節點的環狀串列儲存多項式各項，並使用迭代器走訪。
### 解題策略
1. 建立ChainNode<T>、ChainIterator<T>、Chain<T>、Term<T>、Polynomial<T>模板類別，並以帶有標頭節點的環狀串列儲存多項是各項。
2. 在Chain中建立header與last雙指標，並透過靜態空間串列(av)搭配GetNode()與RetNode()回收與重複利用節點使程式更有效率。
3. 實作Polynomial<T>的建構子、複製建構子、賦值運算子、解構子，確保深層拷貝與串列節點正確回收。
4. 多載operator>>讀取項數與各系數、指數，並多載operator<<依指數大小輸出。
5. 實作operator+與operator-同時走訪兩多項式，同次方相加減插入，不同次方依序插入。
6. 實作operator*以雙迴圈計算乘積，依指數排序插入，同次方係數合併，若係數合併為零移除節點。
7. 實作Eval走訪所有項數，將其係數乘上x的指數並回傳。
8. 在主程式中建立Polynomial物件測試輸出入、加減乘與求值。
## 程式實作
以下為主要程式碼：
```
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
```
## 效能分析
1. 加法函式(operator+)
   
   時間複雜度:O(M+N):A有M項、B有N項，每次最少推進一個迭代器最多執行M+N次。
   
   空間複雜度:O(M+N):建立多項式c最多包涵M+N個非零項。
2. 減法函式(operator-)

   時間複雜度:O(M+N)A有M項、B有N項，每次最少推進一個迭代器最多執行M+N次。

   空間複雜度:O(M+N):建立多項式c最多包涵M+N個非零項。
3. 乘法函式(operator*)

   時間複雜度:O(M^2*N^2):雙迴圈會產生M*N項，每一項都需要在結果串列裡依遞減插入或合併，當項數接近MN時收尋就需要O(MN)，累積就需要O(M^2*N^2)。

   空間複雜度:O(M*N)最多可能產生M * N個非零項。
4. 代入求值(Eval(float x))

   時間複雜度:O(N):假設多項式有N項，逐一走訪並執行powf次方計算，若將次方計算視作常數時間，那麼時間複雜度為O(N)。

   空間複雜度:O(1):指使用sum，迭代器與少數區域變數進行累加，不需要而外配置空間。
5. 節點配置與回收(GetNode、RetNode、Clear)

   時間複雜度:O(1):GetNode從av頭部取出節點、RetNode將單一節點插回av頭部、以及Clear利用header與last指標一次將整串接回av，都只需使用常數時間O(1)。

   空間複雜度:O(1):指標重新接回只使用固定數量的暫存指標變數，回收的節點會包留在av串列當中重複利用，不增加額外空間。
6. 輸入運算子多載(operator>>)

   時間複雜度:O(X):讀入x組係數與指數資料，檢查是否為負指數後呼叫InsertBack插入單次O(1)。

   空間複雜度:O(X):依照輸入X個非零項建立串列節點儲存在多項式中。
7. 輸出運算子多載(operator<<)

   時間複雜度:O(N):透過迭代器由Begin()走到End()，走訪N個節點並依照正負號與指數是否為零列印出來。

   空間複雜度:O(1):只使用迭代器與os不需要額外的動態記憶。
8. 總結:

   時間複雜度:O(N^4):以最大量的乘法為基準假設倆多項式都N項，相乘N^2，走訪插入也N^2，就需要O(N^4)。

   空間複雜度:O(N^2):以最大量的乘法為基準假設倆多項式都N項，相乘最壞情況下產生N^2項，也就需要O(N^2)。
## 測試與驗證

### 測試案例

|   測試案例   | 	  輸入參數  		|		 預期輸出 		| 	   實際輸出 		|
|-------------|---------------------|-----------------------|-------------------|
| 加法測試     | 2\n2 5 4 3\n2\n4 6 1.6 0\n1	| 相加: 4x^6 + 2x^5 + 4x^3 + 1.6| 相加:4x^6 + 2x^5 + 4x^3 + 1.6|
| 乘法測試     | 2\n2 3 2 2\n2\n2 1 2 0\n1  	| 相乘:4x^4 + 8x^3 + 4x^2 | 相乘:4x^4 + 8x^3 + 4x^2 |
| 求值測試     | 2\n2 6 2 4\n2\n1 3 1.2 1\n2	| x帶入A:160  			| x帶入A:160        	|
| 負指數測試   | 2\n 0 4 1.3 -1\n    	| 輸入錯誤請重新輸入		| 輸入錯誤請重新輸入	|
### 編譯與執行指令
```shell
$g++ Problem_1.cpp --std=c++11 -o Problem_1.exe
$.\Problem_1.exe
請輸入A有幾項(再輸入係數 指數):2
1 6 5 3
請輸入B有幾項(再輸入係數 指數):2
4 3 5 1
輸入x:2
A:1x^6 + 5x^3
B:4x^3 + 5x^1
相加:1x^6 + 9x^3 + 5x^1
相減:1x^6 + 1x^3 - 5x^1
相乘:4x^9 + 5x^7 + 20x^6 + 25x^4
x帶入A:104
x帶入B:42
```
## 申論及開發報告
這次開發過程當中最大的收穫是學會了把環狀連結串列、迭代器與可用空間回(av)整合進了同一個抽象資料型態當中，透過header與last雙指標，尾端插入以及回收都能夠只使用O(1)的時間，也避免了每次清空和加減乘都需要重新向系統申請記憶體。
### 實作與除錯階段遇到:
模板與存取權限問題:在編譯時，多層模板(Polynomial<T>、Chain<Term<T>>、ChainNode<T>)直接跨層存取private容易觸發報錯，將header相關操作從Polynomial<T>交由Chain<T>處理後，成功解決問題。
指數遞減順序、係數為0時的節點移除與last指標移動。
### 未來可改進的部分
1. 改進operator>>，目前只能檢查指數是否為負的未來能將其修正成能夠將輸入的資料自行由大到小排序好，不用使用者先將資料排好再輸入。
2. 改進operator>>的防呆，輸入係數0時仍會將其存入串列當中，雖不影響後續加減乘但仍會占用空間。
3. 拆分標頭檔，現在Polynomial<T>、Chain<Term<T>>、ChainNode<T>、main()都寫在同一個cpp裡面未來可將其拆分成單獨的標頭檔，如Polynomial.h、Chain.h、main()等。
