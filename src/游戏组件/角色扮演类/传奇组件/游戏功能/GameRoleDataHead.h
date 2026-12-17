/*****************************************************************
* File Name		: GameRoleDataHead.h
* Description	: 
* Author		: 
* Date			: 2022-10-30 10:00:26
*****************************************************************/
#ifndef GameRoleDataHead_H_2022_10_30_10_00_26
#define GameRoleDataHead_H_2022_10_30_10_00_26


/*
 * 该文件可用于数据升级工具升级用
 */

#define UnitEquipSizeMax				(30)
#define UnitBagSizeMax					(200)
#define UnitStoreSizeMax				(200)
#define UnitSkillSizeMax				(30)

#define GlobalVariablesSize				(10)
#define RoleVariablesSize				(100)

typedef struct RoleGameDataInfo
{
	uint64								u64CreateDate;						//角色创建日期
	uint64								u64TotalOnlineTime;					//总在线时间

	int64								n64RoleVar[RoleVariablesSize];		//变量数据
	                           
	uint								uBagUnlockSize;						//背包解锁数量

	uint								uHomeSceneId;						//主场景Id

	void Copy(RoleGameDataInfo* pInfo)
	{
		pInfo->u64CreateDate = u64CreateDate;
		pInfo->u64TotalOnlineTime = u64TotalOnlineTime;

		CopyMemory(pInfo->n64RoleVar, n64RoleVar, sizeof(pInfo->n64RoleVar));

		pInfo->uBagUnlockSize = uBagUnlockSize;
	}
}*PRoleGameDataInfo;















#endif
