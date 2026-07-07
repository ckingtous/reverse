#include "pch.h"
#include "Currency.h"

DWORD Get_Pid(const char* name) {
	/*
	使用 CreateToolhelp32Snapshot 结合 Process32First/Next 枚举系统中的进程
	并比较进程名称来查找目标进程的 PID。
	*/
	// 创建进程快照句柄，TH32CS_SNAPPROCESS 表示进程快照
	HANDLE hande = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	if (hande == INVALID_HANDLE_VALUE) {
		// 创建快照失败，输出调试信息并返回 0
		Call_OutputDebug("CS1.6:创建进程快照失败");
		return 0;
	}

	PROCESSENTRY32 P_Info; // 存放进程信息的结构体
	// 清零结构体并设置大小字段
	ZeroMemory(&P_Info, sizeof(P_Info));
	P_Info.dwSize = sizeof(P_Info);

	// 将目标进程名复制到本地缓冲区用于比较
	char sname[1024];
	ZeroMemory(sname, 1024);
	strncpy_s(sname, name, strlen(name));

	// 开始枚举快照中的第一个进程
	BOOL state = Process32First(hande, &P_Info);
	while (state) {
		// ProcessEntry.szExeFile 是宽字符 (TCHAR)，在 Unicode 编译时为 wchar_t*
		// 项目中使用了 UnicodeToUtf8 转换函数将其转换为 UTF-8 编码的 char*，之后与 sname 比较
		if (strncmp(UnicodeToUtf8(P_Info.szExeFile), sname, strlen(sname)) == 0) {
			// 找到匹配的进程名，关闭快照句柄并返回 PID
			CloseHandle(hande);
			Call_OutputDebug("CSGO:找到 pid:%d", P_Info.th32ProcessID);
			return P_Info.th32ProcessID;  // 返回找到的 PID
		}
		// 获取下一个进程信息
		state = Process32Next(hande, &P_Info);
	}
	// 未找到目标进程，返回 0
	return 0;
}

void Call_OutputDebug(char* pszFormat, ...)
{
#ifdef _DEBUG
	// 定义临时缓冲区用于格式化输出
	char szbufFormat[0x1000];
	char szbufFormat_Game[0x1100] = ""; // 额外缓冲用于组合或前缀
	va_list argList; // 可变参数列表类型
	va_start(argList, pszFormat); // 初始化可变参数处理
	// vsprintf_s 安全格式化，写入 szbufFormat
	vsprintf_s(szbufFormat, pszFormat, argList);
	// 将格式化结果追加到 szbufFormat_Game
	strcat_s(szbufFormat_Game, szbufFormat);
	// 将结果输出到调试输出窗口（Visual Studio 的输出窗口可见）
	OutputDebugStringA(szbufFormat_Game);
	va_end(argList); // 结束可变参数处理

#endif
}

HANDLE Get_PHandle(DWORD Pid)
{	
	HANDLE PHandle = OpenProcess(PROCESS_ALL_ACCESS,FALSE,Pid);
	if (PHandle == NULL) {
		Call_OutputDebug("cs1.6：打开进程句柄失败!");
		return 0;
	}
	return PHandle;
}

module_data* Get_Moudle(DWORD Pid, const char* Mname)
{
	module_data* data = NULL;
	HANDLE hand = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE,Pid);

	if (hand == INVALID_HANDLE_VALUE) {
		Call_OutputDebug("cs1.6:获取模块列表失败");
		return data;
	}

	MODULEENTRY32 M_info;
	ZeroMemory(&M_info,sizeof(M_info));
	M_info.dwSize = sizeof(M_info);


	char sname[500];
	ZeroMemory(sname,500);
	strncpy_s(sname,Mname,strlen(Mname));

	BOOL state = Module32First(hand,&M_info);
	while (state) {
		OutputDebugString(M_info.szModule);
		OutputDebugString(_T("\n\t"));

		if (strncmp(UnicodeToUtf8(M_info.szModule),sname,strlen(sname)) ==  0) {
			data = new module_data();
			data->MAddress = (DWORD)M_info.modBaseAddr;
			data->MHandle = M_info.hModule;
			data->alloc(M_info.modBaseSize);

			ZeroMemory(data->Mname,sizeof(data->Mname));
			strncpy_s(data->Mname,UnicodeToUtf8(M_info.szModule),strlen(UnicodeToUtf8(M_info.szModule)));

			CloseHandle(hand);
			return data;
			

		}
		state = Module32Next(hand,&M_info);


	}

	return data;
}


void module_data::alloc(int size) {
	MSize = size;

	LPVOID sj = VirtualAlloc(nullptr,size,MEM_COMMIT | MEM_RESERVE,PAGE_READWRITE);
	if (sj == NULL) {
		Call_OutputDebug("CS1.6:为 %s 分配内存失败",Mname);
		return;
	}

	MData = (char*)sj;

}


DWORD read_Memory(HANDLE handle, int address, void* recv, int size)
{
	DWORD read_size;
	if (!ReadProcessMemory(handle, (LPCVOID)address, recv, size, &read_size)) {
		memset(recv, 0, size);
	}

	return read_size;
}
