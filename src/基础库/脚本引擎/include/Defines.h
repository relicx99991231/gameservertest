/*****************************************************************
* File Name		: ScriptDefines.h
* Description	: 
* Author		: 
* Date			: 2023-08-04 20:33:56
*****************************************************************/
#ifndef ScriptDefines_H_2023_08_04_20_33_56
#define ScriptDefines_H_2023_08_04_20_33_56

namespace SimpleScript
{
	//////////////////////////////////////////////////////////////////////////
	//基础定义

	enum ScriptErrors
	{
		E_Success,										// 成功

		E_MemoryAllocateFailed,							// 内存分配失败

		//词法分析错误
		E_UnknownToken						= 0x1000,	// 未知的词法单元
		E_NoStringEnd,									// 字符串结束符未找到

		//语法分析错误
		E_SyntaxError						= 0x2000,	// 语法错误开始
		E_SyntaxException,								// 语法异常
		E_SyntaxNotSupport,								// 不支持的语法
		E_SyntaxInvalidIdentifier,						// 无效标识符
		E_SyntaxInvalidKeyword,							// 无效关键字
		E_SyntaxInvalidExpression,						// 无效表达式
		E_SyntaxRequireIdentifier,						// 缺少标识符
		E_SyntaxRequireKeywords,						// 缺少关键字
		E_SyntaxRequireEnd,								// 缺少结束符
		E_SyntaxRepeatDefine,							// 重复定义
		E_SyntaxRequireLeftParen,						// 缺少左小括号
		E_SyntaxRequireRightParen,						// 缺少右小括号
		E_SyntaxRequireLeftBrace,						// 缺少左大括号
		E_SyntaxRequireRightBrace,						// 缺少右大括号
		E_SyntaxRequireLeftBracket,						// 缺少左中括号
		E_SyntaxRequireRightBracket,					// 缺少右中括号
		E_SyntaxRequireColon,							// 缺少冒号
		E_SyntaxRequireExpression,						// 缺少表达式


		//链接错误
	};

	#define ScriptExceptionStrLen			(256)		// 脚本异常字符串长度
	#define ScriptKeywordStrLen				(256)		// 脚本关键字字符串长度


	typedef struct DebugInfo
	{
		uint					uCol;					// 列
		uint					uRow;					// 行
		uint					uOffset;				// 偏移
	}*PDebugInfo;

	//数据库接口
	class IScriptException
	{
	public:
		virtual uint GetExceptionCode() = 0;
		virtual DebugInfo GetExceptionDebugInfo() = 0;
		virtual tchar* GetExceptionDesc() = 0;
	};
};





#endif
