/*****************************************************************
* File Name		: ServerFrame.h
* Description	: 
* Author		:
* Date			: 2018-12-20 10:18:31
*****************************************************************/




#ifndef ServerFrame_H_2018_12_20_10_18_31
#define ServerFrame_H_2018_12_20_10_18_31






// CServerFrameApp:
// 有关此类的实现，请参阅 ServerFrame.cpp
//

class CServerFrameApp : public CWinApp
{
public:
	CServerFrameApp();

	// 重写
public:
	virtual BOOL InitInstance();

	// 实现

	DECLARE_MESSAGE_MAP()
};

extern CServerFrameApp theApp;















#endif
