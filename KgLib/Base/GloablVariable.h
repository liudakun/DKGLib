#pragma once
#include <algorithm>
enum Line2D_Type
{
	Segment = 0,
	Arc,
	Spline

};

template <typename T> struct BinNode;
template <typename T>
using BinNodePosi = BinNode<T>*; // 节点位置

template <typename T> struct BinNode
{
	BinNode(const T& e, BinNodePosi<T> parentNode = NULL)
	{
		m_data = e;
		m_parent = parentNode;
	}
	BinNodePosi<T> m_parent = NULL;
	T m_data;
	BinNodePosi<T> lChild = NULL, rChild = NULL;
	BinNodePosi<T> insertAsLC(T const& e);   // 作为左孩子插入节点
	BinNodePosi<T> insertAsRC(T const& e);   // 作为右孩子插入子节点
	int getHeightRecursive(BinNodePosi<T> node);      // 递归获取节点高度
	int size();
	int m_height = 1;
	BinNodePosi<T> succ();      // 中序遍历

};

template <typename T> 
BinNodePosi<T> BinNode<T>::insertAsLC(T const& e)
{
	return lChild = new BinNode(e, this);
}

template <typename T> 
BinNodePosi<T> BinNode<T>::insertAsRC(T const& e)
{
	return rChild = new BinNode(e, this);
}

template <typename T>
int BinNode<T>::size()
{
	int s = 1;
	if (lChild)
		s += lChild->size();

	if (rChild)
		s += rChild->size();

	return  s;
}

template <typename T>
int BinNode<T>::getHeightRecursive(BinNodePosi<T> node)
{
	if (node == NULL)
		return 0;
	int leftChildHeight = node->getHeightRecursive(node->lChild);
	int rightChildHeight = node->getHeightRecursive(node->rChild);
	return 1 +std::max(leftChildHeight, rightChildHeight);
}