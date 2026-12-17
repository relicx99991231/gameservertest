#include "../stdafx.h"

GameUnit::GameUnit()
{
	InitListHead(&list);
	InitListHead(&listarray);

	ZeroMemory(&this->m_BaseInfo, sizeof(this->m_BaseInfo));
	ZeroMemory(&this->m_LooksInfo, sizeof(this->m_LooksInfo));
	
	this->m_ActionInfo.Reset();

	ZeroMemory(&this->m_MapInfo, sizeof(this->m_MapInfo));
	ZeroMemory(&this->m_LevelInfo, sizeof(this->m_LevelInfo));

	ZeroMemory(&this->m_Affixs, sizeof(this->m_Affixs));

	ZeroMemory(this->m_pEquip, sizeof(this->m_pEquip));
	ZeroMemory(this->m_pBag, sizeof(this->m_pBag));
}

GameUnit::~GameUnit()
{
	this->Release(true);
}

void GameUnit::ReleaseGoods()
{
	GameMemoryManager * pGMM = GameMemoryManager::GetInstance();

	for (uint i = 0; i < UnitEquipSizeMax; i++)
	{
		if (this->m_pEquip[i] != NULL)
		{
			ListDel(this->m_pEquip[i]);
			pGMM->ReleaseIdleGoods(this->m_pEquip[i]);
			this->m_pEquip[i] = NULL;
		}
	}

	for (uint i = 0; i < UnitBagSizeMax; i++)
	{
		if (this->m_pBag[i] != NULL)
		{
			ListDel(this->m_pBag[i]);
			pGMM->ReleaseIdleGoods(this->m_pBag[i]);
			this->m_pBag[i] = NULL;
		}
	}

	if (this->m_lhGoodsEquip.Next != this->m_lhGoodsEquip.Prev ||
		this->m_lhGoodsEquip.Next != &this->m_lhGoodsEquip)
	{
		FatalLog(TEXT("释放单位数据异常，装备list未正确释放"));
	}

	if (this->m_lhGoodsBag.Next != this->m_lhGoodsBag.Prev ||
		this->m_lhGoodsBag.Next != &this->m_lhGoodsBag)
	{
		FatalLog(TEXT("释放单位数据异常，背包list未正确释放"));
	}
}

void GameUnit::Release(bool bDelete)
{
	if (this->list.Next != this->list.Prev ||
		this->list.Next != &this->list)
	{
		FatalLog(TEXT("释放单位数据异常，list未正确释放"));
	}

	if (this->listarray.Next != this->listarray.Prev ||
		this->listarray.Next != &this->listarray)
	{
		FatalLog(TEXT("释放单位数据异常，listarray未正确释放"));
	}

	if (this->m_MapInfo.pScene != NULL)
	{
		FatalLog(TEXT("释放单位数据异常，mapinfo未正确释放"));
	}

	InitListHead(&list);
	InitListHead(&listarray);

	ZeroMemory(&this->m_BaseInfo, sizeof(this->m_BaseInfo));

	ZeroMemory(&this->m_MapInfo, sizeof(this->m_MapInfo));
	ZeroMemory(&this->m_LevelInfo, sizeof(this->m_LevelInfo));

	ZeroMemory(&this->m_Affixs, sizeof(this->m_Affixs));

	this->ReleaseGoods();

	ZeroMemory(this->m_Buffs, sizeof(this->m_Buffs));
}
