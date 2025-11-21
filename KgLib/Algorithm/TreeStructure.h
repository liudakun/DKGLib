#pragma once
#include <QVector>
#include <qDebug>
#include "../Base/BinTree.h"
namespace TreeTest
{
	void Test_BindTreeHeight();
	template <typename T>
	void VistBinNode_Way1(BinNodePosi<T> x);
}

template <typename T>
void TreeTest::VistBinNode_Way1(BinNodePosi<T> x)
{
	qDebug() <<"way1:" << x->m_data;
}