#include "BasesIncludes.h"



#define MakePointer(t, p, offset)			((t)((pbyte)(p) + offset))
//#define IfFalseReturnFalse(x)				if (!(x)) return FALSE

#define UseDOSHeader(x)						PIMAGE_DOS_HEADER pImageDosHeader = (PIMAGE_DOS_HEADER)(x)
#define UseNTHeader(x)						PIMAGE_NT_HEADERS pImageNtHeader = MakePointer(PIMAGE_NT_HEADERS, (x), pImageDosHeader->e_lfanew)
#define UseSectionHeader()					PIMAGE_SECTION_HEADER pImageSectionHeader = MakePointer(PIMAGE_SECTION_HEADER, pImageNtHeader, sizeof(IMAGE_NT_HEADERS))

typedef BOOL (WINAPI* ProcDllMain)(HMODULE, DWORD, LPVOID);

BOOL IsValidPEFormat(PMemoryLibHandle pHandle, LPVOID lpMemoryBuffer, DWORD dwSize)
{
	if (dwSize < sizeof(IMAGE_DOS_HEADER)) return FALSE;

	// Get the DOS header
	UseDOSHeader(lpMemoryBuffer);

	// Check the MZ signature
	if (IMAGE_DOS_SIGNATURE != pImageDosHeader->e_magic) return FALSE;

	if (dwSize < (pImageDosHeader->e_lfanew + sizeof(IMAGE_NT_HEADERS))) return FALSE;

	// Check PE signature
	UseNTHeader(lpMemoryBuffer);

	if (IMAGE_NT_SIGNATURE != pImageNtHeader->Signature) return FALSE;

	if ((pImageNtHeader->FileHeader.Characteristics & IMAGE_FILE_DLL) == 0) return FALSE;

	if (IMAGE_FILE_MACHINE_AMD64 == pImageNtHeader->FileHeader.Machine)
	{
		if (IMAGE_NT_OPTIONAL_HDR64_MAGIC != pImageNtHeader->OptionalHeader.Magic) return FALSE;
	}

	if (pImageNtHeader->FileHeader.SizeOfOptionalHeader != sizeof(IMAGE_OPTIONAL_HEADER)) return FALSE;

	UseSectionHeader();

	for (int i = 0; i < pImageNtHeader->FileHeader.NumberOfSections; i++)
	{
		if ((pImageSectionHeader[i].PointerToRawData + pImageSectionHeader[i].SizeOfRawData) > dwSize) return FALSE;
	}

	return TRUE;
}

DWORD GetAlignedSize(DWORD dwOrigin, DWORD dwAlignment)
{
	return (dwOrigin + dwAlignment - 1) / dwAlignment * dwAlignment;
}

BOOL CalcTotalImageSize(PMemoryLibHandle pHandle, LPVOID lpMemoryBuffer)
{
	UseDOSHeader(lpMemoryBuffer);
	UseNTHeader(lpMemoryBuffer);
	UseSectionHeader();

	DWORD dwSize = 0;

	DWORD dwAlign = pImageNtHeader->OptionalHeader.SectionAlignment; //段对齐字节数

	// 计算所有头的尺寸。包括dos, coff, pe头和段表的大小

	dwSize = GetAlignedSize(pImageNtHeader->OptionalHeader.SizeOfHeaders, dwAlign);

	// 计算所有节的大小
	for (int i = 0; i < pImageNtHeader->FileHeader.NumberOfSections; i++)
	{
		//得到该节的大小
		DWORD dwCodeSize = pImageSectionHeader[i].Misc.VirtualSize;

		DWORD dwLoadSize = pImageSectionHeader[i].SizeOfRawData;

		DWORD dwMaxSize = (dwLoadSize > dwCodeSize) ? (dwLoadSize) : (dwCodeSize);

		DWORD dwSectionSize = GetAlignedSize(pImageSectionHeader[i].VirtualAddress + dwMaxSize, dwAlign);

		if (dwSize < dwSectionSize)
			dwSize = dwSectionSize; //Use the Max;
	}

	if (dwSize == 0) return FALSE;

	pHandle->dwImageSize = dwSize;

	return TRUE;
}

