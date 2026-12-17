/*****************************************************************
* File Name		: FrameCommonLogButtons.h
* Description	: 
* Author		: 
* Date			: 2022-11-16 17:12:04
*****************************************************************/
#ifndef FrameCommonLogButtons_H_2022_11_16_17_12_04
#define FrameCommonLogButtons_H_2022_11_16_17_12_04


typedef struct LogButtonInfo
{
	RECT						range;

	CWnd *						parent;

	RECT						rect;
	uint						idbegin;

	uint						uButtonWidth;
	uint						uButtonHeight;
	uint						uWidthDistance;
	uint						uHeightDistance;

	byte						cbLogUse[LogType_Max];
	wchar						sName[LogType_Max][32];

	void InitRect()
	{
		this->rect.left = this->range.left;
		this->rect.top = this->range.top;
		this->rect.right = this->rect.left + this->uButtonWidth;
		this->rect.bottom = this->rect.top + this->uButtonHeight;
	}

	void IncreaseRect(bool bNewLine = false)
	{
		if (bNewLine == false &&
			(this->rect.right + this->uWidthDistance + this->uButtonWidth) <= (uint)this->range.right)
		{
			this->rect.left = this->rect.right + this->uWidthDistance;
			this->rect.right = this->rect.left + this->uButtonWidth;
		}
		else
		{
			this->rect.left = this->range.left;
			this->rect.top = this->rect.bottom + this->uHeightDistance;
			this->rect.right = this->rect.left + this->uButtonWidth;
			this->rect.bottom = this->rect.top + this->uButtonHeight;
		}
	}
}*PLogButtonInfo;


extern PLogButtonInfo g_pLogButtonInfo;

#define UseLogButton			PLogButtonInfo g_pLogButtonInfo = NULL;

#define ThrowCreateLogButtonException(id, err)			{ \
		wchar sTemp[32] = { 0 }; \
		swprintf_s(sTemp, TEXT("创建日志按钮[%d]失败，%s！"), id, err); \
		throw sTemp; \
	}


inline bool CreateLogButton(uint id, const wchar * sName)
{
	if (g_pLogButtonInfo->cbLogUse[id] != 1)
	{
		ThrowCreateLogButtonException(id, TEXT("Id未注册"));
		return false;
	}

	CButton* pButton = GNew CButton();

	if (pButton->Create(sName, WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX, g_pLogButtonInfo->rect, g_pLogButtonInfo->parent, g_pLogButtonInfo->idbegin + id) == FALSE)
	{
		ThrowCreateLogButtonException(id, TEXT("创建失败"));
		return false;
	}

	CFont* font = g_pLogButtonInfo->parent->GetFont();

	pButton->SetFont(font);

	//pButton->ShowWindow(SW_SHOWNORMAL);

	g_pLogButtonInfo->IncreaseRect();

	return true;
}

inline void InitializeLogButton()
{
	g_pLogButtonInfo = GNew LogButtonInfo;
	ZeroMemory(g_pLogButtonInfo, sizeof(LogButtonInfo));

	for (auto i = 0; i < LogType_KernelMax; i++)
	{
		if (g_sLogTypeName[i][0] == 0) continue;

		g_pLogButtonInfo->cbLogUse[i] = 1;
		wcscpy_s(g_pLogButtonInfo->sName[i], g_sLogTypeName[i]);
	}
}

inline void RegisterLogButton(uint id, const wchar * name)
{
	if (id < LogType_UserCustom || id >= LogType_Max || g_pLogButtonInfo->cbLogUse[id] != 0)
	{
		ThrowCreateLogButtonException(id, TEXT("Id已经注册或者不在自定义范围"));
		return;
	}

	g_pLogButtonInfo->cbLogUse[id] = 1;
	wcscpy_s(g_pLogButtonInfo->sName[id], name);
}

inline void InitializeLogButton(RECT rc, CWnd * parent, uint idbegin)
{
	// width 64 height 10
	g_pLogButtonInfo->range = rc;
	g_pLogButtonInfo->parent = parent;
	g_pLogButtonInfo->idbegin = idbegin;

	g_pLogButtonInfo->uButtonWidth = 100;
	g_pLogButtonInfo->uButtonHeight = 15;
	g_pLogButtonInfo->uWidthDistance = 12;
	g_pLogButtonInfo->uHeightDistance = 10;

	g_pLogButtonInfo->InitRect();

	for (int i = 0; i < LogType_KernelMax; i++)
	{
		if (g_pLogButtonInfo->cbLogUse[i] == 0) continue;

		if (CreateLogButton(i, g_pLogButtonInfo->sName[i]) == false) return;
	}

	g_pLogButtonInfo->IncreaseRect(true);

	for (int i = LogType_UserCustom; i < LogType_Max; i++)
	{
		if (g_pLogButtonInfo->cbLogUse[i] == 0) continue;

		if (CreateLogButton(i, g_pLogButtonInfo->sName[i]) == false) return;
	}
}










#endif
