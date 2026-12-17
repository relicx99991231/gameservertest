/*****************************************************************
* File Name		: SyntaxDefines.h
* Description	: 
* Author		: 
* Date			: 2023-10-20 00:36:15
*****************************************************************/
#ifndef SyntaxDefines_H_2023_10_20_00_36_15
#define SyntaxDefines_H_2023_10_20_00_36_15



namespace SimpleScript {

	inline bool IsComponentDefine(const tchar* s)
	{
		if (tstrcmp(s, TEXT("component")) == 0)
		{
			return true;
		}

		return false;
	}

	inline bool IsComponentPublicKey(const tchar* s)
	{
		if (tstrcmp(s, TEXT("public")) == 0)
		{
			return true;
		}

		return false;
	}

	inline bool IsComponentPrivateKey(const tchar* s)
	{
		if (tstrcmp(s, TEXT("private")) == 0)
		{
			return true;
		}

		return false;
	}

	inline bool IsVariableDeclare(const tchar* s)
	{
		if (tstrcmp(s, TEXT("declare")) == 0)
		{
			return true;
		}

		return false;
	}

	inline bool IsFunctionDeclare(const tchar* s)
	{
		if (tstrcmp(s, TEXT("function")) == 0)
		{
			return true;
		}

		return false;
	}

	inline bool IsVariableType(const tchar* s)
	{
		if (tstrcmp(s, TEXT("number")) == 0 ||
			tstrcmp(s, TEXT("string")) == 0)
		{
			return true;
		}

		return false;
	}

	inline bool IsIf(const tchar* s)
	{
		if (tstrcmp(s, TEXT("if")) == 0)
		{
			return true;
		}

		return false;
	}

	inline bool IsElse(const tchar* s)
	{
		if (tstrcmp(s, TEXT("else")) == 0)
		{
			return true;
		}

		return false;
	}

	inline bool IsWhile(const tchar* s)
	{
		if (tstrcmp(s, TEXT("while")) == 0)
		{
			return true;
		}

		return false;
	}

	inline bool IsFor(const tchar* s)
	{
		if (tstrcmp(s, TEXT("for")) == 0)
		{
			return true;
		}

		return false;
	}

	inline bool IsBreak(const tchar* s)
	{
		if (tstrcmp(s, TEXT("break")) == 0)
		{
			return true;
		}

		return false;
	}

	inline bool IsContinue(const tchar* s)
	{
		if (tstrcmp(s, TEXT("continue")) == 0)
		{
			return true;
		}

		return false;
	}

	inline bool IsReturn(const tchar* s)
	{
		if (tstrcmp(s, TEXT("return")) == 0)
		{
			return true;
		}

		return false;
	}

	// if else while for switch case default break continue return
	inline bool IsFlowControl(const tchar* s)
	{
		if (IsIf(s) ||
			IsElse(s) ||
			IsWhile(s) ||
			IsFor(s) ||
			IsBreak(s) ||
			IsContinue(s) ||
			IsReturn(s)
			)
		{
			return true;
		}

		return false;
	}


	inline bool IsKeywords(const tchar* s)
	{
		if (IsComponentDefine(s) ||
			IsComponentPublicKey(s) || IsComponentPrivateKey(s) ||
			IsVariableDeclare(s) || IsFunctionDeclare(s) ||
			IsVariableType(s) || IsFlowControl(s)
			)
		{
			return true;
		}
	}
};







#endif
