/*****************************************************************
* File Name		: BasesDataArray.h
* Description	: DataArray.
* Author		: 
* Date			: 2016-12-17 15:15:51
*****************************************************************/




#ifndef BasesDataArray_H_2016_12_17_15_15_51
#define BasesDataArray_H_2016_12_17_15_15_51

#pragma once




class DataArray
{
public:
	uint64								m_u64PopIndex;
	uint64								m_u64PushIndex;
	uint64								m_u64Count;
	uint64								m_u64Size;
	pvoid *								m_pDatas;

public:
	DataArray();
	~DataArray();

public:
	void Clear();

	bool Adjust();

	bool Push(pvoid pvData);

	pvoid Pop();

	uint64 Count() { return this->m_u64Count; }
};













#endif