void CopyDllDatas(PMemoryLibHandle pHandle, LPVOID lpMemoryBuffer)
{
	// 计算需要复制的PE头+段表字节数
	UseDOSHeader(lpMemoryBuffer);
	UseNTHeader(lpMemoryBuffer);
	UseSectionHeader();

	DWORD dwHeaderSize = pImageNtHeader->OptionalHeader.SizeOfHeaders;

	DWORD dwSectionSize = pImageNtHeader->FileHeader.NumberOfSections * sizeof(IMAGE_SECTION_HEADER);

	DWORD dwMoveSize = dwHeaderSize + dwSectionSize;

	//复制头和段信息
	memmove(pHandle->lpAllocAddress, lpMemoryBuffer, dwMoveSize);

	//复制每个节
	for (int i = 0; i < pImageNtHeader->FileHeader.NumberOfSections; i++)
	{
		PIMAGE_SECTION_HEADER pSectionHeadTemp = &pImageSectionHeader[i];

		if (pSectionHeadTemp->VirtualAddress == 0 ||
			pSectionHeadTemp->SizeOfRawData == 0)
		{
			continue;
		}

		// 定位该节在内存中的位置
		LPVOID lpSectionAddress = MakePointer(LPVOID, pHandle->lpAllocAddress, pSectionHeadTemp->VirtualAddress);
		LPVOID lpRawData = MakePointer(LPVOID, lpMemoryBuffer, pSectionHeadTemp->PointerToRawData);

		// 复制段数据到虚拟内存
		memmove(lpSectionAddress, lpRawData, pSectionHeadTemp->SizeOfRawData);
	}
}



BOOL DoRelocation(PMemoryLibHandle pHandle)
{
	/* 重定位表的结构：

	// DWORD sectionAddress, DWORD size (包括本节需要重定位的数据)

	// 例如 1000节需要修正5个重定位数据的话，重定位表的数据是

	// 00 10 00 00 14 00 00 00 xxxx xxxx xxxx xxxx xxxx 0000

	// ———– ———– —-

	// 给出节的偏移总尺寸=8+6*2 需要修正的地址用于对齐4字节

	// 重定位表是若干个相连，如果address 和 size都是0 表示结束

	// 需要修正的地址是12位的，高4位是形态字，intel cpu下是3

	*/

	//假设NewBase是0×600000,而文件中设置的缺省ImageBase是0×400000,则修正偏移量就是0×200000

	UseDOSHeader(pHandle->lpAllocAddress);
	UseNTHeader(pHandle->lpAllocAddress);

	LONGLONG lDelta = (pbyte)pHandle->lpAllocAddress - (pbyte)pImageNtHeader->OptionalHeader.ImageBase;

	if (lDelta == 0)
	{
		return TRUE;
	}

	if (0 == pImageNtHeader->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC].VirtualAddress ||
		0 == pImageNtHeader->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC].Size)
	{
		return TRUE;
	}

	//注意重定位表的位置可能和硬盘文件中的偏移地址不同，应该使用加载后的地址
	PIMAGE_BASE_RELOCATION pImageBaseRelocation =
		MakePointer(PIMAGE_BASE_RELOCATION, pHandle->lpAllocAddress,
			pImageNtHeader->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC].VirtualAddress);

	if (pImageBaseRelocation == NULL)
	{
		pHandle->dwErrorCode = MemoryDll_InvalidRelocationBase;
		return FALSE;
	}

	//开始扫描重定位表
	while ((pImageBaseRelocation->VirtualAddress + pImageBaseRelocation->SizeOfBlock) != 0) 
	{
		PWORD pRelocationData = MakePointer(PWORD, pImageBaseRelocation, sizeof(IMAGE_BASE_RELOCATION));

		//计算本节需要修正的重定位项（地址）的数目
		int NumberOfRelocationData = (pImageBaseRelocation->SizeOfBlock - sizeof(IMAGE_BASE_RELOCATION)) / sizeof(WORD);

		for (int i = 0; i < NumberOfRelocationData; i++)
		{
			if ((pRelocationData[i] >> 12) == IMAGE_REL_BASED_HIGHLOW)
			{
				PDWORD pAddress = 
					(PDWORD)((uint64)pHandle->lpAllocAddress + pImageBaseRelocation->VirtualAddress + (pRelocationData[i] & 0x0FFF));
				*pAddress += (DWORD)lDelta;
			}

			if ((pRelocationData[i] >> 12) == IMAGE_REL_BASED_DIR64)
			{
				PULONGLONG pAddress =
					(PULONGLONG)((uint64)pHandle->lpAllocAddress + pImageBaseRelocation->VirtualAddress + (pRelocationData[i] & 0x0FFF));
				*pAddress += lDelta;
			}
		}

		//转移到下一个节进行处理
		pImageBaseRelocation = MakePointer(PIMAGE_BASE_RELOCATION, pImageBaseRelocation, pImageBaseRelocation->SizeOfBlock);
	}

	return TRUE;
}



