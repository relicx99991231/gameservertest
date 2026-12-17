/*****************************************************************
* File Name		: GameSceneDefines.h
* Description	: 
* Author		: 
* Date			: 2021-09-28 10:52:05
*****************************************************************/
#ifndef GameSceneDefines_H_2021_09_28_10_52_05
#define GameSceneDefines_H_2021_09_28_10_52_05







typedef struct SceneContextInfo
{
	Locker										locker;
	ListHead									list;
}*PSceneContextInfo;

typedef struct SceneBlockItem
{
	byte										cbForbidMove;

	int											nRandMoveablePos[Direction_Max];
	int											nNearMoveablePos[Direction_Max];
}*PSceneBlockItem;

typedef struct SceneBlockInfo
{
	byte										cbLoad;
	uint										uResId;
	int											nWidth;
	int											nHeight;   
	PSceneBlockItem								pSceneBlockItems;
}*PSceneBlockInfo;

//////////////////////////////////////////////////////////////////////////
//地图相关
#define GameSceneIdMax							(100000)
#define GameSceneBlockSize						(80000)
#define GameSceneThreadCountMax					(128)
#define GameSceneGroupCountMax					(32)

#define GameSceneStartPointCount				(10)
#define GameSceneSafeAreaCount					(10)


#define IsValidMapId(x)							(((x) > 0) && ((x) <= GameSceneIdMax))
#define IsValidMapGroupId(x)					(((x) > 0) && ((x) <= GameSceneGroupCountMax))

typedef HashTable<uint64, class GameScene*>		SceneMap;


typedef struct SceneConfig
{
#define SceneConfig_CrossBits_None				0x00								//禁止
#define SceneConfig_CrossBits_Monster			0x01								//穿怪
#define SceneConfig_CrossBits_NPC				0x02								//穿NPC
#define SceneConfig_CrossBits_Role				0x04								//穿人
#define SceneConfig_CrossBits_SafeAreaValid		0x10								//只有安全区可穿

	uint										uSceneId;							//地图Id
	uint										uResId;								//资源Id
	uint										uEndlessResId;						//无尽地图资源Id


	nchar										sName[GameMapNameLen];				//游戏地图名
	uint										uCrossBits;							//穿人
	byte										cbSafeMap;							//安全区 整个地图作为安全区

	byte										cbEndlessMap;						//是否无尽地图，如果为无尽地图（除了地图Id其他全部无效）

	byte										cbBroadcastOtherRole;				//是否广播其他角色

	uint										uSceneGroup;						//场景分组 0为不分组 无尽地图不分组

	uint										uSceneMonAffix;						//场景怪物词缀
	uint										uSceneRoleAffix;					//场景角色词缀

	PSceneBlockInfo								pBlockInfo;							//地图块信息
	PSceneBlockInfo								pBlockInfoEndless;					//无尽地图块信息

	uint										uStartPointCount;					//起始点数量
	GameVec3									startPoints[GameSceneStartPointCount];	//起始点

	uint										uSafeAreaCount;						//安全区数量
	GameVec4									safeAreas[GameSceneSafeAreaCount];	//安全区 x y  z w

	bool IsInSafePoint(int x, int y)
	{
		if (cbSafeMap != 0) return true;

		for (uint i = 0; i < uSafeAreaCount; i++)
		{
			PGameVec4 pVec = &safeAreas[i];

			if (x >= pVec->x && x <= pVec->z &&
				y >= pVec->y && y <= pVec->w) return true;
		}

		return false;
	}

	GameVec3 GetStartPoint()
	{
		if (uStartPointCount <= 0) return { -1, -1, -1 };

		return startPoints[RandS() % uStartPointCount];
	}
}*PSceneConfig;


#endif
