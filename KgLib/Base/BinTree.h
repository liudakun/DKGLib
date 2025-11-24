#pragma once
#include "GloablVariable.h"
#include <stack>
//#define stature(p) ( (p)? (p)->height : -1)
template <typename T>
class BinTree
{
public:
	//BinTree() {}
	BinTree(T const& rootVal);
	int size() const { return m_size; }
	bool empty() const { return m_root; }
	BinNodePosi<T> root() { return m_root; }
	virtual int updateHeight(BinNodePosi<T> x);   // 更新节点x的高度
	void insertNode(T const& e);
	template<typename Visit>
	void tranPreRecursive(BinNodePosi<T> x, Visit& visit)
	{
		if (!x) return;
		visit(x);
		tranPreRecursive(x->lChild, visit);
		tranPreRecursive(x->rChild, visit);
	}

	template<typename Visit>
	void transBackRecursive(BinNodePosi<T> x, Visit& visit)
	{
		if (!x) return;
		transBackRecursive(x->lChild, visit);
		transBackRecursive(x->rChild, visit);
		visit(x);
	}

	template<typename Visit>
	void tranMidRecursive(BinNodePosi<T> x, Visit& visit)
	{
		if (!x) return;
		tranMidRecursive(x->lChild, visit);
		visit(x);
		tranMidRecursive(x->rChild, visit);
	}

	template<typename Visit>
	void transMid2(BinNodePosi<T> x, Visit& visit)
	{
		if (!x) return;
		std::stack<BinNodePosi<T>> S;
		BinNodePosi<T> current = x;
		while (current || !S.empty())
		{
			if (current) 
			{
				S.push(current);
				current = current->lChild;
			}
			else
			{
				current = S.top();
				S.pop();
				visit(current);
				current = current->rChild;
			}
		}
	}
	template <typename Visit>
	void transBackIterator(BinNodePosi<T> x, Visit& visit)
	{
		if (!x) return;
		BinNodePosi<T> current = x;
		std::stack<BinNodePosi<T>> S1;
		std::stack<BinNodePosi<T>> S2;
		S1.push(current);
		while (!S1.empty())
		{
			current = S1.top();
			S1.pop();
			S2.push(current);
			
			if (current->lChild)
				S1.push(current->lChild);
			if (current->rChild)
				S1.push(current->rChild);
		}

		while (!S2.empty())
		{
			visit(S2.top());
			S2.pop();
		}
	}

	template<typename Visit>
	void transPre2(BinNodePosi<T> x, Visit& visit)
	{
		if (!x) return;  // 空树检查
		std::stack<BinNodePosi<T>> S;
		while (true)
		{
			visitAlongLeftBranch(x, visit, S);
			if (S.empty())
				break;
			x = S.top();
			S.pop();
		}
	}
	
	template<typename Visit>
	void visitAlongLeftBranch(BinNodePosi<T> x, Visit& visit,
		std::stack<BinNodePosi<T>>& S)
	{
		while (x)
		{
			visit(x);
			S.push(x->rChild);
			x = x->lChild;
		}
	}
protected:
	int m_size;                   // 节点规模
	
	BinNode<T>* m_root = NULL;   // 根节点
	//void updateHeightAbove(BinNodePosi<T> x);
	BinNodePosi<T> insertAsRC(BinNodePosi<T> x, T const& e);
	

};

