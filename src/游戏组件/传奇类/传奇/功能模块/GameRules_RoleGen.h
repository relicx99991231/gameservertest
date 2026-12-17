/*****************************************************************
* File Name		: GameRules_RoleGen.h
* Description	: 
* Author		: 
* Date			: 2022-04-29 21:51:16
*****************************************************************/
#ifndef GameRules_RoleGen_H_2022_04_29_21_51_16
#define GameRules_RoleGen_H_2022_04_29_21_51_16



#define RoleDefaultGoodsCount				(20)

typedef struct RoleGenRule
{
	uint					uUnlockBagSize;							//角色已解锁背包大小
	uint					uUnlockStoreSize;						//角色已解锁仓库大小

	uint					uDataVersion;							//角色数据版本

	uint64					u64LevelDefault;						//默认等级

	uint					uDefaultGoodsId[RoleDefaultGoodsCount];	//默认物品Id
}*PRoleGenRule;





bool LoadRoleGenRule(GameGlobalData* pGlobalData);
void UnLoadRoleGenRule(GameGlobalData* pGlobalData);



#endif
