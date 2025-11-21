#include "BinTree.h"

template <typename T>
BinTree<T>::BinTree(T const& rootVal) : m_root(new BinNode<T>(rootVal))
{
}

template <typename T> 
int BinTree<T>::updateHeight(BinNodePosi<T> x)
{
	return x->m_height = x->getHeightRecursive(x);// max(stature(x->lChild), stature(x->rChild));
}

template <typename T>
BinNodePosi<T> BinTree<T>::insertAsRC(BinNodePosi<T> x, T const& e)
{
	m_size++;
	x->insertAsRC(e);
	return x->rChild;
}

template <typename T>
void BinTree<T>::insertNode(T const& e)
{
	BinNodePosi<T> node = new BinNode<T>(e);
	BinNodePosi<T> current = m_root;
	BinNodePosi<T> parent = nullptr;
	while (current)
	{
		if (e < current->m_data)
		{
			parent = current;
			current = current->lChild;
		} else if (e > current->m_data)
		{
			parent = current;
			current = current->rChild;
		}
	}
	
	if (e < parent->m_data)
		parent->lChild = node;
	else
		parent->rChild = node;
}

//template<typename T>


//template<typename T>


template class BinTree<int>;      // 实例化 int 版本
template class BinTree<double>;   // 实例化 double 版本
