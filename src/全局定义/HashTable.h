/*****************************************************************
* File Name		: HashTable.h
* Description	: 
* Author		: 
* Date			: 2021-08-09 21:41:17
*****************************************************************/
#ifndef HashTable_H_2021_08_09_21_41_17
#define HashTable_H_2021_08_09_21_41_17



#define KeyNameSize					65

#define HashFibonacciValue			2654435769U


uint inline h_k2v(byte key, uint uShift, uint uSize)
{
	return (((key * HashFibonacciValue) >> uShift) & uSize);
}

uint inline h_k2v(ushort key, uint uShift, uint uSize)
{
	return (((key * HashFibonacciValue) >> uShift) & uSize);
}

uint inline h_k2v(uint key, uint uShift, uint uSize)
{
	return (((key * HashFibonacciValue) >> uShift) & uSize);
}

uint inline h_k2v(uint64 key, uint uShift, uint uSize)
{
	uint uA = key & 0xFFFFFFFF;
	uint uB = (key >> 32) & 0xFFFFFFFF;

	uint uRet = uA * HashFibonacciValue + uB * HashFibonacciValue;

	return (((uRet * HashFibonacciValue) >> uShift) & uSize);
}

uint inline h_k2v(ptchar key, uint uShift, uint uSize)
{
	uint uKey = 0;

	ptchar sPointer = key;

	while (*sPointer)
	{
		uKey = uKey * HashFibonacciValue + *sPointer;
		sPointer++;
	}

	return h_k2v(uKey, uShift, uSize);
}



class HString
{
#pragma warning(disable: 4996)
public:
	HString()
	{
		ZeroMemory(this->m_key, sizeof(tchar) * KeyNameSize);
	}
	HString(ptchar s)
	{
		tstrncpy(this->m_key, s, KeyNameSize);
		this->m_key[KeyNameSize - 1] = 0;
	}
	~HString()
	{

	}

	bool operator==(ptchar s)
	{
		return tstrncmp(this->m_key, s, KeyNameSize) == 0 ? true : false;
	}

	bool operator==(HString s)
	{
		return tstrncmp(this->m_key, s.m_key, KeyNameSize) == 0 ? true : false;
	}

	void operator=(ptchar s)
	{
		tstrncpy(this->m_key, s, KeyNameSize);
		this->m_key[KeyNameSize - 1] = 0;
	}

#pragma warning(default: 4996)
public:
	tchar			m_key[KeyNameSize];
};


uint inline h_k2v(HString key, uint uShift, uint uSize)
{
	return h_k2v((ptchar)key.m_key, uShift, uSize);
}

template <typename _Key, typename _Value>
class HashTable;

template <typename _Key, typename _Value>
class Node
{
public:
	Node(HashTable<_Key, _Value>* p)
	{
		InitListHead(&this->_list);
		InitListHead(&this->_listlist);
		this->m_pParent = p;
	}

	~Node()
	{

	}

	Node* NextNode()
	{
		return m_pParent->MoveNext(this);
	}

private:
	HashTable<_Key, _Value>* m_pParent;

public:
	ListHead		_list;
	ListHead		_listlist;

	_Key			first;
	_Value			second;
};

template <typename _Key, typename _Value>
class Iter
{
	using _Node = Node<_Key, _Value>;
public:
	Iter(_Node * pNode)
	{
		this->m_pNode = pNode;
	}

	~Iter()
	{

	}

	_Node* operator->()
	{
		return this->m_pNode;
	}

	void operator = (_Node* pNode)
	{
		this->m_pNode = pNode;
	}

	Iter& operator++(int)
	{
		if (this->m_pNode != NULL)
		{
			this->m_pNode = this->m_pNode->NextNode();
		}

		return *this;
	}

	void operator = (_Value v)
	{
		if (this->m_pNode != NULL)
		{
			this->m_pNode->second = v;
		}
	}

	bool operator != (Iter check)
	{
		return this->m_pNode != check.m_pNode;
	}

	bool operator == (Iter check)
	{
		return this->m_pNode == check.m_pNode;
	}

public:
	_Node *				m_pNode;
};


template <typename _Key, typename _Value>
class HashTable
{
public:
	using _Node = Node<_Key, _Value>;
	using _Iter = Iter<_Key, _Value>;

	HashTable()
	{
		this->m_uHashTableSize = 0;
		this->m_uHashTableShift = 0;
		this->m_uAllocateNumInsert = 0;
		this->m_uNodeCount = 0;

		InitListHead(&this->m_lhIdleMemory);
		InitListHead(&this->m_lhHashTree);

		this->m_lhHashTable = NULL;
	}
	~HashTable()
	{
		this->clear();

		SafeDeleteArray(this->m_lhHashTable);

		PListHead pListTemp = this->m_lhIdleMemory.Next;

		while (pListTemp != &this->m_lhIdleMemory)
		{
			_Node* pNode = ListEntry(pListTemp, _Node, _list);
			pListTemp = pListTemp->Next;
			ListDel(&pNode->_list);
			SafeDelete(pNode);
		}
	}

