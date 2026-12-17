#include "../stdafx.h"

GameRoleDB* g_pGameRoleDB = NULL;

GameRoleDB::GameRoleDB()
{
	g_pGameRoleDB = this;
}

GameRoleDB::~GameRoleDB()
{
	g_pGameRoleDB = NULL;
}

GameRoleDB* GameRoleDB::GetInstance()
{
	return g_pGameRoleDB;
}

bool GameRoleDB::Initialize()
{
	GameGlobalData* pGlobalData = GameGlobalData::GetInstance();

	PRoleGenRule pRoleGen = pGlobalData->GetRoleGenRule();

	PEquipTable pEquipTable = pGlobalData->GetEquipTable(pRoleGen->uEquipTableId);

	RoleDBVersion v = { 0 };
	v.uVersion = pRoleGen->uDataVersion;

	v.uBaseInfoDataSize = sizeof(RoleDataBaseInfo);
	v.uBaseInfoOffset = 0;

	v.uGoodsItemSize = sizeof(GoodsItemInfo);

	if (pEquipTable != NULL)
	{
		v.uEquipItemDataSize = pEquipTable->uSize * sizeof(GoodsItemInfo);
		v.uEquipItemOffset = v.uBaseInfoOffset + v.uBaseInfoDataSize;
	}
	else
	{
		v.uEquipItemDataSize = 0;
		v.uEquipItemOffset = v.uBaseInfoOffset + v.uBaseInfoDataSize;
	}

	v.uBagItemDataSize = pRoleGen->uBagSize * sizeof(GoodsItemInfo);
	v.uBagItemOffset = v.uEquipItemOffset + v.uEquipItemDataSize;

	v.uSkillItemDataSize = pRoleGen->uSkillSize * sizeof(SkillItemInfo);
	v.uSkillItemOffset = v.uBagItemOffset + v.uBagItemDataSize;

	v.uStoreItemDataSize = pRoleGen->uStoreSize * sizeof(GoodsItemInfo);
	v.uStoreItemOffset = v.uSkillItemOffset + v.uSkillItemDataSize;

	v.uTotalDataSize = v.uStoreItemOffset + v.uStoreItemDataSize;

	this->m_version = v;

	uint uHashShift = 16;
	uint uHashSize = 0xffffffffU >> uHashShift;
	uint uAllocNum = 10;

	bool bRet = this->m_mapDBFiles.Initialize(uHashSize, uHashShift, 10, 256);

	if (bRet == false)
	{
		ErrorLog(TEXT("角色数据管理模块初始化失败，角色数据文件表初始化错误"));
	}
	else
	{
		//预初始化角色数据文件
		uint uUserIdMin = PFrameService->m_GameRuntimeConfig.uUserIdMin;
		uint uUserIdMax = PFrameService->m_GameRuntimeConfig.uUserIdMax;

		uint uBeginIndex = uUserIdMin / GameRoleDBFileRoleCount;
		uint uEndIndex = uUserIdMax / GameRoleDBFileRoleCount;

		if ((uEndIndex - uBeginIndex) > 100)
		{
			if (uBeginIndex < 2500) uBeginIndex = 2500;
		}
#if defined(DEBUG)
		for (uint i = uBeginIndex; i < uBeginIndex + 1; i++)
		{
			if (this->LoadDBFile(i) == false)
			{
				bRet = false;
				break;
			}
		}
#else
		for (uint i = uBeginIndex; i < uEndIndex; i++)
		{
			if(this->LoadDBFile(i) == false)
			{
				bRet = false;
				break;
			}
		}
#endif
	}

	return bRet;
}

PRoleDBFileInfo GameRoleDB::LoadDBFile(uint uId)
{
	wchar sFilePath[PathNameLen] = { 0 };

	swprintf_s(sFilePath, Databases_RoleDB_DBFileFormats, uId);

	auto iter = this->m_mapDBFiles.find(uId);

	PRoleDBFileInfo pInfo = NULL;

	if (iter == this->m_mapDBFiles.end())
	{
		pInfo = GNew RoleDBFileInfo;

		ZeroMemory(pInfo->blocks, sizeof(pInfo->blocks));
		pInfo->cbLoad = 0;

		if (pInfo == NULL)
		{
			ErrorLog(TEXT("加载角色数据文件[%s]失败，分配内存失败."), sFilePath);
			return NULL;
		}

		if (FileSystem::FileExists(sFilePath) == false)
		{
			if (pInfo->f.OpenFile(sFilePath, TEXT("wb+")) == false)
			{
				ErrorLog(TEXT("加载角色数据文件[%s]失败，错误码：%d"), sFilePath, pInfo->f.Error());
				SafeDelete(pInfo);
				return NULL;
			}

			if (this->SaveDBFileHead(pInfo) == false)
			{
				ErrorLog(TEXT("加载角色数据文件[%s]失败，文件头写入失败，错误码：%d"), sFilePath, pInfo->f.Error());
				SafeDelete(pInfo);
				return NULL;
			}

			byte cbRoleData[RoleDataSize] = { 0 };

			uint64 u64Offset = sizeof(RoleDBHead) + sizeof(cbRoleData) * (GameRoleDBFileRoleCount - 1);
			uint64 u64Size = sizeof(cbRoleData);

			if (pInfo->f.Write(cbRoleData, u64Offset, u64Size) == false)
			{
				ErrorLog(TEXT("加载角色数据文件[%s]失败，文件主体写入失败，错误码：%d"), sFilePath, pInfo->f.Error());
				SafeDelete(pInfo);
				return NULL;
			}

			pInfo->f.CloseFile();
		}

		this->m_mapDBFiles[uId] = pInfo;
	}
	else
	{
		pInfo = iter->second;
	}

	if (pInfo->cbLoad == 0)
	{
		if (pInfo->f.OpenFile(sFilePath, TEXT("rb+")) == false)
		{
			ErrorLog(TEXT("加载角色数据文件[%s]失败，错误码：%d"), sFilePath, pInfo->f.Error());
			return pInfo;
		}

		if (this->LoadDBFileHead(pInfo) == false)
		{
			ErrorLog(TEXT("加载角色数据文件[%s]失败，文件头加载失败"), sFilePath);
			pInfo->f.CloseFile();
			return pInfo;
		}

		pInfo->cbLoad = 1;
	}

	return pInfo;
}

