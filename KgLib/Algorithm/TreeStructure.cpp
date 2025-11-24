#include "TreeStructure.h"

void TreeTest::Test_BindTreeHeight()
{
	//QVector<int> data{ 1,3,5,7,9,11,13 };
	BinTree<int> root(4);
	root.insertNode(2);
	root.insertNode(5);

	/// 使用迭代的方式进行遍历
	//root.transPre2(root.root(), TreeTest::VistBinNode_Way1<int>);

	qDebug() << "tran by pre recursive!";
	root.tranPreRecursive(root.root(), TreeTest::VistBinNode_Way1<int>);

	qDebug() << " trans by mid recursive!";
	root.tranMidRecursive(root.root(), TreeTest::VistBinNode_Way1<int>);

	qDebug() << " trans by back recursive!";
	root.transBackRecursive(root.root(), TreeTest::VistBinNode_Way1<int>);
	//qDebug() << "root height: " << root.updateHeight(root.root());

	qDebug() << "trans by iterator!";
	root.transMid2(root.root(), TreeTest::VistBinNode_Way1<int>);

	qDebug() << "trans by postOrderTraversal iterator - ";
	root.transBackIterator(root.root(), TreeTest::VistBinNode_Way1<int>);
}

