/*****************************************************************
* File Name		: GameRules_NPC.h
* Description	: 
* Author		: 
* Date			: 2022-04-30 17:58:20
*****************************************************************/
#ifndef GameRules_NPC_H_2022_04_30_17_58_20
#define GameRules_NPC_H_2022_04_30_17_58_20





//地图NPC配置
typedef struct SceneNPCGenItem
{
	byte					cbValid;

	uint					uLooks;										//外观

	wchar					sName[GameUnitNameLen];						//NPC名

	int						nPosX;										//坐标X -1为全地图
	int						nPosY;										//坐标Y -1为全地图
	int						nRange;										//范围 -1为全地图

	uint					uScriptId;
}*PSceneNPCGenItem;

typedef struct SceneNPCGenRule
{
	uint					uSceneId;									//地图Id

	uint					uSize;
	PSceneNPCGenItem		pItems;
}*PSceneNPCGenRule;





bool LoadSceneNPCGenRule(GameGlobalData* pGlobalData);
void UnLoadSceneNPCGenRule(GameGlobalData* pGlobalData);



#endif
