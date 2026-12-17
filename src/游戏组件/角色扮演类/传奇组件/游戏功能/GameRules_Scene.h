/*****************************************************************
* File Name		: GameRules_Scene.h
* Description	: 
* Author		: 
* Date			: 2022-06-03 21:30:28
*****************************************************************/
#ifndef GameRules_Scene_H_2022_06_03_21_30_28
#define GameRules_Scene_H_2022_06_03_21_30_28






bool LoadSceneBlockInfo(PSceneBlockInfo pBlock, uint uResId);
void UnLoadGameSceneBlocks(GameGlobalData* pGlobalData);

bool LoadGameSceneConfigs(GameGlobalData* pGlobalData);
void UnLoadGameSceneConfigs(GameGlobalData* pGlobalData);

#endif
