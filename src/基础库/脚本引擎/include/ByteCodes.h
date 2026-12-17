/*****************************************************************
* File Name		: ByteCodes.h
* Description	: 
* Author		: 
* Date			: 2023-09-08 22:29:42
*****************************************************************/
#ifndef ByteCodes_H_2023_09_08_22_29_42
#define ByteCodes_H_2023_09_08_22_29_42



namespace SimpleScript {

	/*
	 * 暂时不支持模块副本，只支持模块引用，比如 new Module 不支持
	 * 
	 * 
	 * 内存寻址分类
	 *		全局地址
	 *		模块地址（存于全局）
	 *		堆栈地址
	 * 
	 * 接口调用过程：
	 *		分配堆栈
	 *		调用接口，基础参数写入堆栈，传入堆栈地址
	 * 
	 * 
	 * 程序启动过程：
	 *		加载启动模块（配置）
	 *		调用启动模块的启动接口（配置）
	 * 
	 * 
	 * 内存布局：
	 *		全局变量列表
	 *		模块列表
	 *		
	 * 
	 * 
	 * 代码编译过程：
	 *		脚本引擎编译脚本，执行词法分析，生成Token列表
	 *		然后执行语法分析，生成语法树，如果存在导入模块，递归编译导入模块
	 *		然后生成字节码
	 * 
	 * 
	 * 
	 * 
	 * 模块函数调用过程：
	 *		OP: FunctionCall
	 *		ARG1: 函数地址，当前模块地址，为一个变量，变量值在加载模块时写入
	 *		ARG2:
	 * 
	 * 
	 * 
	 * 
	 * 
	 * 
	 * 
	 * 内存：
	 *		接口代码
	 *		全局变量
	 *		
	 *	
	 *	接口：
	 *		movG 0, 1		//全局变量0赋值为1
	 *		movS 0, 1		//堆栈变量0赋值为1
	 * 
	 * 
	 * 
	 * 
	 * 
	 * 
	 */



	/*
	 * 模块导出接口
	 *			接口名字
	 *			接口地址
	 *			接口参数
	 *			接口返回值
	 *			接口堆栈需求
	 * 
	 * 模块导出变量
	 *			变量名
	 *			变量地址
	 *			变量类型
	 * 
	 */

	typedef struct ImportTable
	{
		pvoid					pModules;

	}*PImportTable;

	
	typedef struct ImportModule
	{
		tchar					sModuleName[PathNameLen];
		tchar					sLinkName[PathNameLen];
	}*PImportModule;

	typedef struct Export
	{
		tchar					sName[PathNameLen];

		uint					uAddress;

		union
		{
			struct
			{
				uint			uVarType;
			}Variable;

			struct 
			{
				uint			uRetType;
				uint			uParamCount;
				uint			uParamTypes[ParamCountMax];
			}Function;
		}Data;
	}*PExport;

	typedef struct ImportModules
	{
		uint					uCount;
		PImportModule			pModules;
	}*PImportModules;




	typedef struct Module
	{
		//导入模块
		ImportModules			imports;



		uint					uByteCodesSize;
		pbyte					cbByteCodes;
	}*PModule;

	class ScriptModule
	{
	private:
		uint					m_uImportModuleCount;
		ScriptModule*			m_pImportModules;

		uint					m_uByteCodesSize;
		pbyte					m_cbByteCodes;

	public:

	};

}





#endif
