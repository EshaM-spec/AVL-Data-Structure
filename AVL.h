#ifndef AVL_H
#define AVL_H
#include "BTNode.h"
#include"Stack.h"
#include<iostream>
using namespace std;
template <typename T>
class AVL
{
	BTNode<T>* root;
	void updateHeight(Stack<BTNode<T>*>& s)
	{
		BTNode<T>* t;
		BTNode<T>* q;
		t = s.pop();
		if ((!t->left && t->right)||(t->left&&!t->right))
		{
			t->height++;
			while (!s.isEmpty())
			{
				q = s.pop();
				if (q->height <= t->height + 1)
					q->height = t->height + 1;
				t = q;
			}
		}

	}
	
	void LVR(BTNode<T>* p)
	{
		if (p->left)
			LVR(p->left);
		cout << p->info << ' ';
		if (p->right)
			LVR(p->right);
	}
	int balanceFactor(BTNode<T>*p)
	{
		int countL = 0, countR = 0;
		if (p->left)
			countL = p->left->height;
		if (p->right)
			countR = p->right->height;
		return countL - countR;
	}
	int getHeight(BTNode<T>* p)
	{
		if (!p)
			return 0;
		return p->height;
	}
	void reArrange(Stack<BTNode<T>*> &s)
	{
		int left, right;
		int bfactor;
		BTNode<T>* pivotNode;
		while (!s.isEmpty())
		{

			pivotNode=s.pop();
			bfactor = balanceFactor(pivotNode);
			if (bfactor > 1)  //greater than 1 means issue at left side
			{
				BTNode<T>* lp = pivotNode->left;
				if (getHeight(lp->left) > getHeight(lp->right)) //means LL
				{
					pivotNode->left = lp->right;
					left = getHeight(pivotNode->left);
					right = getHeight(pivotNode->right);
					if (left >=right)
						pivotNode->height =left + 1;
					else
						pivotNode->height = right+ 1;
					if (!s.isEmpty())
					{
						BTNode<T>* pp = s.pop();
						if (pp->left == pivotNode)
							pp->left = lp;
						else
							pp->right = lp;
					}
					else
						root = lp;
					lp->right = pivotNode;
					left = getHeight(lp->left);
					right = getHeight(lp->right);
					if (left >= right)
						lp->height = left+ 1;
					else
						lp->height = right+ 1;

				}
				else
				{
					BTNode<T>* rlp = lp->right;
					if (!s.isEmpty())
					{
						BTNode<T>* pp= s.pop();
						if (pp->left == pivotNode)
							pp->left = rlp;
						else
							pp->right = rlp;
					}
					else
						root = rlp;
					lp->right = rlp->left;
					left = getHeight(lp->left);
					right = getHeight(lp->right);
					if (left >= right)
						lp->height = left + 1;
					else
						lp->height = right + 1;
					pivotNode->left = rlp->right;
					left = getHeight(pivotNode->left);
					right = getHeight(pivotNode->right);
					if (left >= right)
						pivotNode->height = left + 1;
					else
						pivotNode->height = right + 1;
					rlp->left = lp;
					rlp->right = pivotNode;
					left = getHeight(rlp->left), right = getHeight(rlp->right);
					if (left >= right)
						rlp->height = left + 1;
					else
						rlp->height = right + 1;
				}
			}
			else if (bfactor < -1)
			{
				BTNode<T>* rp = pivotNode->right;
				if (getHeight(rp->right) > getHeight(rp->left)) //means RR
				{
					pivotNode->right= rp->left;
					left = getHeight(pivotNode->left);
					right = getHeight(pivotNode->right);
					if (left >= right)
						pivotNode->height = left + 1;
					else
						pivotNode->height = right + 1;
					if (!s.isEmpty())
					{
						BTNode<T>* pp = s.pop();
						if (pp->left == pivotNode)
							pp->left = rp;
						else
							pp->right = rp;
					}
					else
						root = rp;
					rp->left = pivotNode;
					left = getHeight(rp->left), right = getHeight(rp->right);
					if (left >= right)
						rp->height = left + 1;
					else
						rp->height = right + 1;
				}
				else
				{
					BTNode<T>* lrp = rp->left;
				
					if (!s.isEmpty())
					{
						BTNode<T>* pp= s.pop();
						if (pp->left == pivotNode)
							pp->left = lrp;
						else
							pp->right = lrp;
					}
					else
						root = lrp;
					rp->left= lrp->right;
					left = getHeight(rp->left);
					right = getHeight(rp->right);
					if (left >= right)
						rp->height = left + 1;
					else
						rp->height = right + 1;
					pivotNode->right = lrp->left;
					left = getHeight(pivotNode->left);
					right = getHeight(pivotNode->right);
					if (left >= right)
						pivotNode->height = left + 1;
					else
						pivotNode->height = right + 1;
					lrp->right= rp;
					lrp->left = pivotNode;
					left = getHeight(lrp->left);
					right = getHeight(lrp->right);
					if (left >= right)
						lrp->height = left + 1;
					else
						lrp->height = right + 1;
				}
				
			}
			else
			{
				left = getHeight(pivotNode->left);
				right = getHeight(pivotNode->right);
				if (left >= right)
					pivotNode->height = left + 1;
				else
					pivotNode->height = right + 1;
			}
		}
	}
public:
	AVL() :root(nullptr)
	{}
	void insert(T val)
	{
		if (!root)
		{
			root = new BTNode<T>(val);
			root->height++;
			return;
		}
		BTNode<T>* p = root;
		Stack < BTNode<T>* >s;
		s.push(root);
		bool status=false, returnStatus = false;
		while (!status&&!returnStatus)
		{
			if (p->info == val)
				returnStatus = true;
			else if (p->info > val)
			{
				if (!p->left)
				{
					p->left = new BTNode<T>(val);
					p->left->height = 1;
					status = true;
				}
				else
				{
					p = p->left;
					s.push(p);
				}
			}
			else
			{
				if (!p->right)
				{
					p->right = new BTNode<T>(val);
					p->right->height = 1;
					status = true;
				}
				else
				{
					p = p->right;
					s.push(p);
				}
			}
		}
		if (returnStatus)
		{
			return;
		}
		Stack<BTNode<T>*> temp(s);
		updateHeight(s);
		reArrange(temp);
	}
	void remove(T key)
	{
		Stack<BTNode<T>*> s;
		bool returnStatus = false;
		BTNode<T>* parent = root;
		BTNode<T>* p = root;
		s.push(p);
		while (p&&!returnStatus)
		{
			if (p->info == key)
			{
				if (!p->left && !p->right)
				{
					if (parent->left == p)
						parent->left = nullptr;
					else
						parent->right = nullptr;
					s.pop();
					delete p;
					returnStatus = true;
				}
				else if (!p->left || !p->right)
				{
					if (p == root)
					{
						if (p->left)
						{
							root = root->left;
						}
						else
						{
							root = root->right;
						}
					}
					else if (parent->left == p)
					{
						if (p->left)
						{
							parent->left = p->left;
						}
						else
						{
							parent->left = p->right;
						}
					}
					else
					{
						if (p->left)
						{
							parent->right = p->left;
						}
						else
						{
							parent->right = p->right;
						}
					}
					delete p;
					returnStatus = true;
				}
				else
				{
					BTNode<T>* succPar = p->right;
					BTNode<T>* succ = p->right;
					while (succ->left)
					{
						s.push(succ);
						succPar = succ;
						succ = succ->left;
					}
					s.pop();
					p->info = succ->info;
					if (succPar != succ)
						succPar->left = succ->right;
					else
						p->right = succ->right;
					delete succ;
					returnStatus = true;
				}
			}
			else if (p->info > key)
			{
				parent = p;
				p = p->left;
				s.push(p);
			}
			else
			{
				parent = p;
				p = p->right;
				s.push(p);
			}
			
		}
		if (!p)
			return;
		reArrange(s);
	}
	void inOrder()
	{
		LVR(root);
		cout << '\n';
	}

};
#endif