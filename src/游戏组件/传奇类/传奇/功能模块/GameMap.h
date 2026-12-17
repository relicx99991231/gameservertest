/*****************************************************************
* File Name		: GameMap.h
* Description	: 
* Author		: 
* Date			: 2021-09-08 16:54:47
*****************************************************************/
#ifndef GameMap_H_2021_09_08_16_54_47
#define GameMap_H_2021_09_08_16_54_47

/*
 *
 * 客户端资源结构：
 *				Map：地图信息
 *				Wav：声音信息
 *				Data：资源数据
 * 
 * Data内容：
 *		Tiles0-N： 每个Tile存储1024个地砖数据
 *		UI0-N：每个UI存储1024个UI资源
 */






#pragma pack(push, 1)

#define GameMapWidthMax						(2048)
#define GameMapHeightMax					(2048)

typedef struct GameMapHead
{
	int								nWidth;
	int								nHeight;
	int								nExValues[20];
}*PGameMapHead;

typedef struct GameMapBlockInfo
{
	uint							uTileTextureIndex;						//地砖纹理索引，
	uint							uDecorationModIndex;					//地面装饰物模型索引，模型放置坐标为坐标点中心坐标
	uint							uBuildModIndex;							//地面建筑模型索引，模型放置坐标为坐标点中心坐标
	byte							cbForbidMove;
}*PGameMapBlockInfo;

#pragma pack(pop)



#endif
