#ifndef ARRAY_H
#define ARRAY_H
#include <iostream>
using namespace std;
template <typename T>
class Array
{
	T* data;
	int size;
	bool isValidIndex(int ind)const
	{
		if (data == nullptr)
			return false;
		if (ind >= 0 && ind < size)
			return true;
		return false;
	}
public:
	Array()
	{
		size = 0;
		data = nullptr;
	}
	Array(int n)
	{
		size = n;
		data = new T[n];
	}
	Array(initializer_list<T> list) :Array()
	{
		size = list.size();
		data = new T[size];
		int i = 0;
		for (auto x : list)
		{
			data[i] = x;
			i++;
		}
	}
	Array(const Array<T>& temp) :Array()
	{
		if (temp.data == nullptr)
			return;
		size = temp.size;
		data = new T[size];
		for (int i = 0; i < size; i++)
			data[i] = temp.data[i];
	}
	Array<T>& operator =(const Array<T>& newArr)
	{
		if (this == &(newArr))
			return *this;
		this->~Array();
		if (newArr.data == nullptr)
			return *this;
		data = new T[newArr.size];
		size = newArr.size;
		for (int i = 0; i < size; i++)
			data[i] = newArr.data[i];
		return *this;
	}
	Array(Array<T>&& temp)
	{
		data = temp.data;
		size = temp.size;
		temp.data = nullptr;
		temp.size = 0;
	}
	Array<T>& operator =(Array<T>&& temp)
	{
		this->~Array();
		if (temp.data == nullptr)
		{
			return *this;
		}
		data = temp.data;
		size = temp.size;
		temp.data = nullptr;
		temp.size = 0;
		return *this;
	}
	T& operator[](int index)
	{
		if (data == nullptr)
			exit(0);
		if (isValidIndex(index))
			return data[index];
	}
	const T& operator[] (int index)const
	{
		if (isValidIndex(index))
			return data[index];
		cout << "Index does not exist";
		exit(0);
	}
	int getSize()const
	{
		return size;
	}
	~Array()
	{
		delete[]data;
		data = nullptr;
		size = 0;
	}
	void reSize(int newSize)
	{
		if (newSize < 0)
		{
			this->~Array();
			return;
		}
		T* temp = new T[newSize];
		for (int i = 0; i < size; i++)
			temp[i] = data[i];
		this->~Array();
		size = newSize;
		data = temp;
	}
	const T* begin()const
	{
		if (data != nullptr)
			return &(data[0]);
		return nullptr;
	}
	const T* end()const
	{
		if (data != nullptr)
			return &(data[size]);
		return nullptr;
	}
};
template<typename T>
ostream& operator<<(ostream& o, const Array<T>& a)
{
	for (int i = 0; i < a.getSize(); i++)
		o << a[i];
	return cout;
}
template<typename R>
istream& operator>>(istream& i, const Array<R>& a)
{
	for (int i = 0; i < a.getSize(); i++)
		i >> a[i];
	return cin;
}
#endif