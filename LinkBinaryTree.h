#ifndef LINKBINARYTREE_H
#define LINKBINARYTREE_H
#include<math.h>
#include "BTNode.h"
#include"Stack.h"
#include<iostream>
using namespace std;
template<typename T>
class LinkBinaryTree
{
	BTNode<T>* root;
	BTNode<T>* search(BTNode<T>* p, T key)
	{
		BTNode<T>* temp = nullptr;
		if (p->info == key)
			return p;
		if (p->left)
			temp = search(p->left, key);
		if (!temp && p->right)
			temp = search(p->right, key);
		return temp;
	}
	BTNode<T>* collectAncesters(BTNode<T>* p, T key, Stack<BTNode<T>*>& s)
	{
		BTNode<T>* temp = nullptr;
		s.push(p);
		if (p->info == key)
			return p;
		if (p->left)
			temp = collectAncesters(p->left, key,s);
		if (!temp && p->right)
			temp = collectAncesters(p->right, key,s);
		if (!temp)
			s.pop();
		return temp;
	}
public:
	LinkBinaryTree() :root(nullptr)
	{}
	void setRoot(T val)
	{
		if (!root)
		{
			root = new BTNode<T>;
			root->height = 1;
		}
		root->info = val;
	}
	T getRoot()
	{
		if (root)
			return root->info;
		exit(0);
	}
	void setLeftChild(T parent, T child)
	{
		Stack<BTNode<T>*> s;
		BTNode<T>* temp = collectAncesters(root, parent,s);
		if (!temp)
			return;
		if (!temp->left)
		{
			BTNode<T>* p;
			BTNode<T>*q;
			p = s.pop();
			if (!p->left && !p->right)
			{
				p->height++;
				while (!s.isEmpty())
				{
					q = s.pop();
					if (q->height <= p->height + 1)
						q->height = p->height + 1;
					p = q;
				}
			}
			temp->left = new BTNode<T>;
			temp->left->height = 1;
		}
		temp->left->info = child;
	}
	void setRightChild(T parent, T child)
	{
		Stack<BTNode<T>*> s;
		BTNode<T>* temp = collectAncesters(root, parent,s);
		if (!temp)
			return;
		if (!temp->right)
		{
			BTNode<T>* p;
			BTNode<T>*q;
			p = s.pop();
			if (!p->left && !p->right)
			{
				p->height++;
				while (!s.isEmpty())
				{
					q = s.pop();
					if (q->height <= p->height + 1)
						q->height = p->height + 1;
					p = q;
				}
			}
			temp->right = new BTNode<T>;
			temp->right->height++;
		}
		temp->right->info = child;
	}
	int balanceFactor(T node)
	{
		BTNode<T>* p = search(root, node);
		if (!p)
			exit(0);
		int countL=0, countR=0;
		if (p->left)
			countL = p->left->height;
		if (p->right)
			countR = p->right->height;
		return countL - countR;
	}
};
#endif