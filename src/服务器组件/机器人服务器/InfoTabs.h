/*****************************************************************
* File Name		: InfoTabs.h
* Description	: 
* Author		: 
* Date			: 2021-02-16 19:23:05
*****************************************************************/
#ifndef InfoTabs_H_2021_02_16_19_23_05
#define InfoTabs_H_2021_02_16_19_23_05



void InitInfoTabs(CTabCtrl* pTabCtrl);
void DrawTabInfo(CDC* pDC, CRect* rc);
void OnTabChange(uint uTabId);


#endif
