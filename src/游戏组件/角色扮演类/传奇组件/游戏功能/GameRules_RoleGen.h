/*****************************************************************
* File Name		: GameRules_RoleGen.h
* Description	: 
* Author		: 
* Date			: 2022-04-29 21:51:16
*****************************************************************/
#ifndef GameRules_RoleGen_H_2022_04_29_21_51_16
#define GameRules_RoleGen_H_2022_04_29_21_51_16





typedef struct RoleGenRule
{
	uint					uEquipTableId;
	uint					uLevelTableId;
	uint					uBagSize;								//角色背包大小
	uint					uSkillSize;								//角色技能栏大小
	uint					uStoreSize;								//角色仓库大小
	uint					uDataVersion;							//角色数据版本

	uint64					u64LevelDefault;

	uint					uBagUnLockSizeDefault;
}*PRoleGenRule;





bool LoadRoleGenRule(GameGlobalData* pGlobalData);
void UnLoadRoleGenRule(GameGlobalData* pGlobalData);



#endif
