/*****************************************************************
* File Name		: GameCMD.h
* Description	: 
* Author		: 
* Date			: 2023-04-28 01:32:51
*****************************************************************/
#ifndef GameCMD_H_2023_04_28_01_32_51
#define GameCMD_H_2023_04_28_01_32_51







#pragma pack(push, 1)


/*
 * 服务器消息
 */

//////////////////////////////////////////////////////////////////////////
//提示信息相关
#define CMD_S_Notice												(0x0001)					//游戏提示信息

typedef struct CMDRepNotice
{
	uint									uFlags;												//消息标记

	uint									uColor;												//颜色 若文本本身未设置，使用此参数

	nchar									sMsgs[GameNoticeLen];								//消息
}*PCMDRepNotice;




//////////////////////////////////////////////////////////////////////////
//角色信息相关
#define CMD_S_GameRoleInfo											(0x1001)					//游戏角色信息

typedef struct CMDRepGameRoleInfo
{
	UnitIdNet								id;
	UnitBaseInfoNet							base;
	UnitLevelInfoNet						level;

	uint64									u64CreateDate;										//创建日期
	uint64									u64TotalOnlineTime;									//总在线时长
}*PCMDRepGameRoleInfo;

typedef struct CMDRepGameRoles
{
	byte									cbGaming;											//是否正在游戏中
	byte									cbChoosedRoleIndex;									//上次选择的角色索引
	CMDRepGameRoleInfo						roles[GameRoleCountMax];							//角色
}*PCMDRepGameRoles;




//////////////////////////////////////////////////////////////////////////
//单位信息相关
#define CMD_S_GameUnitEnter											(0x2101)
#define CMD_S_GameUnitLeave											(0x2102)

#define CMD_S_GameUnitMove											(0x2201)					//单位移动
#define CMD_S_GameUnitAttack										(0x2202)					//单位攻击


#define CMD_S_GameUnitHPMPUpdate									(0x2301)					//单位生命魔法更新
#define CMD_S_GameUnitLvExpUpdate									(0x2302)					//单位等级更新

#define CMD_S_GameUnitDeath											(0x2401)					//单位死亡
#define CMD_S_GameUnitAlive											(0x2402)					//单位复活
#define CMD_S_GameUnitRefresh										(0x2403)					//单位刷新

#define CMD_S_GameUnitAffixUpdate									(0x2501)					//单位属性更新
#define CMD_S_GameUnitGoods											(0x2502)					//单位物品更新
#define CMD_S_GameUnitGoodsUpdate									(0x2503)					//单位物品更新（单个）
#define CMD_S_GameUnitSkill											(0x2504)					//单位技能更新



//单位进入
typedef struct CMDRepGameUnitEnter
{
	UnitIdNet								id;
	UnitBaseInfoNet							base;

	UnitHPMPInfoNet							hpmp;
	UnitLevelInfoNet						level;
	UnitMapInfoNet							map;
	UnitPosInfoNet							pos;
}*PCMDRepGameUnitEnter;

//单位离开
typedef struct CMDRepGameUnitLeave
{
	UnitIdNet								id;
}*PCMDRepGameUnitLeave;


//单位移动
typedef struct CMDRepGameUnitMove
{
	UnitIdNet								id;
	UnitPosInfoNet							pos;

	uint									uMoveType;					//移动类型  走 跑 闪现
	uint									uDirection;					//移动方向
	uint64									u64TickStartMove;			//移动开始时间
}*PCMDRepGameUnitMove;





//单位攻击
typedef struct CMDRepGameUnitAttack
{
	UnitIdNet								id;

	uint									uSkillId;					//技能Id

	GameVec2Net								vecTargetPos;				//目标坐标

	int64									n64HPAttacker;				//攻击者HP

	uint64									u64TickStartAttack;			//开始时间

	uint									uAttackSpeed;				//攻击速度
	uint									uSkillSpeed;				//技能速度

	ushort									usCount;					//数量

	//同一个单位有多个数据，是否为多次攻击？
	UnitSkillTargetInfoNet					infos[0];
}*PCMDRepGameUnitAttack;


