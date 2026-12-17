#include "BasesIncludes.h"


#define AutoIncreaseSize						102400

DataArray::DataArray()
{
	this->m_u64PopIndex = 0;
	this->m_u64PushIndex = 0;
	this->m_u64Count = 0;
	this->m_u64Size = 0;

	this->m_pDatas = NULL;
}

DataArray::~DataArray()
{

}

void DataArray::Clear()
{
	this->m_u64PushIndex = 0;
	this->m_u64PopIndex = 0;
	this->m_u64Count = 0;
}

bool DataArray::Adjust()
{
	uint64 u64SizeNew = this->m_u64Size + AutoIncreaseSize;
	//分配空间
	pvoid * pNewDatas = GNew pvoid[u64SizeNew];

	if (pNewDatas == NULL)
	{
		ErrorLog(L"数据队列异常，分配内存失败. 大小：%llu", u64SizeNew);
		return false;
	}

	//如果Push > Pop Copy Pop->Push 0-Count
	//如果Push = Pop Not Copy
	//如果Push < Pop Copy Pop->End 0-(Size-Pop) 0->Push 0->Pop ...

	//Adjust Pop=0, Push=Count

	if (this->m_u64PushIndex > this->m_u64PopIndex)
	{
		CopyMemory(pNewDatas, this->m_pDatas + this->m_u64PopIndex, this->m_u64Count);
	}
	else if (this->m_u64PushIndex < this->m_u64PopIndex)
	{
		uint64 u64CopySize = this->m_u64Size - this->m_u64PopIndex;

		CopyMemory(pNewDatas, this->m_pDatas + this->m_u64PopIndex, u64CopySize);

		if (this->m_u64Count > u64CopySize)
		{
			CopyMemory(pNewDatas + u64CopySize, this->m_pDatas, this->m_u64Size - this->m_u64PopIndex);
		}
	}

	SafeDeleteArray(this->m_pDatas);

	this->m_u64PopIndex = 0;
	this->m_u64PushIndex = this->m_u64Count;
	this->m_u64Size = u64SizeNew;
	this->m_pDatas = pNewDatas;

	return true;
}

bool DataArray::Push(pvoid pvData)
{
	if ((this->m_u64Count + 2) >= this->m_u64Size)
	{
		if (this->Adjust() == false)
		{
			return false;
		}
	}

	this->m_pDatas[this->m_u64PushIndex] = pvData;

	this->m_u64PushIndex++;
	this->m_u64Count++;

	if (this->m_u64PushIndex >= this->m_u64Size)
	{
		this->m_u64PushIndex = 0;
	}

	return true;
}

pvoid DataArray::Pop()
{
	if (this->m_u64Count == 0)
	{
		return NULL;
	}

	pvoid pvData = this->m_pDatas[this->m_u64PopIndex];

	this->m_u64PopIndex++;
	this->m_u64Count--;

	if (this->m_u64PopIndex >= this->m_u64Size)
	{
		this->m_u64PopIndex = 0;
	}

	return pvData;
}
