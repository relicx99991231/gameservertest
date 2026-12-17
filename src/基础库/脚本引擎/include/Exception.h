/*****************************************************************
* File Name		: Exception.h
* Description	: 
* Author		: 
* Date			: 2023-08-09 22:48:42
*****************************************************************/
#ifndef Exception_H_2023_08_09_22_48_42
#define Exception_H_2023_08_09_22_48_42



namespace SimpleScript
{
	typedef struct ScriptErrorInfo
	{
		uint							uCode;

		DebugInfo						debug;

		tchar							sDesc[ScriptExceptionStrLen];
	}*PScriptErrorInfo;

	class ScriptException : public IScriptException
	{
	private:
		ScriptErrorInfo					m_info;

	public:
		ScriptException();
		~ScriptException();

	public:
		virtual uint GetExceptionCode() { return this->m_info.uCode; }
		virtual DebugInfo GetExceptionDebugInfo() { return this->m_info.debug; }
		virtual tchar* GetExceptionDesc() { return this->m_info.sDesc; }


	public:
		static void OnException(uint uErrCode, DebugInfo debug, tchar* sMsg = NULL);
	};
};








#endif
