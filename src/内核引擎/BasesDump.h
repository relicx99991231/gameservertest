/*****************************************************************
* File Name		: BasesDump.h
* Description	: Dump.
* Author		: 
* Date			: 2015-9-4 16:32:01
*****************************************************************/



#ifndef BasesDump_H_2015_9_4_16_32_01
#define BasesDump_H_2015_9_4_16_32_01

#pragma once

void InitMiniDump();

int ExceptionDealer(LPEXCEPTION_POINTERS p_exinfo, const wchar * sFile, int nLine);



#define ExceptionCatchBegin()			{ \
											LPEXCEPTION_POINTERS pExceptionInfo = NULL; \
											__try \
											{

#define ExceptionCatching()		} \
											__except(pExceptionInfo = GetExceptionInformation(), ExceptionDealer(pExceptionInfo, __FUNCTIONW__, __LINE__)) \
											{

#define ExceptionCatchEnd()					} \
										}






#endif
