#include "stdafx.h"

enum TabType
{
	TT_KernelInfo,
	TT_Max
};

const wchar g_sTabNames[TT_Max][NameLen] = {
	TEXT("内核信息")
};

static uint g_uTabType = TT_KernelInfo;


void DrawKernelInfo(CDC * pDC, CRect * rc)
{
	ConnectionInfo connInfo = FrameConnInfo;

	TCHAR sConnInfo[1024] = { 0 };

	_stprintf_s(sConnInfo, TEXT(
		"连接状态：\n"
		"	已经投递：%d\n"
		"	连接成功：%d\n"
		"	正在断开：%d\n"
		"\n"
		"缓存状态：\n"
		"	等待发送：%llu(字节)\n"
		"	等待发送：%llu(数据包)\n"
		"\n"
		"流量统计：\n"
		"	发送流量：%llu(字节)\n"
		"	发送流量：%llu(数据包)\n"
		"	发送速度：%llu(字节/秒)\n"
		"	发送速度：%llu(数据包/秒)"
	), connInfo.uCountConnecting, connInfo.uCountConnected, connInfo.uCountDisconnecting,
		connInfo.u64SendCacheLeftTotal, connInfo.u64SendPacketsLeftTotal,
		connInfo.u64SendBytesTotal, connInfo.u64SendPacketsTotal,
		connInfo.u64SendBytesSpeed, connInfo.u64SendPacketsSpeed);

	CRect rcKernelInfoA = *rc;

	rcKernelInfoA.top += 15;
	rcKernelInfoA.left += 2;

	pDC->DrawText(sConnInfo, rcKernelInfoA, DT_LEFT | DT_TOP | DT_NOCLIP | DT_EXPANDTABS);

	_stprintf_s(sConnInfo, TEXT(
		"\n"
		"\n"
		"\n"
		"\n"
		"\n"
		"\n"
		"\n"
		"\n"
		"\n"
		"\n"
		"接收流量：%llu(字节)\n"
		"接收流量：%llu(数据包)\n"
		"接收速度：%llu(字节/秒)\n"
		"接收速度：%llu(数据包/秒)"
	), connInfo.u64RecvBytesTotal, connInfo.u64RecvPacketsTotal, connInfo.u64RecvBytesSpeed, connInfo.u64RecvPacketsSpeed);

	CRect rcKernelInfoB = *rc;

	rcKernelInfoB.top += 15;
	rcKernelInfoB.left += rcKernelInfoB.right / 2;

	pDC->DrawText(sConnInfo, rcKernelInfoB, DT_LEFT | DT_TOP | DT_NOCLIP | DT_EXPANDTABS);
}

void InitInfoTabs(CTabCtrl* pTabCtrl)
{
	for (uint i = 0; i < TT_Max; i++)
	{
		pTabCtrl->InsertItem(i, g_sTabNames[i]);
	}
}

void DrawTabInfo(CDC* pDC, CRect * rc)
{
	switch (g_uTabType)
	{
	case TT_KernelInfo:
		{
			DrawKernelInfo(pDC, rc);
		}
		break;
	}
}

void OnTabChange(uint uTabId)
{
	if (uTabId >= TT_Max) return;

	g_uTabType = uTabId;
}