BOOL FillRavAddress(PMemoryLibHandle pHandle)
{
	// 引入表实际上是一个 IMAGE_IMPORT_DESCRIPTOR 结构数组，全部是0表示结束
	// 数组定义如下：
	//
	// DWORD OriginalFirstThunk; // 0表示结束，否则指向未绑定的IAT结构数组
	// DWORD TimeDateStamp;
	// DWORD ForwarderChain; // -1 if no forwarders
	// DWORD Name; // 给出DLL的名字
	// DWORD FirstThunk; // 指向IAT结构数组的地址(绑定后，这些IAT里面就是实际的函数地址)

	UseDOSHeader(pHandle->lpAllocAddress);
	UseNTHeader(pHandle->lpAllocAddress);

	if (pImageNtHeader->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT].VirtualAddress == 0 ||
		pImageNtHeader->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT].Size == 0)
	{
		//没有导入表
		return TRUE;
	}

	PIMAGE_IMPORT_DESCRIPTOR pImageImportDescriptor =
		MakePointer(PIMAGE_IMPORT_DESCRIPTOR, pHandle->lpAllocAddress,
			pImageNtHeader->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT].VirtualAddress);

	for (; pImageImportDescriptor->Name; pImageImportDescriptor++)
	{
		PCHAR pDllName = MakePointer(PCHAR, pHandle->lpAllocAddress, pImageImportDescriptor->Name);

		//获取依赖模块
		HMODULE hMod = GetModuleHandleA(pDllName);

		//加载依赖模块
		if (hMod == NULL) hMod = LoadLibraryA(pDllName);

		if (hMod == NULL)
		{
			pHandle->dwErrorCode = MemoryDll_ImportDepsModuleFailed;
			return FALSE;
		}

		PIMAGE_THUNK_DATA pOriginalThunk = NULL;
		if (pImageImportDescriptor->OriginalFirstThunk)
		{
			pOriginalThunk = MakePointer(PIMAGE_THUNK_DATA, pHandle->lpAllocAddress, pImageImportDescriptor->OriginalFirstThunk);
		}
		else
		{
			pOriginalThunk = MakePointer(PIMAGE_THUNK_DATA, pHandle->lpAllocAddress, pImageImportDescriptor->FirstThunk);
		}

		// IAT thunk
		PIMAGE_THUNK_DATA pIATThunk = MakePointer(PIMAGE_THUNK_DATA, pHandle->lpAllocAddress, pImageImportDescriptor->FirstThunk);


		for (; pOriginalThunk->u1.AddressOfData; pOriginalThunk++, pIATThunk++)
		{
			FARPROC lpFunction = NULL;

			if (IMAGE_SNAP_BY_ORDINAL(pOriginalThunk->u1.Ordinal)) {
				lpFunction = ::GetProcAddress(hMod, (LPCSTR)IMAGE_ORDINAL(pOriginalThunk->u1.Ordinal));
			}
			else {
				PIMAGE_IMPORT_BY_NAME pImageImportByName =
					MakePointer(PIMAGE_IMPORT_BY_NAME, pHandle->lpAllocAddress, pOriginalThunk->u1.AddressOfData);

				lpFunction = ::GetProcAddress(hMod, (LPCSTR) & (pImageImportByName->Name));
			}

			pIATThunk->u1.Function = (ULONGLONG)lpFunction;
		}
	}

	return TRUE;
}

