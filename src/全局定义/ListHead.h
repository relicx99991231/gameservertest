/*****************************************************************
* File Name		: ListHead.h
* Description	: 
* Author		: 
* Date			: 2021-03-31 14:44:39
*****************************************************************/
#ifndef ListHead_H_2021_03_31_14_44_39
#define ListHead_H_2021_03_31_14_44_39




typedef struct tagListHead
{
	struct tagListHead* Prev;
	struct tagListHead* Next;
}ListHead, * PListHead;

#define ListEntry(ptr,type,member) \
	((type *)((char *)(ptr)-(uint64)(&(((type *)0))->member)))

#define InitListHead(ptr) do { \
	(ptr)->Next = (ptr); (ptr)->Prev = (ptr);\
} while (false)





template<typename T>
inline void ListAdd(T pNew, T pPrev, T pNext)
{
	pNew->Next = pNext;
	pNew->Prev = pPrev;

	pNext->Prev = pNew;
	pPrev->Next = pNew;
}

template<typename T>
inline void ListAddHead(T pNew, T pHead)
{
	ListAdd(pNew, pHead, pHead->Next);
}

template<typename T>
inline void ListAddTail(T pNew, T pHead)
{
	ListAdd(pNew, pHead->Prev, pHead);
}

template<typename T>
inline void ListAddListHead(T pNew, T pHead)
{
	pNew->Prev->Next = pHead->Next;
	pHead->Next->Prev = pNew->Prev;

	pNew->Prev = pHead;
	pHead->Next = pNew;
}

template<typename T>
inline void ListAddListTail(T pNew, T pHead)
{
	pHead->Prev->Next = pNew;
	pNew->Prev->Next = pHead;

	T pNewPrev = pNew->Prev;

	pNew->Prev = pHead->Prev;
	pHead->Prev = pNewPrev;
}

template<typename T>
inline void ListDel(T pPrev, T pNext)
{
	pPrev->Next = pNext;
	pNext->Prev = pPrev;
}

template<typename T>
inline void ListDel(T pEntry)
{
	ListDel(pEntry->Prev, pEntry->Next);

	InitListHead(pEntry);
}

template<typename T>
inline bool IsListEmpty(T pHead)
{
	return pHead->Next == pHead;
}

template<typename T>
inline T ListRemoveHead(T pHead)
{
	T pResult = NULL;

	if (pHead->Next != pHead)
	{
		pResult = pHead->Next;
		ListDel(pResult);
	}

	return pResult;
}

template<typename T>
inline T ListRemoveLast(T pHead)
{
	T pResult = NULL;

	if (pHead->Prev != pHead)
	{
		pResult = pHead->Prev;
		ListDel(pResult);
	}

	return pResult;
}

template<typename T>
inline T ListGetLast(T pHead)
{
	T pResult = NULL;

	if (pHead->Prev != pHead)
	{
		pResult = pHead->Prev;
	}

	return pResult;
}

template<typename T>
inline T ListRemoveAll(T pHead)
{
	T pResult = NULL;

	if (pHead->Next != pHead)
	{
		pResult = pHead->Next;

		pResult->Prev = pHead->Prev;
		pHead->Prev->Next = pResult;

		InitListHead(pHead);
	}

	return pResult;
}





#endif
