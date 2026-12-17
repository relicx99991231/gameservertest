#include "pch.h"
using namespace SimpleScript;

thread_local ScriptException gThreadSafeException;

ScriptException::ScriptException()
{

}

ScriptException::~ScriptException()
{

}

void ScriptException::OnException(uint uErrCode, DebugInfo debug, tchar* sMsg)
{
	/*
	if (pThreadSafeException == NULL)
	{
		pThreadSafeException = GNew ScriptException();

		if (pThreadSafeException == NULL)
		{
			throw "ScriptException::OnException() GNew ScriptException() failed!";
		}
	}
	*/

	ZeroMemory(&gThreadSafeException.m_info, sizeof(gThreadSafeException.m_info));

	gThreadSafeException.m_info.uCode = uErrCode;
	gThreadSafeException.m_info.debug = debug;

	if (sMsg != NULL)
	{
#pragma warning(disable:4996)
		tstrncpy(gThreadSafeException.m_info.sDesc, sMsg, ScriptExceptionStrLen);
#pragma warning(default:4996)
	}

	throw &gThreadSafeException;
}
