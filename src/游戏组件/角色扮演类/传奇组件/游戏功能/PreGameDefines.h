/*****************************************************************
* File Name		: PreGameDefines.h
* Description	: 
* Author		: 
* Date			: 2022-05-07 10:13:27
*****************************************************************/
#ifndef PreGameDefines_H_2022_05_07_10_13_27
#define PreGameDefines_H_2022_05_07_10_13_27


class GameRole;


typedef struct ConnInfo
{
	uint								uUserId;
	uint								uGateSocket;
	uint								uUserSocket;
	uint								uUserAddress;
}*PConnInfo;


typedef HashTable<uint, GameRole*>		GameRoleMap;


#endif
