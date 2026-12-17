/*****************************************************************
* File Name		: Compiler.h
* Description	: 
* Author		: 
* Date			: 2023-09-20 03:12:11
*****************************************************************/
#ifndef Compiler_H_2023_09_20_03_12_11
#define Compiler_H_2023_09_20_03_12_11


namespace SimpleScript {


	/*
	 * 编译逻辑：
	 *		首先加载component列表文件，然后加载所有的脚本文件，然后编译所有的脚本文件
	 *
	 *		BytesCode文件格式：
	 *			1. 文件头
	 *
	 *			导入组件：
	 *				组件名|组件版本|
	 *				组件名|组件版本|
	 *
	 *			导出数据
	 *				数据类型：函数|变量
	 *				数据名
	 *				数据地址
	 *
	 *			静态数据表
	 *				字符串表
	 * 
	 * 
	 *		component加载过程：
	 *			首先读取ByteCodes.
	 *			然后校验版本号
	 *			然后检查MD5
	 *			然后查找字节码，判断所有引用其他组件的代码，将偏移地址修改为实际地址
	 * 
	 * 
	 * 
	 * 
	 */

	typedef struct ImportAddressTable
	{
		tchar								sName[ComponetNameLen];
		uint								uVersion;
	}*PImportTable;

	typedef struct ExportTable
	{
		uint								uType;
		tchar								sName[ComponetNameLen];
		uint								uOffset;
	}*PExportTable;

	typedef struct ComponentASM
	{
		tchar								sName[ComponetNameLen];
		uint								uVersion;
		tchar								sMD5[MD5SLen];

		uint								uDataSegmentCount;
		uint								uImportTableCount;
		uint								uExportTableCount;
	};

	class Compiler
	{
		
	};
};



#endif
