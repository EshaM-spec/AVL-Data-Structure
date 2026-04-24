#ifndef BTNODE_H
#define BTNODE_H
template <typename T>
struct BTNode
{
	T info;
	BTNode<T>* left;
	BTNode<T>* right;
	int height;
	BTNode() :left(nullptr), right(nullptr),height(0)
	{}
	BTNode(T val) :info(val), left(nullptr), right(nullptr),height(0)
	{}
};
#endif