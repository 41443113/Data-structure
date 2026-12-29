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