BOOL ProtectVirtualMemory(PMemoryLibHandle pHandle)
{
	UseDOSHeader(pHandle->lpAllocAddress);
	UseNTHeader(pHandle->lpAllocAddress);

	DWORD dwOldProtect;
	if (VirtualProtect(pHandle->lpAllocAddress, pHandle->dwImageSize, PAGE_EXECUTE_READWRITE, &dwOldProtect) == FALSE)
	{
		pHandle->dwErrorCode = MemoryDll_VirtualProtectFailed;
		return FALSE;
	}

	/*
	int ProtectionMatrix[2][2][2] = {
		{
			// not executable
			{PAGE_NOACCESS, PAGE_WRITECOPY},
			{PAGE_READONLY, PAGE_READWRITE},
		},
		{
			// executable
			{PAGE_EXECUTE, PAGE_EXECUTE_WRITECOPY},
			{PAGE_EXECUTE_READ, PAGE_EXECUTE_READWRITE},
		},
	};

	ULONGLONG ulBaseHigh = ((ULONGLONG)pHandle->lpAllocAddress & 0xffffffff00000000);

	int nNumberOfSections = pImageNtHeader->FileHeader.NumberOfSections;
	PIMAGE_SECTION_HEADER pImageSectionHeader =
		MakePointer(PIMAGE_SECTION_HEADER, pImageNtHeader, sizeof(IMAGE_NT_HEADERS));

	for (int i = 0; i < nNumberOfSections; i++)
	{
		DWORD protectFlag = 0;
		DWORD oldProtect = 0;
		BOOL isExecutable = FALSE;
		BOOL isReadable = FALSE;
		BOOL isWritable = FALSE;

		BOOL isNotCache = FALSE;
		ULONGLONG dwSectionBase = (pImageSectionHeader[i].Misc.PhysicalAddress | ulBaseHigh);
		DWORD dwSecionSize = pImageSectionHeader[i].SizeOfRawData;
		if (0 == dwSecionSize)
			continue;

		// This section is in this page
		DWORD dwSectionCharacteristics = pImageSectionHeader[i].Characteristics;

		// Discardable
		if (dwSectionCharacteristics & IMAGE_SCN_MEM_DISCARDABLE) {
			VirtualFree((LPVOID)dwSectionBase, dwSecionSize, MEM_DECOMMIT);
			continue;
		}

		// Executable
		if (dwSectionCharacteristics & IMAGE_SCN_MEM_EXECUTE)
			isExecutable = TRUE;

		// Readable
		if (dwSectionCharacteristics & IMAGE_SCN_MEM_READ)
			isReadable = TRUE;

		// Writable
		if (dwSectionCharacteristics & IMAGE_SCN_MEM_WRITE)
			isWritable = TRUE;

		if (dwSectionCharacteristics & IMAGE_SCN_MEM_NOT_CACHED)
			isNotCache = TRUE;

		protectFlag = ProtectionMatrix[isExecutable][isReadable][isWritable];
		if (isNotCache)
			protectFlag |= PAGE_NOCACHE;
		if (!pfnVirtualProtect((LPVOID)dwSectionBase, dwSecionSize, protectFlag, &oldProtect)) {
			pMemModule->dwErrorCode = MMEC_PROTECT_SECTION_FAILED;
			return FALSE;
		}
	}
	*/

	return TRUE;
}