bool GameRoleDB::LoadDBFileHead(PRoleDBFileInfo pFileInfo)
{
	RoleDBHead h = { 0 };
	uint64 u64Read = sizeof(h);
	if (pFileInfo->f.Read((pbyte)&h, 0, u64Read, true) == false)
	{
		ErrorLog(TEXT("加载角色数据文件失败，文件头读取失败，错误码：%d"), pFileInfo->f.Error());
		return false;
	}

	if (this->IsSameVersion(&h.version) == false)
	{
		ErrorLog(TEXT("加载角色数据文件失败，文件头校验失败，请检查数据，错误码：%d"), pFileInfo->f.Error());
		return false;
	}

	CopyMemory(pFileInfo->blocks, h.blocks, sizeof(pFileInfo->blocks));

	return true;
}

bool GameRoleDB::SaveDBFileHead(PRoleDBFileInfo pFileInfo)
{
	RoleDBHead head = { 0 };
	head.version = this->m_version;
	CopyMemory(head.blocks, pFileInfo->blocks, sizeof(head.blocks));

	//写入文件头
	if (pFileInfo->f.Write((pbyte)&head, 0, sizeof(head)) == false)
	{
		ErrorLog(TEXT("保存角色数据文件失败，文件头写入失败，错误码：%d"), pFileInfo->f.Error());
		return false;
	}

	return true;
}

bool GameRoleDB::LoadRoleData(uint uRoleId, byte& cbExists, byte * cbData)
{
	uint uIndex = uRoleId / GameRoleDBFileRoleCount;

	auto iter = this->m_mapDBFiles.find(uIndex);

	PRoleDBFileInfo pRoleDBFileInfo = NULL;

	if (iter == this->m_mapDBFiles.end())
	{
		pRoleDBFileInfo = this->LoadDBFile(uIndex);
	}
	else
	{
		pRoleDBFileInfo = iter->second;
	}

	if (pRoleDBFileInfo == NULL)
	{
		return false;
	}

	if (pRoleDBFileInfo->cbLoad == 0)
	{
		return false;
	}

	uint uRoleIndex = uRoleId % GameRoleDBFileRoleCount;

	if (pRoleDBFileInfo->blocks[uRoleIndex].cbUse == 0)
	{
		ZeroMemory(cbData, RoleDataSize);
		cbExists = 0;
	}
	else
	{
		uint64 u64Offset = uRoleIndex * RoleDataSize;
		uint64 u64Size = RoleDataSize;
		if (pRoleDBFileInfo->f.Read(cbData, u64Offset, u64Size, true) == false)
		{
			ErrorLog(TEXT("加载角色[%d]数据失败，读取失败，请检查数据，错误码：%d"), uRoleId, pRoleDBFileInfo->f.Error());
			return false;
		}

		cbExists = 1;
	}

	return true;
}

bool GameRoleDB::SaveRoleData(uint uRoleId, byte* cbData)
{
	uint uIndex = uRoleId / GameRoleDBFileRoleCount;

	auto iter = this->m_mapDBFiles.find(uIndex);

	if (iter == this->m_mapDBFiles.end())
	{
		ErrorLog(TEXT("保存角色[%d]数据失败，严重错误，数据文件尚未打开"), uRoleId);
		return false;
	}

	PRoleDBFileInfo pRoleDBFileInfo = iter->second;

	if (pRoleDBFileInfo->cbLoad == 0)
	{
		ErrorLog(TEXT("保存角色[%d]数据失败，严重错误，数据文件尚未加载"), uRoleId);
		return false;
	}

	uint uRoleIndex = uRoleId % GameRoleDBFileRoleCount;

	uint64 u64Offset = uRoleIndex * RoleDataSize;
	uint64 u64Size = RoleDataSize;
	if (pRoleDBFileInfo->f.Write(cbData, u64Offset, u64Size) == false)
	{
		ErrorLog(TEXT("保存角色[%d]数据失败，写入失败，请检查数据，错误码：%d"), uRoleId, pRoleDBFileInfo->f.Error());
		return false;
	}

	pRoleDBFileInfo->blocks[uRoleIndex].cbUse = 1;

	//保存数据头
	this->SaveDBFileHead(pRoleDBFileInfo);

	return true;
}
