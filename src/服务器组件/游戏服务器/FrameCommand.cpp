#include "stdafx.h"























bool FrameService::OnCommandEvent(uint uId, pvoid pvData, ushort usDataSize)
{
	if (uId > CommandId_TableFrameBase)
	{
		uint uCommandIdTable = uId - CommandId_TableFrameBase;

		ushort usTableCommandId = (ushort)uCommandIdTable % CommandId_TableFrameRange;
		ushort usTableId = (ushort)uCommandIdTable / CommandId_TableFrameRange;

		TableFrame* pTableFrame = TableFrameManager::GetInstance()->FindTable(usTableId);

		if (pTableFrame == NULL)
		{
			return false;
		}

		return pTableFrame->OnGameCommand(usTableCommandId, pvData, usDataSize);
	}

	bool bRet = false;

	
	return bRet;
}