BOOL ExecuteTLSCallback(PMemoryLibHandle pHandle)
{
	UseDOSHeader(pHandle->lpAllocAddress);
	UseNTHeader(pHandle->lpAllocAddress);

	IMAGE_DATA_DIRECTORY imageDirectoryEntryTls = pImageNtHeader->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_TLS];

	if (imageDirectoryEntryTls.VirtualAddress == 0)
	{
		return TRUE;
	}

	PIMAGE_TLS_DIRECTORY pTLS = MakePointer(PIMAGE_TLS_DIRECTORY, pHandle->lpAllocAddress, imageDirectoryEntryTls.VirtualAddress);

	PIMAGE_TLS_CALLBACK* pfnTLSCallback = (PIMAGE_TLS_CALLBACK*)pTLS->AddressOfCallBacks;

	if (pfnTLSCallback)
	{
		while (*pfnTLSCallback)
		{
			(*pfnTLSCallback)(pHandle->lpAllocAddress, DLL_PROCESS_ATTACH, NULL);
			pfnTLSCallback++;
		}
	}

	return TRUE;
}

BOOL CallModuleEntry(PMemoryLibHandle pHandle, DWORD dwReason)
{
	UseDOSHeader(pHandle->lpAllocAddress);
	UseNTHeader(pHandle->lpAllocAddress);

	ProcDllMain pfnModuleEntry = NULL;

	if (pImageNtHeader->OptionalHeader.AddressOfEntryPoint == 0)
	{
		pHandle->dwErrorCode = MemoryDll_InvalidEntryPoint;
		return FALSE;
	}

	pfnModuleEntry = MakePointer(ProcDllMain, pHandle->lpAllocAddress, pImageNtHeader->OptionalHeader.AddressOfEntryPoint);

	if (pfnModuleEntry == NULL)
	{
		pHandle->dwErrorCode = MemoryDll_InvalidEntryPoint;
		return FALSE;
	}

	return pfnModuleEntry((HMODULE)pHandle->lpAllocAddress, dwReason, NULL);
}

BOOL AfxLoadMemoryLibraryInternal(PMemoryLibHandle pHandle, LPVOID lpMemoryBuffer, DWORD dwSize, BOOL bCallEntry)
{
	//校验PE头
	if (IsValidPEFormat(pHandle, lpMemoryBuffer, dwSize) == FALSE)
	{
		pHandle->dwErrorCode = MemoryDll_InvalidPEFormat;
		return FALSE;
	}

	//计算大小
	if (CalcTotalImageSize(pHandle, lpMemoryBuffer) == FALSE)
	{
		pHandle->dwErrorCode = MemoryDll_InvalidImageSize;
		return false;
	}

	//分配内存
	pHandle->lpAllocAddress = VirtualAlloc(NULL, pHandle->dwImageSize, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);

	if (pHandle->lpAllocAddress == NULL)
	{
		pHandle->dwErrorCode = MemoryDll_VirtualAllocFailed;
		return false;
	}

	//拷贝数据
	CopyDllDatas(pHandle, lpMemoryBuffer);

	//重定位
	if (DoRelocation(pHandle) == FALSE)
	{
		VirtualFree(pHandle->lpAllocAddress, 0, MEM_RELEASE);
		return FALSE;
	}

	if (FillRavAddress(pHandle) == FALSE)
	{
		VirtualFree(pHandle->lpAllocAddress, 0, MEM_RELEASE);
		return FALSE;
	}

	if (ProtectVirtualMemory(pHandle) == FALSE)
	{
		VirtualFree(pHandle->lpAllocAddress, 0, MEM_RELEASE);
		return FALSE;
	}

	if (ExecuteTLSCallback(pHandle) == FALSE)
	{
		VirtualFree(pHandle->lpAllocAddress, 0, MEM_RELEASE);
		return FALSE;
	}

	if (bCallEntry)
	{
		if (CallModuleEntry(pHandle, DLL_PROCESS_ATTACH) == FALSE)
		{
			VirtualFree(pHandle->lpAllocAddress, 0, MEM_RELEASE);
			return FALSE;
		}
	}

	return TRUE;
}

