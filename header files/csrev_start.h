#pragma once
#include <d3d9.h> // Direct3D9 API 头
#include <d3dx9.h> // Direct3D 9 辅助库头（字体、线条等）
#pragma comment(lib, "d3d9.lib") // 链接 d3d9 库
#pragma comment(lib, "d3dx9.lib") // 链接 d3dx9 库
#include <dwmapi.h> // DWM API，用于窗口效果扩展
#pragma comment(lib, "dwmapi.lib") // 链接 dwmapi 库
#include "Thread.h"
#include "pch.h"



class CcsrevStart : public CThread {
public:
	CcsrevStart();
	~CcsrevStart();

	void Stop() override;
protected:
	virtual void Run() override;


private:
	DWORD g_TeamAddress;
	DWORD g_RoleMatrixAddress;
	DWORD g_RoleDeathAddress;

	DWORD g_Pid;
	HANDLE g_Phandle;
	HWND g_hwnd;

	struct Role {
		bool IsExistence;
		int aimbot_len;
		bool Isown;
		float location[3];
		float head_bone[3];
		int camp;
		float blood;
		int mirror;
		int shot;
		int Death_Flags;
	};


public:

	bool isStart; // 是否已经启动运行标志
	bool kaishi;
	bool toushi;
	

	bool start(); // 启动整个辅助系统（获取 PID、模块、启动线程等）

	
	void 获取数据(Role* role);
	int Get_Camp(Role* role);
	void Get_aim_len(Role* role);
	bool to_RectMatrix(float matrix[4][4], float* location, int Window_w, int Window_h, int& x, int& y, int& w, int& h);
	void Get_CHaraCterList(Role* role);

	void Get_location(float* location);

	void Set_location(Role* role);

	void cs_End();

public:
	struct Team {
		D3DCOLOR color;
		int CKh, CKw;
		int xx, yy, ww, hh, blood;
	};

	std::vector<Team*> m_arrItems;
};





void 窗口消息循环();
static MARGINS Margin; // DWM 边距结构，用于扩展玻璃/透明效果
static LPDIRECT3D9              g_pD3D = NULL; // Direct3D9 对象指针
static LPDIRECT3DDEVICE9        g_pd3dDevice = NULL; // Direct3D 设备指针
static D3DPRESENT_PARAMETERS    g_d3dpp = {}; // 设备参数结构
static ID3DXLine* pLine = 0; // D3DX 线条绘制对象指针
static ID3DXFont* Font; // D3DX 字体对象指针



static HWND 辅助窗口句柄, GameHwnd; // 辅助透明窗口的句柄与游戏窗口句柄
static RECT 窗口矩形; // 窗口矩形（屏幕坐标）

//注：以下为 Direct3D 相关全局声明与窗口类等，用于绘制叠加窗口.
// WNDCLASSEX 保存了透明窗口类信息
static WNDCLASSEX wClass; // 窗口类结构体实例

typedef void(*Draw)(); // 绘制回调函数类型定义（无参无返回）
static Draw Render; // 当前绘制回调





LRESULT WinProc(HWND hWnd, UINT Message, WPARAM wParam, LPARAM lParam);


bool 初始化D3D();

void 创建透明窗口(HWND 游戏窗口句柄, Draw 绘制函数);


void 画线(D3DCOLOR color,float x1, float y1,float x2, float y2,float width);
void 画框(float x, float y, float w, float h, float width, D3DCOLOR color);
void 绘制文字(float X, float Y, const char* Str, D3DCOLOR color);
void 绘制开始(); // 开始绘制场景

void 绘制结束(); // 结束绘制并呈现