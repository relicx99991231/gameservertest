/*****************************************************************
* File Name		: GameUserDB.h
* Description	: 
* Author		: 
* Date			: 2023-05-01 18:00:14
*****************************************************************/
#ifndef GameUserDB_H_2023_05_01_18_00_14
#define GameUserDB_H_2023_05_01_18_00_14





#define GameUserDBFileUserCount					(4000)


typedef struct UserDBVersion
{
	uint						uVersion;														//版本
	uint						uDataSize;														//数据大小
	uint						uStoreKeepSize;													//存储空间保留大小
}*PUserDBVersion;

typedef struct UserDBHeadBlock
{
	byte						cbUse;

	byte						cbKeep[256];
}*PUserDBHeadBlock;

typedef struct UserDBHead
{
	UserDBVersion				version;
	UserDBHeadBlock				blocks[GameUserDBFileUserCount];
}*PUserDBHead;



typedef struct UserDBFileInfo
{
	FileSystem::File			f;
	byte						cbLoad;
	UserDBHeadBlock				blocks[GameUserDBFileUserCount];
}*PUserDBFileInfo;


typedef HashTable<uint, PUserDBFileInfo>		UserDBMap;


class GameUserDB
{
private:
	UserDBVersion								m_version;
	UserDBMap									m_mapDBFiles;

public:
	GameUserDB();
	~GameUserDB();


public:
	static GameUserDB* GetInstance();

	bool Initialize();

	PUserDBVersion GetUserDBVersion() { return &this->m_version; }

	bool IsSameVersion(PUserDBVersion version)
	{
		if (memcmp(&this->m_version, version, sizeof(this->m_version)) == 0) return true;

		return false;
	}

	PUserDBFileInfo LoadDBFile(uint uId);
	bool LoadDBFileHead(PUserDBFileInfo pFileInfo);
	bool SaveDBFileHead(PUserDBFileInfo pFileInfo);

	bool LoadUserData(uint uUserId, byte& cbExists, byte* cbData);

	bool SaveUserData(uint uUserId, byte* cbData);
};










#endif
