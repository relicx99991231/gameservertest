#include "stdafx.h"

#define Databases_UserDB_DBFileFormats					TEXT("./%s/%d/UserDB/%d.db")

GameUserDB* g_pGameUserDB = NULL;

GameUserDB::GameUserDB()
{
	g_pGameUserDB = this;
}

GameUserDB::~GameUserDB()
{
	g_pGameUserDB = NULL;
}

GameUserDB* GameUserDB::GetInstance()
{
	return g_pGameUserDB;
}

bool GameUserDB::Initialize()
{
	UserDBVersion v = { 0 };
	v.uVersion = PFrameService->m_ModuleRule.uDataVersion;
	v.uDataSize = PFrameService->m_ModuleRule.uDataSize;
	v.uStoreKeepSize = PFrameService->m_ModuleRule.uStoreKeepSize;

	this->m_version = v;

	uint uHashShift = 16;
	uint uHashSize = 0xffffffffU >> uHashShift;
	uint uAllocNum = 10;

	bool bRet = this->m_mapDBFiles.Initialize(uHashSize, uHashShift, 10, 256);

	if (bRet == false)
	{
		ErrorLog(TEXT("玩家数据管理模块初始化失败，玩家数据文件表初始化错误"));
	}
	else
	{
		//创建目录结构
		wchar sTempPath[PathNameLen] = { 0 };

		swprintf_s(sTempPath, Databases_UserDB_DBFileFormats, PFrameService->m_GameServerRule.sKindName, PFrameService->m_GameServerRule.uServerId, 0);

		bRet = FileSystem::CreateFileDirectory(sTempPath);
	}

	return bRet;
}

