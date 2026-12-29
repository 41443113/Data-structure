# 41443113

# 作業一

## 解題說明
實作稀疏矩陣抽象資料型態，使用帶共用標頭節點的環狀串列儲存非零資料(row,col,value)，並透過靜態可用空間串列av回收重複利用。
### 解題策略
1. 定義Triple結構與MatrixNode節點類別，包含紀錄是否為頭isHead、橫向指標right、縱向指標down、標頭環狀指標next與資料entry。
2. 在Matrix中以headnode作為總標頭，讓headnode->right指向H0，個標頭next依序串接最後一個指回headnode，每一列依照right、每一欄依照down形成環狀串列。
3. 實作靜態可用空間GetNode()、RetNode()，搭配Matrix()、Clear()、~Matrix() 回收節點再利用。
4. 實作深拷貝建構子Matrix(const Matrix& a)與賦值運算子operator=。
5. 多載operator>>讀入矩陣大小非零數量，再依列、欄遞增讀入非零資料建立並存入矩陣，實作operator<<逐列走訪輸出座標以及非零項。
6. 實作operator+與operator-逐列合併同位置加減並消除零項，實作operator*列與欄計算內積，實作Transpose()將矩陣(r,c,v)轉置為(c,r,v)。
7. 建立main()供使用者輸入與測試。
## 程式實作
以下為主要程式碼：
```
#include<iostream>
#include <sstream>
#include <string>
using namespace std;

class Matrix;
istream& operator>>(istream& is, Matrix& m);
ostream& operator<<(ostream& os, const Matrix& m);

struct Triple {
	int row;
	int col;
	int value;
};

class MatrixNode {
	friend class Matrix;
	friend istream& operator>>(istream& is, Matrix& m);
	friend ostream& operator<<(ostream& os, const Matrix& m);

private:
	bool isHead;
	MatrixNode* right;
	MatrixNode* down;
	MatrixNode* next;
	Triple entry;

	MatrixNode(bool head = false,Triple t = {0,0,0}): isHead(head),right(this),down(this),next(nullptr),entry(t){}
};

class Matrix {
public:
	Matrix();
	Matrix(const Matrix& a);
	Matrix& operator=(const Matrix& a);
	~Matrix();

	Matrix operator+(const Matrix& b) const;
	Matrix operator-(const Matrix& b) const;
	Matrix operator*(const Matrix& b) const;
	Matrix Transpose() const;

	friend istream& operator>>(istream& is, Matrix& m);
	friend ostream& operator<<(ostream& os,const Matrix& m);

private:
	MatrixNode* headnode;
	static MatrixNode* av;
	static MatrixNode* GetNode(bool head = false, Triple t = { 0,0,0 });
	static void RetNode(MatrixNode*& x);

	void Clear();
	void InitEmpty(int rows, int cols);
	void InsertNode(int r, int c, int v, MatrixNode** rowHeads, MatrixNode** colHeads, MatrixNode** rowLast, MatrixNode** colLast);
}; 
MatrixNode* Matrix::av = nullptr;
MatrixNode* Matrix::GetNode(bool head, Triple t) {
	MatrixNode* node = nullptr;
	if (av != nullptr) {
		node = av;
		av = av->next;
	}
	else {
		node = new MatrixNode();
	}

	node->isHead = head;
	node->entry = t;
	node->right = node;
	node->down = node;
	node->next = nullptr;
	return node;
}
void Matrix::RetNode(MatrixNode*& x) {
	if (x == nullptr)return;
	x->right = nullptr;
	x->down = nullptr;
	x->next = av;
	av = x;
	x = nullptr;
}
Matrix::Matrix() {
	Triple headerInfo = { 0,0,0 };
	headnode = GetNode(true, headerInfo);
	headnode->right = headnode;
	headnode->down = headnode;
	headnode->next = headnode;
}
Matrix::Matrix(const Matrix& a) {
	Triple headEntry = { 0, 0, 0 };
	headnode = GetNode(true, headEntry);
	headnode->right = headnode;
	headnode->down = headnode;
	headnode->next = headnode;

	if (a.headnode == nullptr) {return;}

	int rows = a.headnode->entry.row;
	int cols = a.headnode->entry.col;
	int terms = a.headnode->entry.value;
	headnode->entry.row = rows;
	headnode->entry.col = cols;
	headnode->entry.value = terms;
	int p;
	if (rows > cols)p = rows;
	else p = cols;

	if (rows <= 0 || cols <= 0) { return; }

	MatrixNode** head = new MatrixNode * [p];
	for (int i = 0; i < p; ++i) {
		Triple t = { i, i, 0 };
		head[i] = GetNode(true, t);
	}
	headnode->right = head[0];
	for (int i = 0; i < p - 1; ++i) {
		head[i]->next = head[i + 1];
	}
	head[p - 1]->next = headnode;

	MatrixNode** rowLast = new MatrixNode * [p];
	MatrixNode** colLast = new MatrixNode * [p];
	for (int i = 0; i < p; ++i) {
		rowLast[i] = head[i];
		colLast[i] = head[i];
	}
	for (MatrixNode* h = a.headnode->right; h != nullptr && h != a.headnode; h = h->next) {
		for (MatrixNode* cur = h->right; cur != nullptr && cur != h; cur = cur->right) {
			int r = cur->entry.row;
			int c = cur->entry.col;
			MatrixNode* newNode = GetNode(false, cur->entry);

			rowLast[r]->right = newNode;
			rowLast[r] = newNode;

			colLast[c]->down = newNode;
			colLast[c] = newNode;
		}
	}
	for (int i = 0; i < p; ++i) {
		rowLast[i]->right = head[i];
		colLast[i]->down = head[i];
	}
	headnode->down = head[0];

	delete[] rowLast;
	delete[] colLast;
	delete[] head;
}
Matrix& Matrix::operator = (const Matrix& a) {
	if (this == &a) {return *this;}
	Clear();
	if (headnode == nullptr) {
		Triple headEntry = { 0, 0, 0 };
		headnode = GetNode(true, headEntry);
		headnode->right = headnode;
		headnode->down = headnode;
		headnode->next = headnode;
	}
	if (a.headnode == nullptr) {
		headnode->entry.row = 0;
		headnode->entry.col = 0;
		headnode->entry.value = 0;
		headnode->right = headnode;
		headnode->down = headnode;
		headnode->next = headnode;
		return *this;
	}
	int rows = a.headnode->entry.row;
	int cols = a.headnode->entry.col;
	int terms = a.headnode->entry.value;

	headnode->entry.row = rows;
	headnode->entry.col = cols;
	headnode->entry.value = terms;

	int p = (rows > cols) ? rows : cols;
	if (rows <= 0 || cols <= 0 || p <= 0) {
		headnode->right = headnode;
		headnode->down = headnode;
		headnode->next = headnode;
		return *this;
	}
	MatrixNode** head = new MatrixNode * [p];
	for (int i = 0; i < p; ++i) {
		Triple t = { i, i, 0 };
		head[i] = GetNode(true, t);
	}
	headnode->right = head[0];
	for (int i = 0; i < p - 1; ++i) {
		head[i]->next = head[i + 1];
	}
	head[p - 1]->next = headnode;
	MatrixNode** rowLast = new MatrixNode * [p];
	MatrixNode** colLast = new MatrixNode * [p];
	for (int i = 0; i < p; ++i) {
		rowLast[i] = head[i];
		colLast[i] = head[i];
	}
	for (MatrixNode* h = a.headnode->right; h != nullptr && h != a.headnode; h = h->next) {
		for (MatrixNode* cur = h->right; cur != nullptr && cur != h; cur = cur->right) {
			int r = cur->entry.row;
			int c = cur->entry.col;
			MatrixNode* newNode = GetNode(false, cur->entry);

			rowLast[r]->right = newNode;
			rowLast[r] = newNode;

			colLast[c]->down = newNode;
			colLast[c] = newNode;
		}
	}
	for (int i = 0; i < p; ++i) {
		rowLast[i]->right = head[i];
		colLast[i]->down = head[i];
	}

	headnode->down = head[0];

	delete[] rowLast;
	delete[] colLast;
	delete[] head;

	return *this;
}
Matrix::~Matrix() {
	Clear();
	if (headnode != nullptr) {
		RetNode(headnode);
	}
}
istream& operator>>(istream& is, Matrix& m) {
	int rows = 0, cols = 0, terms = 0;
	if (!(is >> rows >> cols >> terms)) {
		return is;
	}
	m.Clear();//先清空舊資料
	int p;
	if (rows > cols)p = rows;
	else p = cols;
	m.headnode->entry.row = rows;
	m.headnode->entry.col = cols;
	m.headnode->entry.value = 0;
	if (rows <= 0 || cols <= 0) {
		m.headnode->right = m.headnode;
		m.headnode->down = m.headnode;
		m.headnode->next = m.headnode;
		return is;
	}
	MatrixNode** head = new MatrixNode * [p];
	for (int i = 0; i < p; ++i) {
		Triple t = { i,i,0 };
		head[i] = Matrix::GetNode(true, t);
	}

	m.headnode->right = head[0];
	for (int i = 0; i < p - 1; ++i) {
		head[i]->next = head[i + 1];
	}
	head[p - 1]->next = m.headnode;
	MatrixNode** rowLast = new MatrixNode * [p];
	MatrixNode** colLast = new MatrixNode * [p];
	for (int i = 0; i < p; ++i) {
		rowLast[i] = head[i];
		colLast[i] = head[i];
	}

	string line;
	getline(is, line);//吃掉換行

	int validTerms = 0;
	for (int i = 0; i < terms; ++i) {
		if (!getline(is, line))break;
		if (line.empty()) {
			--i;
			continue;
		}
		istringstream iss(line);
		int r = 0, c = 0, v = 0;
		if (!(iss >> r >> c >> v))continue;
		if (v == 0)continue;

		Triple t = { r,c,v };
		MatrixNode* newNode = Matrix::GetNode(false, t);

		rowLast[r]->right = newNode;
		rowLast[r] = newNode;

		colLast[c]->down = newNode;
		colLast[c] = newNode;

		++validTerms;
	}
	for (int i = 0; i < p; ++i) {
		rowLast[i]->right = head[i];
		colLast[i]->down = head[i];
	}
	m.headnode->down = head[0];
	m.headnode->entry.value = validTerms;

	delete[] rowLast;
	delete[] colLast;
	delete[] head;

	return is;
}
ostream& operator<<(ostream& os, const Matrix& m) {
	if (m.headnode == nullptr) { return os; }
	int rows = m.headnode->entry.row;
	int cols = m.headnode->entry.col;
	int terms = m.headnode->entry.value;
	os << rows << " " << cols << " " << terms << "\n";
	for (MatrixNode* h = m.headnode->right; h != nullptr && h != m.headnode; h = h->next) {
		for (MatrixNode* cur = h->right; cur != nullptr && cur != h; cur = cur->right) {
			os << cur->entry.row << " " << cur->entry.col << " " << cur->entry.value << "\n";
		}
	}
	return os;
}
Matrix Matrix::operator+(const Matrix& b)const {
	Matrix result;
	if (headnode == nullptr || b.headnode == nullptr) { return result; }
	int rows = headnode->entry.row;
	int cols = headnode->entry.col;
	int bRows = b.headnode->entry.row;
	int bCols = b.headnode->entry.col;
	if (rows != bRows || cols != bCols) {return result;}

	result.headnode->entry.row = rows;
	result.headnode->entry.col = cols;
	result.headnode->entry.value = 0;
	int p;
	if (rows > cols)p = rows;
	else p = cols;

	if (rows <= 0 || cols <= 0) {
		result.headnode->right = result.headnode;
		result.headnode->down = result.headnode;
		result.headnode->next = result.headnode;
		return result;
	}

	MatrixNode** head = new MatrixNode * [p];
	for (int i = 0; i < p; ++i) {
		Triple t = { i, i, 0 };
		head[i] = GetNode(true, t);
	}

	result.headnode->right = head[0];
	for (int i = 0; i < p - 1; ++i) {
		head[i]->next = head[i + 1];
	}
	head[p - 1]->next = result.headnode;

	MatrixNode** rowLast = new MatrixNode * [p];
	MatrixNode** colLast = new MatrixNode * [p];
	for (int i = 0; i < p; ++i) {
		rowLast[i] = head[i];
		colLast[i] = head[i];
	}

	MatrixNode* ha = headnode->right;
	MatrixNode* hb = b.headnode->right;
	int validTerms = 0;

	for (int r = 0; r < rows; ++r) {
		MatrixNode* curA;
		if (ha != nullptr && ha != headnode)curA = ha->right;
		else curA = nullptr;
		MatrixNode* curB;
		if (hb != nullptr && hb != b.headnode)curB = hb->right;
		else curB = nullptr;

		while (curA != nullptr && curA != ha && curB != nullptr && curB != hb) {
			if (curA->entry.col < curB->entry.col) {
				Triple t = curA->entry;
				MatrixNode* newNode = GetNode(false, t);
				rowLast[r]->right = newNode;
				rowLast[r] = newNode;
				colLast[t.col]->down = newNode;
				colLast[t.col] = newNode;
				++validTerms;
				curA = curA->right;
			}
			else if (curB->entry.col < curA->entry.col) {
				Triple t = curB->entry;
				MatrixNode* newNode = GetNode(false, t);
				rowLast[r]->right = newNode;
				rowLast[r] = newNode;
				colLast[t.col]->down = newNode;
				colLast[t.col] = newNode;
				++validTerms;
				curB = curB->right;
			}
			else {
				int sum = curA->entry.value + curB->entry.value;
				if (sum != 0) {
					Triple t = { r, curA->entry.col, sum };
					MatrixNode* newNode = GetNode(false, t);
					rowLast[r]->right = newNode;
					rowLast[r] = newNode;
					colLast[t.col]->down = newNode;
					colLast[t.col] = newNode;
					++validTerms;
				}
				curA = curA->right;
				curB = curB->right;
			}
		}
		while (curA != nullptr && curA != ha) {
			Triple t = curA->entry;
			MatrixNode* newNode = GetNode(false, t);
			rowLast[r]->right = newNode;
			rowLast[r] = newNode;
			colLast[t.col]->down = newNode;
			colLast[t.col] = newNode;
			++validTerms;
			curA = curA->right;
		}
		while (curB != nullptr && curB != hb) {
			Triple t = curB->entry;
			MatrixNode* newNode = GetNode(false, t);
			rowLast[r]->right = newNode;
			rowLast[r] = newNode;
			colLast[t.col]->down = newNode;
			colLast[t.col] = newNode;
			++validTerms;
			curB = curB->right;
		}

		if (ha != nullptr && ha != headnode) ha = ha->next;
		if (hb != nullptr && hb != b.headnode) hb = hb->next;
	}
	for (int i = 0; i < p; ++i) {
		rowLast[i]->right = head[i];
		colLast[i]->down = head[i];
	}
	result.headnode->down = head[0];
	result.headnode->entry.value = validTerms;
	delete[]rowLast;
	delete[]colLast;
	delete[]head;

	return result;
}
Matrix Matrix::operator-(const Matrix& b)const {
	Matrix result;
	if (headnode == nullptr || b.headnode == nullptr) { return result; }
	int rows = headnode->entry.row;
	int cols = headnode->entry.col;
	int bRows = b.headnode->entry.row;
	int bCols = b.headnode->entry.col;
	if (rows != bRows || cols != bCols) { return result; }

	result.headnode->entry.row = rows;
	result.headnode->entry.col = cols;
	result.headnode->entry.value = 0;
	int p;
	if (rows > cols)p = rows;
	else p = cols;

	if (rows <= 0 || cols <= 0) {
		result.headnode->right = result.headnode;
		result.headnode->down = result.headnode;
		result.headnode->next = result.headnode;
		return result;
	}

	MatrixNode** head = new MatrixNode * [p];
	for (int i = 0; i < p; ++i) {
		Triple t = { i, i, 0 };
		head[i] = GetNode(true, t);
	}

	result.headnode->right = head[0];
	for (int i = 0; i < p - 1; ++i) {
		head[i]->next = head[i + 1];
	}
	head[p - 1]->next = result.headnode;

	MatrixNode** rowLast = new MatrixNode * [p];
	MatrixNode** colLast = new MatrixNode * [p];
	for (int i = 0; i < p; ++i) {
		rowLast[i] = head[i];
		colLast[i] = head[i];
	}

	MatrixNode* ha = headnode->right;
	MatrixNode* hb = b.headnode->right;
	int validTerms = 0;

	for (int r = 0; r < rows; ++r) {
		MatrixNode* curA;
		if (ha != nullptr && ha != headnode)curA = ha->right;
		else curA = nullptr;
		MatrixNode* curB;
		if (hb != nullptr && hb != b.headnode)curB = hb->right;
		else curB = nullptr;

		while (curA != nullptr && curA != ha && curB != nullptr && curB != hb) {
			if (curA->entry.col < curB->entry.col) {
				Triple t = curA->entry;
				MatrixNode* newNode = GetNode(false, t);
				rowLast[r]->right = newNode;
				rowLast[r] = newNode;
				colLast[t.col]->down = newNode;
				colLast[t.col] = newNode;
				++validTerms;
				curA = curA->right;
			}
			else if (curB->entry.col < curA->entry.col) {
				Triple t = { r,curB->entry.col,-curB->entry.value };
				MatrixNode* newNode = GetNode(false, t);
				rowLast[r]->right = newNode;
				rowLast[r] = newNode;
				colLast[t.col]->down = newNode;
				colLast[t.col] = newNode;
				++validTerms;
				curB = curB->right;
			}
			else {
				int diff = curA->entry.value - curB->entry.value;
				if (diff != 0) {
					Triple t = { r, curA->entry.col, diff };
					MatrixNode* newNode = GetNode(false, t);
					rowLast[r]->right = newNode;
					rowLast[r] = newNode;
					colLast[t.col]->down = newNode;
					colLast[t.col] = newNode;
					++validTerms;
				}
				curA = curA->right;
				curB = curB->right;
			}
		}
		while (curA != nullptr && curA != ha) {
			Triple t = curA->entry;
			MatrixNode* newNode = GetNode(false, t);
			rowLast[r]->right = newNode;
			rowLast[r] = newNode;
			colLast[t.col]->down = newNode;
			colLast[t.col] = newNode;
			++validTerms;
			curA = curA->right;
		}
		while (curB != nullptr && curB != hb) {
			Triple t = { r,curB->entry.col,-curB->entry.value };
			MatrixNode* newNode = GetNode(false, t);
			rowLast[r]->right = newNode;
			rowLast[r] = newNode;
			colLast[t.col]->down = newNode;
			colLast[t.col] = newNode;
			++validTerms;
			curB = curB->right;
		}

		if (ha != nullptr && ha != headnode) ha = ha->next;
		if (hb != nullptr && hb != b.headnode) hb = hb->next;
	}
	for (int i = 0; i < p; ++i) {
		rowLast[i]->right = head[i];
		colLast[i]->down = head[i];
	}
	result.headnode->down = head[0];
	result.headnode->entry.value = validTerms;
	delete[]rowLast;
	delete[]colLast;
	delete[]head;

	return result;
}
Matrix Matrix::operator*(const Matrix& b)const {
	Matrix result;
	if (headnode == nullptr || b.headnode == nullptr) {return result;}
	int rows = headnode->entry.row;
	int cols = headnode->entry.col;
	int bRows = b.headnode->entry.row;
	int bCols = b.headnode->entry.col;
	if (cols != bRows) {return result;}
	int resRows = rows;
	int resCols = bCols;

	result.headnode->entry.row = resRows;
	result.headnode->entry.col = resCols;
	result.headnode->entry.value = 0;
	int p;
	if (resRows > resCols)p = resRows;
	else p = resCols;
	if (resRows <= 0 || resCols <= 0) {
		result.headnode->right = result.headnode;
		result.headnode->down = result.headnode;
		result.headnode->next = result.headnode;
		return result;
	}
	MatrixNode** head = new MatrixNode * [p];
	for (int i = 0; i < p; ++i) {
		Triple t = { i, i, 0 };
		head[i] = GetNode(true, t);
	}

	result.headnode->right = head[0];
	for (int i = 0; i < p - 1; ++i) {
		head[i]->next = head[i + 1];
	}
	head[p - 1]->next = result.headnode;

	MatrixNode** rowLast = new MatrixNode * [p];
	MatrixNode** colLast = new MatrixNode * [p];
	for (int i = 0; i < p; ++i) {
		rowLast[i] = head[i];
		colLast[i] = head[i];
	}
	int bHeadCount;
	if (bRows > bCols)bHeadCount = bRows;
	else bHeadCount = bCols;
	MatrixNode** bColHead = new MatrixNode * [bHeadCount];
	MatrixNode* hb = b.headnode->right;
	for (int i = 0; i < bHeadCount; ++i) {
		if (hb != nullptr && hb != b.headnode) {
			bColHead[i] = hb;
			hb = hb->next;
		}
		else {
			bColHead[i] = nullptr;
		}
	}
	MatrixNode* ha = headnode->right;
	int validTerms = 0;

	for (int r = 0; r < resRows; ++r) {
		MatrixNode* rowHeadA;
		if (ha != nullptr && ha != headnode)rowHeadA = ha;
		else rowHeadA = nullptr;
		if (rowHeadA == nullptr || rowHeadA->right == rowHeadA) {
			if (ha != nullptr && ha != headnode) ha = ha->next;
			continue;
		}

		for (int c = 0; c < resCols; ++c) {
			MatrixNode* colHeadB;
			if (c<bHeadCount)colHeadB = bColHead[c];
			else colHeadB = nullptr;
			if (colHeadB == nullptr || colHeadB->down == colHeadB) {
				continue;
			}

			MatrixNode* curA = rowHeadA->right;
			MatrixNode* curB = colHeadB->down;
			int sum = 0;

			while (curA != rowHeadA && curB != colHeadB) {
				if (curA->entry.col < curB->entry.row) {
					curA = curA->right;
				}
				else if (curB->entry.row < curA->entry.col) {
					curB = curB->down;
				}
				else {
					sum += curA->entry.value * curB->entry.value;
					curA = curA->right;
					curB = curB->down;
				}
			}

			if (sum != 0) {
				Triple t = { r, c, sum };
				MatrixNode* newNode = GetNode(false, t);

				rowLast[r]->right = newNode;
				rowLast[r] = newNode;

				colLast[c]->down = newNode;
				colLast[c] = newNode;

				++validTerms;
			}
		}

		if (ha != nullptr && ha != headnode) ha = ha->next;
	}
	for (int i = 0; i < p; ++i) {
		rowLast[i]->right = head[i];
		colLast[i]->down = head[i];
	}
	result.headnode->down = head[0];
	result.headnode->entry.value = validTerms;
	delete[] bColHead;
	delete[] rowLast;
	delete[] colLast;
	delete[] head;

	return result;
}
Matrix Matrix::Transpose() const {
	Matrix result;
	if (headnode == nullptr) { return result; }
	int rows = headnode->entry.row;
	int cols = headnode->entry.col;
	int terms = headnode->entry.value;
	int newRows = cols;
	int newCols = rows;

	result.headnode->entry.row = newRows;
	result.headnode->entry.col = newCols;
	result.headnode->entry.value = terms;
	
	int p;
	if (newRows > newCols)p = newRows;
	else p = newCols;
	if (newRows <= 0 || newCols <= 0) {
		result.headnode->right = result.headnode;
		result.headnode->down = result.headnode;
		result.headnode->next = result.headnode;
		return result;
	}
	MatrixNode** head = new MatrixNode * [p];
	for (int i = 0; i < p; ++i) {
		Triple t = { i,i,0 };
		head[i] = GetNode(true, t);
	}

	result.headnode->right = head[0];
	for (int i = 0; i < p - 1; ++i) {
		head[i]->next = head[i + 1];
	}
	head[p - 1]->next = result.headnode;
	MatrixNode** rowLast = new MatrixNode * [p];
	MatrixNode** colLast = new MatrixNode * [p];
	for (int i = 0; i < p; ++i) {
		rowLast[i] = head[i];
		colLast[i] = head[i];
	}

	for (MatrixNode* h = headnode->right; h != nullptr && h != headnode; h = h->next) {
		for (MatrixNode* cur = h->right; cur != nullptr && cur != h; cur = cur->right) {
			Triple t = { cur->entry.col,cur->entry.row,cur->entry.value };
			MatrixNode* newNode = GetNode(false, t);
			int r = t.row;
			int c = t.col;
			rowLast[r]->right = newNode;
			rowLast[r] = newNode;
			colLast[c]->down = newNode;
			colLast[c] = newNode;
		}
	}

	for (int i = 0; i < p; ++i) {
		rowLast[i]->right = head[i];
		colLast[i]->down = head[i];
	}

	result.headnode->down = head[0];
	delete[]rowLast;
	delete[] colLast;
	delete[] head;
	return result;
}
void Matrix::Clear() {
	if (headnode == nullptr)return;

	MatrixNode* h = headnode->right;
	while (h != nullptr && h != headnode) {
		MatrixNode* curr = h->right;
		while (curr != nullptr && curr != h) {
			MatrixNode* temp = curr;
			curr = curr->right;
			RetNode(temp);
		}
		MatrixNode* nextHead = h->next;
		RetNode(h);
		h = nextHead;
	}
	headnode->entry.row = 0;
	headnode->entry.col = 0;
	headnode->entry.value = 0;
	headnode->right = headnode;
	headnode->down = headnode;
	headnode->next = headnode;
}
int main() {
	Matrix A, B;
	cout << "輸入矩陣A:";
	cin >> A;
	cout << "輸入矩陣B:";
	cin >> B;
	Matrix C = A + B;
	Matrix D = A - B;
	Matrix E = A * B;
	Matrix AT = A.Transpose();
	cout << "\n====結果====\n";
	cout << "A + B:" << C;
	cout << "A - B:" << D;
	cout << "A * B:" << E;
	cout << "A ^ T:" << AT;

	return 0;
}
```
### 效能分析
1. 節點配置與回收(GetNode、RetNode、Clear)
  
   時間複雜度:O(1)and O(P+T):GetNode和RetNode單次配置回收時間O(1)，Clear，P為標頭數量T為非零數量逐列走訪所以O(P+T)。

   空間複雜度:O(1):回收節點存於av供重複利用。

