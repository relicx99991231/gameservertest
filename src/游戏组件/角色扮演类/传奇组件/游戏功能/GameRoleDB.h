/*****************************************************************
* File Name		: GameRoleDB.h
* Description	: 
* Author		: 
* Date			: 2022-03-19 10:15:57
*****************************************************************/
#ifndef GameRoleDB_H_2022_03_19_10_15_57
#define GameRoleDB_H_2022_03_19_10_15_57



#define GameRoleDBFileRoleCount					(4000)


/*
 * 数据升级：
 *	根据物品数据大小进行升级，所以物品数据字段新增尽量在所有字段后面添加
 */
typedef struct RoleDBVersion
{
	uint						uVersion;														//版本

	uint						uGoodsItemSize;													//单物品数据大小

	uint						uBaseInfoDataSize;												//基础信息大小 
	uint						uBaseInfoOffset;												//基础信息偏移 0 + sizeof(RoleDataVersion)

	uint						uEquipItemDataSize;												//装备数据大小
	
	uint						uEquipItemOffset;												//装备数据偏移 uBaseInfoOffset + uBaseInfoSize

	uint						uBagItemDataSize;												//背包数据大小
	uint						uBagItemOffset;													//背包数据偏移 uEquipItemSize + uEquipItemOffset

	uint						uSkillItemDataSize;												//技能数据大小
	uint						uSkillItemOffset;												//技能数据偏移 uBagItemSize + uBagItemOffset

	uint						uTotalDataSize;													//总大小 uStoreItemSize + uStoreItemOffset
}*PRoleDBVersion;

typedef struct RoleDBHeadBlock
{
	byte						cbUse;

	byte						cbEx[20];
}*PRoleDBHeadBlock;

typedef struct RoleDBHead
{
	RoleDBVersion				version;
	RoleDBHeadBlock				blocks[GameRoleDBFileRoleCount];
}*PRoleDBHead;



typedef struct RoleDataBaseInfo
{
	uint						uRoleId;														//角色Id
	wchar						sRoleName[GameUnitNameLen];										//角色名
	byte						cbSex;															//角色性别

	uint64						u64Level;														//等级
	uint64						u64Exps;														//经验

	uint						uSceneId;														//场景Id
	uint64						u64RepId;														//副本Id
	GameVec2					vecPos;															//坐标

	RoleGameDataInfo			gameData;
}*PRoleDataBaseInfo;



typedef struct RoleDBFileInfo
{
	FileSystem::File			f;
	byte						cbLoad;
	RoleDBHeadBlock				blocks[GameRoleDBFileRoleCount];
}*PRoleDBFileInfo;


typedef HashTable<uint, PRoleDBFileInfo>		RoleDBMap;


class GameRoleDB
{
private:
	RoleDBVersion								m_version;
	RoleDBMap									m_mapDBFiles;

public:
	GameRoleDB();
	~GameRoleDB();


public:
	static GameRoleDB* GetInstance();

	bool Initialize();

	PRoleDBVersion GetRoleDBVersion() { return &this->m_version; }

	bool IsSameVersion(PRoleDBVersion version)
	{
		if (memcmp(&this->m_version, version, sizeof(this->m_version)) == 0) return true;

		return false;
	}

	PRoleDBFileInfo LoadDBFile(uint uId);
	bool LoadDBFileHead(PRoleDBFileInfo pFileInfo);
	bool SaveDBFileHead(PRoleDBFileInfo pFileInfo);

	bool LoadRoleData(uint uRoleId, byte& cbExists, byte* cbData);

	bool SaveRoleData(uint uRoleId, byte* cbData);
};










#endif