	bool Initialize(uint uHashTableSize, uint uHashTableShift, uint uAllocateNumInsert = 0, uint uDefaultAllocateNum = 0)
	{
		if (this->m_uHashTableSize != 0) return false;

		if (uHashTableSize == 0 ||
			uHashTableShift == 0 ||
			uAllocateNumInsert == 0 ||
			(0xffffffffU >> uHashTableShift) != uHashTableSize)
		{
			return false;
		}

		this->m_uHashTableSize = uHashTableSize;
		this->m_uHashTableShift = uHashTableShift;
		this->m_uAllocateNumInsert = uAllocateNumInsert;

		this->m_lhHashTable = GNew ListHead[this->m_uHashTableSize + 1];

		if (this->m_lhHashTable == NULL)
		{
			return false;
		}

		for (uint i = 0; i <= this->m_uHashTableSize; i++)
		{
			InitListHead(&this->m_lhHashTable[i]);
		}

		if (uDefaultAllocateNum == 0) return true;

		for (uint uI = 0; uI < uDefaultAllocateNum; uI++)
		{
			_Node* pNode = GNew _Node(this);

			if (pNode == NULL) return false;

			this->Release(pNode);
		}

		return true;
	}

private:
	uint inline KeyToKeyValue(const _Key key)
	{
		return h_k2v(key, this->m_uHashTableShift, this->m_uHashTableSize);
	}

	_Node* Allocate()
	{
		PListHead pTemp = this->m_lhIdleMemory.Next;

		_Node* pNode = NULL;

		if (pTemp == &this->m_lhIdleMemory)
		{
			for (uint i = 0; i < (this->m_uAllocateNumInsert - 1); i++)
			{
				pNode = GNew _Node(this);

				if (pNode == NULL) break;

				this->Release(pNode);
			}

			pNode = GNew _Node(this);

			return pNode;
		}

		ListDel(pTemp);

		pNode = ListEntry(pTemp, _Node, _list);

		return pNode;
	}

	void inline Release(_Node* pHashValue)
	{
		ListAddTail(&pHashValue->_list, &this->m_lhIdleMemory);
	}

public:
	void clear()
	{
		if (this->m_lhHashTable != NULL)
		{
			for (uint i = 0; i <= this->m_uHashTableSize; i++)
			{
				PListHead pListTemp = this->m_lhHashTable[i].Next;

				while (pListTemp != &this->m_lhHashTable[i])
				{
					_Node* pNode = ListEntry(pListTemp, _Node, _list);
					pListTemp = pListTemp->Next;
					ListDel(&pNode->_list);
					ListDel(&pNode->_listlist);
					this->Release(pNode);
				}
			}
		}

		this->m_uNodeCount = 0;
	}

	_Iter find(_Key key)
	{
		uint uKey = KeyToKeyValue(key);

		PListHead pTemp = this->m_lhHashTable[uKey].Next;

		while (pTemp != &this->m_lhHashTable[uKey])
		{
			_Node* pNode = ListEntry(pTemp, _Node, _list);

			if (key == pNode->first)
			{
				return _Iter(pNode);
			}

			pTemp = pTemp->Next;
		}

		return _Iter(NULL);
	}

	_Iter operator [](_Key key)
	{
		uint uKey = KeyToKeyValue(key);

		PListHead pTemp = this->m_lhHashTable[uKey].Next;

		while (pTemp != &this->m_lhHashTable[uKey])
		{
			_Node* pNode = ListEntry(pTemp, _Node, _list);

			if (pNode->first == key)
			{
				return _Iter(pNode);
			}

			pTemp = pTemp->Next;
		}

		_Node* pNode = this->Allocate();

		pNode->first = key;

		ListAddTail(&pNode->_list, &this->m_lhHashTable[uKey]);
		ListAddTail(&pNode->_listlist, &this->m_lhHashTree);

		this->m_uNodeCount++;

		return _Iter(pNode);
	}

	_Node* MoveNext(_Node* pNode)
	{
		PListHead pTemp = pNode->_listlist.Next;

		if (pTemp == &this->m_lhHashTree)
		{
			return NULL;
		}

		_Node* pTempNode = ListEntry(pTemp, _Node, _listlist);

		return pTempNode;
	}

	_Iter begin()
	{
		PListHead pTemp = this->m_lhHashTree.Next;

		if (pTemp == &this->m_lhHashTree)
		{
			return _Iter(NULL);
		}

		_Node* pNode = ListEntry(pTemp, _Node, _listlist);

		return _Iter(pNode);
	}

	_Iter end()
	{
		return _Iter(NULL);
	}

	void erase(_Iter pPtr)
	{
		if (pPtr == this->end()) return;

		ListDel(&pPtr->_list);
		ListDel(&pPtr->_listlist);
		this->Release(pPtr.m_pNode);

		ASSERT(this->m_uNodeCount > 0);

		this->m_uNodeCount--;
	}

	void erase(_Key key)
	{
		auto iter = this->find(key);

		this->erase(iter);
	}

	uint size() {
		return this->m_uNodeCount;
	}

private:

	uint			m_uHashTableSize;
	uint			m_uHashTableShift;
	uint			m_uAllocateNumInsert;
	uint			m_uNodeCount;
	ListHead		m_lhIdleMemory;
	ListHead*		m_lhHashTable;
	ListHead		m_lhHashTree;
};


#endif