2. 輸入與輸出多載(operator>>、operator<<)

   時間複雜度:O(P+T):建立P個標頭並逐個接上縱向及橫向尾端指標皆O(1)。

   空間複雜度:O(P+T):儲存節點，P個標頭，T個非零。

3. 複製建構子與賦值建構子(Matrix(const Matrix&)、operator=)

   時間複雜度:O(P+T): 需要呼叫Clear回收舊資料。

   空間複雜度:O(P+T): 複製節點與P個暫存陣列。

4. 加減法(operator+、operator-)

  時間複雜度:O(P+A+B): P個標頭、A陣列的非零項與B陣列的非零項合併，零值不建立節點。

  空間複雜度:O(P+A+B): 最壞有P標頭+A的非零項+B的非零項，AB位置不重複。

5. 乘法(operator*)

   時間複雜度:O(P + Pb + rosa * colb * (Ta + Tb)):以O(P+Pb)建立標頭與欄索引，再於rowa*colb個位置上以雙指標走訪對應的列right環與欄down環計算內積，最後以O(T+P)建立節點並閉合環狀串列。

   空間複雜度O(P+T+max(rowsb,colsb): P個標頭，T個非零，max(rowsb,colsb)B矩陣的標頭索引陣列。

6. 轉置(Transpose())

   時間複雜度:O(P+T):走訪原矩陣各列right並建立轉置後的矩陣。

   空間複雜度:O(P+T):P個標頭，T個非零項。

7. 總和(以最大乘法為基準)

   時間複雜度:O(N^3):假設N欄N列，在乘每列(A)每欄(B)N個非零項數。

   空間複雜度:O(N^2):假設N列N欄都是非零數，就會有N*N+N個節點。

## 測試與驗證
### 測試案例
|   測試案例   | 	  輸入參數  		|		 預期輸出 		| 	   實際輸出 		|
|-------------|---------------------|-----------------------|-------------------|
| 減法歸零     | A: 2 2 2<br>0 0 3<br>1 1 4<br>B:2 2 2<br>0 0 3<br>1 1 4| A - B: 2 2 0 | A - B: 2 2 0|
| 加法消零     | A: 2 2 2<br>0 0 3<br>1 1 4<br>B:2 2 2<br>0 0 -3<br>1 1 2  	| A + B: 2 2 1<br>1 1 6 | A + B: 2 2 1<br>1 1 6 |
| 轉置        |  A: 3 3 2<br>0 1 3<br>1 1 2	| A ^ Ｔ: 3 3 2<br>1 0 3<br>1 1 2 | A ^ Ｔ: 3 3 2<br>1 0 3<br>1 1 2 |
| 乘積        | A: 2 2 3<br>0 0 2<br>0 1 3<br>1 1 6<br>B: 2 2 3<br>0 0 4<br>1 0 5<br>1 1 2   	| A * B: 2 2 4<br>0 0 23<br>0 1 6<br>1 0 30<br>1 1 12		| A * B: 2 2 4<br>0 0 23<br>0 1 6<br>1 0 30<br>1 1 12	|
### 編譯與執行指令
```
$ g++ Problem_1.cpp --std=c++11 -o Problem_1.exe
$ .\Problem_1.exe
輸入矩陣A:2 2 2
0 0 1
1 1 3
輸入矩陣B:2 2 2
0 1 2
1 1 4

====結果====
A + B:2 2 3
0 0 1
0 1 2
1 1 7
A - B:2 2 3
0 0 1
0 1 -2
1 1 -1
A * B:2 2 2
0 1 2
1 1 12
A ^ T:2 2 2
0 0 1
1 1 3
```
## 申論及開發報告
### 實作與除錯
  靜態成員問題:類別內外operator=的const宣告需要一致，且MatrixNode* Matrix::av = nullptr;需在類別外定義。

### 未來可改進部分
  防呆與排序:現階段程式需照(r,c)遞增輸入，未來可改進成能夠亂序輸入它會自動排序。
  
  
