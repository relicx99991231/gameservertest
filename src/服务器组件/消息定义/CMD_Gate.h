/*****************************************************************
* File Name		: CMD_Gate.h
* Description	: 
* Author		: 
* Date			: 2020-07-07 10:49:37
*****************************************************************/
#ifndef CMD_Gate_H_2020_07_07_10_49_37
#define CMD_Gate_H_2020_07_07_10_49_37

#pragma pack(push, 1)

enum MainId_Gate
{
	MainId_Gate_Register										= 0x0001,					//注册
	MainId_Gate_Notice											= 0x0002,					//通知消息
	MainId_Gate_NetMessage										= 0x0003,					//网络消息
};

enum SubId_Gate_Register
{
	SubId_Gate_Register_Req_Register							= 0x0001,					//注册

	SubId_Gate_Register_Rep_RegisterSuccess						= 0x1001,					//注册成功
	SubId_Gate_Register_Rep_RegisterFailure						= 0x1002,					//注册失败
};

typedef struct tagSubGateRegisterReq_Register
{
	ushort				usGateId;
	wchar				sAddress[IPLen];
}SubGateRegisterReq_Register, *PSubGateRegisterReq_Register;

typedef struct tagSubGateRegisterRep_RegisterSuccess
{
#define MasterCountMax						100

#define MasterType_LoginServer				1
#define MasterType_GameServer				2

	byte				cbMasterType;
	ushort				usListenPort;
	ushort				usListenLimit;
	wchar				sMasterName[NameLen];
}SubGateRegisterRep_RegisterSuccess, *PSubGateRegisterRep_RegisterSuccess;

typedef struct tagSubGateRegisterRep_RegisterFailure
{
	wchar				sErrMsg[ErrMsgLen];
}SubGateRegisterRep_RegisterFailure, *PSubGateRegisterRep_RegisterFailure;




enum SubId_Gate_Notice
{
	SubId_Gate_Notice_NetworkShut								= 0x0001,					//断开连接
	SubId_Gate_Notice_NetBatchId								= 0x0002,					//批次ID
};


typedef struct tagSubGateNotice_NetworkShut
{
	uint				uNetSocketId;
	uint				uUserId;
}SubGateNotice_NetworkShut, *PSubGateNotice_NetworkShut;

typedef struct tagSubGateNotice_NetBatchId
{
	uint				uNetSocketId;
	uint				uUserId;
	uint				uBatchId;
	byte				cbEnable;
}SubGateNotice_NetBatchId, *PSubGateNotice_NetBatchId;

enum SubId_Gate_NetMessage
{
	SubId_Gate_NetMessage_Message								= 0x0001,					//网络消息
};

typedef struct SubGateNetMessage_Message
{
	uint				uNetSocketId;
	uint				uNetIP;
	uint				uUserId;
	uint				uBatchId;															//广播Id
	ushort				usMainId;															//主Id
	ushort				usSubId;															//子Id
	uint				uSendIndex;															//发送索引
	uint				uRecvIndex;															//接收索引
	ushort				usDataSize;															//消息大小
}*PSubGateNetMessage_Message;


#pragma pack()

#endif