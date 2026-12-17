#include "pch.h"

using namespace SimpleScript;



#define TemploryBufferSize						(1024*1024)

thread_local uint g_uTempBufferSize = 0;
thread_local pbyte g_pTempBuffer = NULL;


pbyte GetTemploryBuffer(uint uSize)
{
	uint uAllocSize = 0;

	if (g_uTempBufferSize == 0)
	{
		uAllocSize = TemploryBufferSize;
	}

	if (uSize > g_uTempBufferSize && uSize > uAllocSize)
	{
		uAllocSize = ((uSize / TemploryBufferSize) + 1) * TemploryBufferSize;
	}

	if (uAllocSize > 0)
	{
		if (g_pTempBuffer != NULL)
		{
			SafeDeleteArray(g_pTempBuffer);
		}
	}

	if (g_pTempBuffer == NULL)
	{
		g_pTempBuffer = GNew byte[uAllocSize];

		if (g_pTempBuffer == NULL)
		{
			throw TEXT("¡Ÿ ±ª∫¥Ê…Í«Î ß∞‹");
		}

		g_uTempBufferSize = uAllocSize;
	}

	return g_pTempBuffer;
}
