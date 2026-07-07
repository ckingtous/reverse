#pragma once
#include<tlhelp32.h>



DWORD Get_Pid(const char* name);
void Call_OutputDebug(char* pszFormat, ...);
HANDLE Get_PHandle(DWORD Pid);

struct module_data {
	HANDLE MHandle;                    // 模块句柄
	char Mname[500];                   // 模块名称 (如 "client.dll")
	char* MData;                       // 模块数据缓冲区指针
	DWORD MAddress;                    // 模块基址 (内存中的加载地址)
	int MSize;                         // 模块大小 (字节数)

	// 为模块数据申请虚拟内存
	void alloc(int size);

	// 释放已申请的虚拟内存
	void release();
};

DWORD read_Memory(HANDLE handle, int address, void* recv, int size);

module_data* Get_Moudle(DWORD Pid,const char* Mname);