//单位生命魔法更新
typedef struct CMDRepGameUnitHPMPUpdate
{
	UnitIdNet								id;
	UnitHPMPInfoNet							hpmp;
}*PCMDRepGameUnitHPMPUpdate;

//单位等级经验更新
typedef struct CMDRepGameUnitLvExpUpdate
{
	UnitIdNet								id;
	UnitLevelInfoNet						level;
}*PCMDRepGameUnitLvExpUpdate;



//单位死亡
typedef struct CMDRepGameUnitDeath
{
	UnitIdNet								id;
}*PCMDRepGameUnitDeath;

//单位复活
typedef struct CMDRepGameUnitAlive
{
	UnitIdNet								id;
	UnitHPMPInfoNet							hpmp;

	UnitPosInfoNet							pos;
}*PCMDRepGameUnitAlive;

//单位刷新
typedef struct CMDRepGameUnitRefresh
{
	UnitIdNet								id;
	UnitBaseInfoNet							base;
	UnitLevelInfoNet						level;
	UnitHPMPInfoNet							hpmp;
	UnitPosInfoNet							pos;
}*PCMDRepGameUnitRefresh;



//单位属性更新
typedef struct CMDRepGameUnitAffixUpdate
{
	UnitIdNet								id;
	UnitAffixsNet							affixs;
}*PCMDRepGameUnitAffixUpdate;

//单位物品更新
typedef struct CMDRepGameUnitGoods
{
	UnitIdNet								id;

#define NoticeGoodsSize						(20)
	ushort									usCount;
	GoodsItemInfoNet						items[NoticeGoodsSize];
}*PCMDRepGameUnitGoods;

//单位物品更新 单个
typedef struct CMDRepGameUnitGoodsUpdate
{
	UnitIdNet								id;
	GoodsItemInfoNet						item;
}*PCMDRepGameUnitGoodsUpdate;

//单位技能信息
typedef struct CMDRepGameUnitSkill
{
	UnitIdNet								id;
}*PCMDRepGameUnitSkill;





/*
 * 客户端消息
 */

//////////////////////////////////////////////////////////////////////////
//角色信息相关
#define CMD_C_GameRoleInfo											(0x1001)					//请求游戏角色
#define CMD_C_CreateGameRole										(0x1002)					//创建游戏角色
#define CMD_C_JoinGame												(0x1003)					//进入游戏

typedef struct CMDReqCreateGameRole
{
	nchar									sRoleName[GameUnitNameLen];
	byte									cbSex;
	uint									uModelId;

	void Create()
	{
		sRoleName[GameUnitNameLen - 1] = 0;
	}
}*PCMDReqCreateGameRole;


typedef struct CMDReqJoinGame
{
	byte									cbRoleIndex;
}*PCMDReqJoinGame;



//////////////////////////////////////////////////////////////////////////
//单位信息相关
#define CMD_C_GameUnitMove											(0x2001)					//单位移动
#define CMD_C_GameUnitAttack										(0x2002)					//单位攻击

typedef struct CMDReqGameUnitMove
{
	uint									uDirection;											//方向
	uint									uMoveType;											//移动类型
}*PCMDReqGameUnitMove;



typedef struct CMDReqGameUnitAttack
{
	uint									uSkillId;

	GameVec2Net								vecTargetPos;

	uint									uTargetId;
	uint									uTargetKind;
}*PCMDReqGameUnitAttack;




//////////////////////////////////////////////////////////////////////////
//单位命令
#define CMD_C_NPCCommand											(0x3001)					//NPC命令
#define CMD_C_GameCommand											(0x3002)					//游戏命令
typedef struct CMDReqNPCCommand : public GameCommandNet
{

}*PCMDReqNPCCommand;

typedef struct CMDReqGameCommand : public GameCommandNet
{
	nchar									sArgs[GameCommandLen][GameCommandArgsCount];
}*PCMDReqGameCommand;








#pragma pack()










#endif
