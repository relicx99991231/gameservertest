/*****************************************************************
* File Name		: Lexer.h
* Description	: 
* Author		: 
* Date			: 2023-08-09 22:49:45
*****************************************************************/
#ifndef Lexer_H_2023_08_09_22_49_45
#define Lexer_H_2023_08_09_22_49_45




namespace SimpleScript
{
	enum TokenType
	{
		Token_None,										// 无

		//多字符符号
		Token_Or,										// ||
		Token_And,										// &&
		Token_LessEqual,								// <=
		Token_GreaterEqual,								// >=
		Token_IsEqual,									// ==
		Token_NotEqual,									// !=

		Token_Increment,								// ++
		Token_Decrement,								// --
		Token_AddAssign,								// +=
		Token_SubAssign,								// -=
		Token_MulAssign,								// *=
		Token_DivAssign,								// /=
		Token_ModAssign,								// %=
		Token_AndAssign,								// &=
		Token_OrAssign,									// |=
		Token_LeftShift,								// <<
		Token_RightShift,								// >>

		//单字符符号
		Token_Colon,									// :
		Token_Equal,									// =
		Token_LeftParen,								// (
		Token_RightParen,								// )
		Token_LeftBrace,								// {
		Token_RightBrace,								// }
		Token_LeftBracket,								// [
		Token_RightBracket,								// ]
		Token_Semicolon,								// ;
		Token_Comma,									// ,
		Token_Dot,										// .

		Token_Not,										// !
		Token_Less,										// <
		Token_Greater,									// >

		Token_Add,										// +
		Token_Sub,										// -
		Token_Mul,										// *
		Token_Div,										// /
		Token_Mod,										// %
		Token_BitAnd,									// &
		Token_BitOr,									// |
		Token_Question,									// ?
	


		Token_String,									// "
		Token_Number,									// 0-9
		Token_Key,										// 关键字
	};

	typedef struct Token
	{
		uint					uType;					// 类型
		tchar *					sValue;					// 值

		DebugInfo				debug;					// 调试信息
	}*PToken;


	class Lexer
	{
	private:
		uint					m_uTokenCount;			// 词法单元数量
		PToken					m_pToken;				// 词法单元

		uint					m_uTokenIndex;			// 当前词法单元索引


		tchar *					m_sScript;				// 解析脚本
		tchar *					m_sBuffer;				// 缓冲区
		uint					m_uLength;				// 长度

		DebugInfo				m_debug;				// 调试信息

	public:
		Lexer();
		~Lexer();

	private:
		void Reset();
		bool IsEOF(uint uSize = 0);
		void Move(uint uMoveCount, bool bNewRow = false);
		void SetToken(TokenType eType, tchar* sValue = NULL);


	public:
		bool Parse(tchar* sScript, uint uLength, pvoid pBuffer);

		PToken GetLastToken();
		PToken GetCurrToken(bool bMove = true);
		PToken GetNextToken(bool bMove = true);
		void MoveNextToken();

		DebugInfo GetCurrDebugInfo();
	};
};








#endif