PUserDBFileInfo GameUserDB::LoadDBFile(uint uId)
{
	wchar sFilePath[PathNameLen] = { 0 };

	swprintf_s(sFilePath, Databases_UserDB_DBFileFormats, PFrameService->m_GameServerRule.sKindName, PFrameService->m_GameServerRule.uServerId, uId);

	auto iter = this->m_mapDBFiles.find(uId);

	PUserDBFileInfo pInfo = NULL;

	if (iter == this->m_mapDBFiles.end())
	{
		pInfo = GNew UserDBFileInfo;

		ZeroMemory(pInfo->blocks, sizeof(pInfo->blocks));
		pInfo->cbLoad = 0;

		if (pInfo == NULL)
		{
			ErrorLog(TEXT("加载玩家数据文件[%s]失败，分配内存失败."), sFilePath);
			return NULL;
		}

		if (FileSystem::FileExists(sFilePath) == false)
		{
			if (pInfo->f.OpenFile(sFilePath, TEXT("wb+")) == false)
			{
				ErrorLog(TEXT("加载玩家数据文件[%s]失败，错误码：%d"), sFilePath, pInfo->f.Error());
				SafeDelete(pInfo);
				return NULL;
			}

			if (this->SaveDBFileHead(pInfo) == false)
			{
				ErrorLog(TEXT("加载玩家数据文件[%s]失败，文件头写入失败，错误码：%d"), sFilePath, pInfo->f.Error());
				SafeDelete(pInfo);
				return NULL;
			}

			byte cbUserData[GameDataSizeMax] = { 0 };

			uint64 u64Offset = sizeof(UserDBHead) + this->m_version.uStoreKeepSize * (GameUserDBFileUserCount - 1);
			uint64 u64Size = this->m_version.uStoreKeepSize;

			if (pInfo->f.Write(cbUserData, u64Offset, u64Size) == false)
			{
				ErrorLog(TEXT("加载玩家数据文件[%s]失败，文件主体写入失败，错误码：%d"), sFilePath, pInfo->f.Error());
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
			ErrorLog(TEXT("加载玩家数据文件[%s]失败，错误码：%d"), sFilePath, pInfo->f.Error());
			return pInfo;
		}

		if (this->LoadDBFileHead(pInfo) == false)
		{
			ErrorLog(TEXT("加载玩家数据文件[%s]失败，文件头加载失败"), sFilePath);
			pInfo->f.CloseFile();
			return pInfo;
		}

		pInfo->cbLoad = 1;
	}

	return pInfo;
}

bool GameUserDB::LoadDBFileHead(PUserDBFileInfo pFileInfo)
{
	UserDBHead h = { 0 };
	uint64 u64Read = sizeof(h);
	if (pFileInfo->f.Read((pbyte)&h, 0, u64Read, true) == false)
	{
		ErrorLog(TEXT("加载玩家数据文件失败，文件头读取失败，错误码：%d"), pFileInfo->f.Error());
		return false;
	}

	if (this->IsSameVersion(&h.version) == false)
	{
		ErrorLog(TEXT("加载玩家数据文件失败，文件头校验失败，请检查数据，错误码：%d"), pFileInfo->f.Error());
		return false;
	}

	CopyMemory(pFileInfo->blocks, h.blocks, sizeof(pFileInfo->blocks));

	return true;
}

bool GameUserDB::SaveDBFileHead(PUserDBFileInfo pFileInfo)
{
	UserDBHead head = { 0 };
	head.version = this->m_version;
	CopyMemory(head.blocks, pFileInfo->blocks, sizeof(head.blocks));

	//写入文件头
	if (pFileInfo->f.Write((pbyte)&head, 0, sizeof(head)) == false)
	{
		ErrorLog(TEXT("保存玩家数据文件失败，文件头写入失败，错误码：%d"), pFileInfo->f.Error());
		return false;
	}

	return true;
}

bool GameUserDB::LoadUserData(uint uUserId, byte& cbExists, byte * cbData)
{
	uint uIndex = uUserId / GameUserDBFileUserCount;

	auto iter = this->m_mapDBFiles.find(uIndex);

	PUserDBFileInfo pUserDBFileInfo = NULL;

	if (iter == this->m_mapDBFiles.end())
	{
		pUserDBFileInfo = this->LoadDBFile(uIndex);
	}
	else
	{
		pUserDBFileInfo = iter->second;
	}

	if (pUserDBFileInfo == NULL)
	{
		return false;
	}

	if (pUserDBFileInfo->cbLoad == 0)
	{
		return false;
	}

	uint uUserIndex = uUserId % GameUserDBFileUserCount;

	if (pUserDBFileInfo->blocks[uUserIndex].cbUse == 0)
	{
		ZeroMemory(cbData, GameDataSizeMax);
		cbExists = 0;
	}
	else
	{
		uint64 u64Offset = uUserIndex * this->m_version.uStoreKeepSize;
		uint64 u64Size = this->m_version.uStoreKeepSize;
		if (pUserDBFileInfo->f.Read(cbData, u64Offset, u64Size, true) == false)
		{
			ErrorLog(TEXT("加载玩家[%d]数据失败，读取失败，请检查数据，错误码：%d"), uUserId, pUserDBFileInfo->f.Error());
			return false;
		}

		cbExists = 1;
	}

	return true;
}

bool GameUserDB::SaveUserData(uint uUserId, byte* cbData)
{
	uint uIndex = uUserId / GameUserDBFileUserCount;

	auto iter = this->m_mapDBFiles.find(uIndex);

	if (iter == this->m_mapDBFiles.end())
	{
		ErrorLog(TEXT("保存玩家[%d]数据失败，严重错误，数据文件尚未打开"), uUserId);
		return false;
	}

	PUserDBFileInfo pUserDBFileInfo = iter->second;

	if (pUserDBFileInfo->cbLoad == 0)
	{
		ErrorLog(TEXT("保存玩家[%d]数据失败，严重错误，数据文件尚未加载"), uUserId);
		return false;
	}

	uint uUserIndex = uUserId % GameUserDBFileUserCount;

	uint64 u64Offset = uUserIndex * this->m_version.uStoreKeepSize;
	uint64 u64Size = this->m_version.uStoreKeepSize;
	if (pUserDBFileInfo->f.Write(cbData, u64Offset, u64Size) == false)
	{
		ErrorLog(TEXT("保存玩家[%d]数据失败，写入失败，请检查数据，错误码：%d"), uUserId, pUserDBFileInfo->f.Error());
		return false;
	}

	pUserDBFileInfo->blocks[uUserIndex].cbUse = 1;

	//保存数据头
	this->SaveDBFileHead(pUserDBFileInfo);

	return true;
}
