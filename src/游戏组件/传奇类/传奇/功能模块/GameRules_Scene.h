/*****************************************************************
* File Name		: GameRules_Scene.h
* Description	: 
* Author		: 
* Date			: 2022-06-03 21:30:28
*****************************************************************/
#ifndef GameRules_Scene_H_2022_06_03_21_30_28
#define GameRules_Scene_H_2022_06_03_21_30_28




//地图刷怪配置
typedef struct SceneMonGenItem
{
	uint					uMonDBId;									//单位Id

	wchar					sName[GameUnitNameLen];						//单位名（不设置则使用默认怪物名）

	GameVec3				vecPos;										//刷怪坐标

	uint					uCount;										//数量

	byte					cbRefreshOnGen;								//是否创建时立即刷新

	uint					uRefreshInterval;							//刷新间隔 0为死亡立即刷新
	uint					uRefreshTimes;								//刷新次数 0为无限制
}*PSceneMonGenItem;

typedef struct SceneMonGenRule
{
	uint					uSceneId;									//地图Id

	uint					uSize;
	PSceneMonGenItem		pItems;
}*PSceneMonGenRule;


bool LoadSceneBlockInfo(PSceneBlockInfo pBlock, uint uResId);
void UnLoadGameSceneBlocks(GameGlobalData* pGlobalData);

bool LoadGameSceneConfigs(GameGlobalData* pGlobalData);
void UnLoadGameSceneConfigs(GameGlobalData* pGlobalData);

bool LoadSceneMonGenRule(GameGlobalData* pGlobalData);
void UnLoadSceneMonGenRule(GameGlobalData* pGlobalData);

#endif