HINSTANCE AfxLoadLibraryMemory(LPVOID lpMemoryBuffer, DWORD dwSize, BOOL bCallEntry, DWORD &dwError)
{
	PMemoryLibHandle pHandle = (PMemoryLibHandle)malloc(sizeof(MemoryLibHandle));

	if (pHandle == NULL)
	{
		dwError = MemoryDll_AllocateFailed;
		return NULL;
	}

	ZeroMemory(pHandle, sizeof(MemoryLibHandle));

	if (AfxLoadMemoryLibraryInternal(pHandle, lpMemoryBuffer, dwSize, bCallEntry) == FALSE)
	{
		dwError = pHandle->dwErrorCode;
		free(pHandle);
		return NULL;
	}

	dwError = MemoryDll_Success;

	return (HINSTANCE)pHandle;
}

FARPROC AfxGetProcAddressMemory(HINSTANCE hInstance, LPCSTR sProcName)
{
	PMemoryLibHandle pHandle = (PMemoryLibHandle)hInstance;

	if (pHandle == NULL ||
		pHandle->lpAllocAddress == NULL)
	{
		return NULL;
	}

	UseDOSHeader(pHandle->lpAllocAddress);
	UseNTHeader(pHandle->lpAllocAddress);

	if (pImageNtHeader->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress == 0 ||
		pImageNtHeader->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].Size == 0)
	{
		return NULL;
	}

	DWORD dwOffsetStart = pImageNtHeader->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress;
	DWORD dwSize = pImageNtHeader->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].Size;

	PIMAGE_EXPORT_DIRECTORY pImageExportDirectory =
		MakePointer(PIMAGE_EXPORT_DIRECTORY, pHandle->lpAllocAddress,
			pImageNtHeader->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress);

	DWORD dwExportBase = pImageExportDirectory->Base;
	int nNumberOfFunctions = pImageExportDirectory->NumberOfFunctions;
	int nNumberOfNames = pImageExportDirectory->NumberOfNames;

	PDWORD pAddressOfNames = MakePointer(PDWORD, pHandle->lpAllocAddress, pImageExportDirectory->AddressOfNames);
	PWORD pAddressOfNameOrdinals = MakePointer(PWORD, pHandle->lpAllocAddress, pImageExportDirectory->AddressOfNameOrdinals);
	PDWORD pAddressOfFunctions = MakePointer(PDWORD, pHandle->lpAllocAddress, pImageExportDirectory->AddressOfFunctions);

	int nOrdinal = -1;

	if (((LONGLONG)sProcName & 0xFFFFFFFFFFFF0000) == 0) //IT IS A ORDINAL!
	{
		nOrdinal = (int)((LONGLONG)sProcName & 0x000000000000FFFF) - (LONGLONG)dwExportBase;
	}
	else //use name
	{
		int iFound = -1;

		for (int i = 0; i < nNumberOfNames; i++)
		{
			LPCSTR lpProcName = MakePointer(LPSTR, pHandle->lpAllocAddress, pAddressOfNames[i]);

			if (strcmp(sProcName, lpProcName) == 0)
			{
				iFound = i;
				break;
			}
		}

		if (iFound >= 0)
		{
			nOrdinal = pAddressOfNameOrdinals[iFound];
		}
	}

	if (nOrdinal < 0 || nOrdinal >= nNumberOfFunctions)
	{
		Warn1Log(TEXT("Not Found!"));
		return NULL;
	}
	else
	{
		DWORD dwFunctionOffset = pAddressOfFunctions[nOrdinal];

		if (dwFunctionOffset > dwOffsetStart && dwFunctionOffset < (dwOffsetStart + dwSize))
		{
			return NULL;
		}
		else
		{
			FARPROC pfnTargetProc = MakePointer(FARPROC, pHandle->lpAllocAddress, dwFunctionOffset);
			return pfnTargetProc;
		}
	}
}

void AfxFreeLibraryMemory(HINSTANCE hInstance)
{
	PMemoryLibHandle pHandle = (PMemoryLibHandle)hInstance;

	if (pHandle == NULL ||
		pHandle->lpAllocAddress == NULL)
	{
		return;
	}

	if (pHandle->bCallEntry)
	{
		CallModuleEntry(pHandle, DLL_PROCESS_DETACH);
	}

	VirtualFree(pHandle->lpAllocAddress, 0, MEM_RELEASE);
	ZeroMemory(pHandle, sizeof(MemoryLibHandle));
	free(pHandle);
}