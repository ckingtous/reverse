#include "pch.h"
#include "csrev_start.h"
#include <string>
int 客户区矩形宽, 客户区矩形高; // 窗口宽度和高度


bool 初始化D3D()
{
	// 创建 Direct3D 对象
	if ((g_pD3D = Direct3DCreate9(D3D_SDK_VERSION)) == NULL)
		return false;

	// 配置 Direct3D 设备参数
	ZeroMemory(&g_d3dpp, sizeof(g_d3dpp));
	g_d3dpp.Windowed = TRUE;                              // 窗口模式
	g_d3dpp.SwapEffect = D3DSWAPEFFECT_DISCARD;          // 交换链效果
	g_d3dpp.BackBufferFormat = D3DFMT_UNKNOWN;           // 后缓冲格式
	g_d3dpp.EnableAutoDepthStencil = TRUE;               // 启用深度/模板缓冲
	g_d3dpp.AutoDepthStencilFormat = D3DFMT_D16;         // 深度缓冲格式
	g_d3dpp.PresentationInterval = D3DPRESENT_INTERVAL_ONE;  // 垂直同步

	// 创建 Direct3D 设备
	if (g_pD3D->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, 辅助窗口句柄,
		D3DCREATE_HARDWARE_VERTEXPROCESSING, &g_d3dpp, &g_pd3dDevice) < 0)
		return false;

	// 创建线条对象 (用于绘制框)
	if (pLine == NULL)
		D3DXCreateLine(g_pd3dDevice, &pLine);

	// 创建字体对象 (用于绘制血量)
	D3DXCreateFontW(g_pd3dDevice, 16, 0, FW_DONTCARE, D3DX_DEFAULT, FALSE, DEFAULT_CHARSET,
		OUT_DEFAULT_PRECIS, DEFAULT_QUALITY, FF_DONTCARE, L"Vernada", &Font);

	return true;
}

void 创建透明窗口(HWND 游戏窗口句柄, Draw 绘制函数)
{

	if (游戏窗口句柄 == 0)
		return;

	GameHwnd = 游戏窗口句柄;
	Render = 绘制函数;

	// 初始化窗口类
	// cbClsExtra: 为类保留的额外字节数，通常为 0（不使用）
	wClass.cbClsExtra = NULL;
	// cbSize: 结构体大小，必须设置为 sizeof(WNDCLASSEX)
	wClass.cbSize = sizeof(WNDCLASSEX);
	// cbWndExtra: 每个窗口额外保留的字节数，通常为 0
	wClass.cbWndExtra = NULL;
	// hbrBackground: 窗口背景画刷，此处创建黑色实心画刷
	// （注意：此处窗口后面会使用分层/色键透明，背景画刷通常不会直接显示）
	wClass.hbrBackground = (HBRUSH)CreateSolidBrush(RGB(0, 0, 0));
	// hCursor: 窗口默认光标，加载标准箭头
	wClass.hCursor = LoadCursor(0, IDC_ARROW);
	// hIcon: 窗口的大图标，使用默认应用图标
	wClass.hIcon = LoadIcon(0, IDI_APPLICATION);
	// hIconSm: 窗口的小图标，使用默认应用图标
	wClass.hIconSm = LoadIcon(0, IDI_APPLICATION);
	// hInstance: 程序实例句柄，注册类时需要
	wClass.hInstance = GetModuleHandle(NULL);
	// lpfnWndProc: 指定窗口过程（消息处理函数），处理窗口消息
	wClass.lpfnWndProc = (WNDPROC)WinProc;
	// lpszClassName: 窗口类名，用于 CreateWindowEx 时指定类
	wClass.lpszClassName = L"透明窗口";
	// lpszMenuName: 窗口菜单名，若无菜单可设为 NULL 或类名
	wClass.lpszMenuName = L"透明窗口";
	// style: 窗口类样式，CS_VREDRAW/CS_HREDRAW 表示窗口大小改变时重绘
	wClass.style = CS_VREDRAW | CS_HREDRAW;

	// 注册窗口类
	if (RegisterClassEx(&wClass) == 0)
	{
		MessageBox(NULL, L"创建窗口出错！", L"提示！", 0);
		exit(1);
	}

	// 创建透明窗口
	RECT 游戏客户区;
	GetClientRect(GameHwnd, &游戏客户区);

	// 分别定义左上角和右下角两个点
	POINT ptTopLeft, ptBottomRight;
	ptTopLeft.x = 游戏客户区.left;
	ptTopLeft.y = 游戏客户区.top;

	// 这里 right 和 bottom 是客户区内的宽和高，但也刚好对应右下角坐标
	ptBottomRight.x = 游戏客户区.right;
	ptBottomRight.y = 游戏客户区.bottom;

	
	ClientToScreen(GameHwnd, &ptTopLeft);
	ClientToScreen(GameHwnd, &ptBottomRight);

	// 计算屏幕上的宽度和高度
	客户区矩形宽 = ptBottomRight.x - ptTopLeft.x;
	客户区矩形高 = ptBottomRight.y - ptTopLeft.y;


	辅助窗口句柄 = CreateWindowEx(WS_EX_TOPMOST | WS_EX_TRANSPARENT | WS_EX_LAYERED,
		L"透明窗口", L"透明窗口", WS_POPUP, 1, 1, 客户区矩形宽, 客户区矩形高, 0, 0, 0, 0);
	
	// 设置窗口属性 (透明处理)
	SetLayeredWindowAttributes(辅助窗口句柄, 0, RGB(0, 0, 0), LWA_COLORKEY);
	ShowWindow(辅助窗口句柄, SW_SHOW);

	// 初始化 Direct3D
	初始化D3D();

}


void 窗口消息循环()
{
	// 主循环：该循环会一直运行，直到程序退出（或调用 exit）
	while (1)
	{
		// 如果已经找到了游戏窗口句柄，则同步辅助窗口的位置和大小
		if (GameHwnd)
		{
			RECT 游戏客户区;
			GetClientRect(GameHwnd, &游戏客户区);
			// 获取当前游戏窗口在屏幕上的矩形位置（左/上/右/下）
			// 这一信息用于将叠加窗口定位到与游戏窗口完全重合的位置
			POINT 左上角, 右下角;
			左上角.x = 游戏客户区.left;
			左上角.y = 游戏客户区.top;
			右下角.x = 游戏客户区.right;
			右下角.y = 游戏客户区.bottom;

			ClientToScreen(GameHwnd, &左上角);
			ClientToScreen(GameHwnd, &右下角);

			// 3. 计算最终的长宽和位置
			客户区矩形宽 = 右下角.x - 左上角.x;
			客户区矩形高 = 右下角.y - 左上角.y;

			// 4. 移动你的黑色透明窗口过去，完美贴合！
			MoveWindow(辅助窗口句柄, 左上角.x, 左上角.y, 客户区矩形宽, 客户区矩形高, true);
		}

		// 处理 Windows 消息队列中的消息（非阻塞）
		MSG Message;
		ZeroMemory(&Message, sizeof(Message)); // 清零消息结构，避免未初始化数据
		// PeekMessage 非阻塞地检查消息队列并取出一条消息（若有），使用 PM_REMOVE 将其从队列中移除
		if (PeekMessage(&Message, 0, 0, 0, PM_REMOVE))
		{
			// 将消息分发到窗口过程（WinProc）进行处理
			DispatchMessage(&Message);
			// 将虚拟键消息翻译为字符消息（例如 WM_KEYDOWN -> WM_CHAR），有助于文本输入处理
			TranslateMessage(&Message);
		}

		// 为了避免该循环过度占用 CPU，短暂休眠 1 毫秒
		// 该延时既能保持较高的响应性，又能降低 CPU 占用
		Sleep(1);
	}

	// 注意：常规情况下不会走到这里，因为上面的循环为无限循环并通过 exit 或程序退出来结束
	// 下面是清理 Direct3D 资源和窗口的代码（若循环以某种方式退出，需要执行清理）

	// 清理 Direct3D 设备资源，防止内存泄漏
	if (g_pd3dDevice) { g_pd3dDevice->Release(); g_pd3dDevice = NULL; }
	if (g_pD3D) { g_pD3D->Release(); g_pD3D = NULL; }

	// 关闭并销毁辅助窗口句柄
	CloseWindow(辅助窗口句柄);

	// 注销已注册的窗口类，释放系统资源
	::UnregisterClass(wClass.lpszClassName, wClass.hInstance);
}



LRESULT WinProc(HWND hWnd, UINT Message, WPARAM wParam, LPARAM lParam)
{
	switch (Message)
	{
	case WM_PAINT:
		break;

	case WM_CREATE:
		// 扩展 DWM 框架到客户区 (用于透明效果)
		DwmExtendFrameIntoClientArea(hWnd, &Margin);
		break;

	case WM_DESTROY:
	{
		g_pD3D->Release();
		g_pd3dDevice->Release();
		exit(1);
		return 0;
	}
	default:
		return DefWindowProc(hWnd, Message, wParam, lParam);
		break;
	}
	return 0;
}

CcsrevStart::CcsrevStart()
{

	g_TeamAddress = ROLE_BASE;
	g_RoleMatrixAddress = ROLE_MATRIX;
	kaishi = 1;

	isStart = false;

}

CcsrevStart::~CcsrevStart()
{
}

void CcsrevStart::Stop()
{

}

void CcsrevStart::Run()
{
	while (!m_bStop) {
		isStart = true; 

		if (kaishi) {
			Role role[64] = { 0 };
			获取数据(role);

		}


	}
	return;
}



bool CcsrevStart::start()
{
	g_Pid = Get_Pid("hl.exe");
	if (!g_Pid) {
		return FALSE;
	}

	g_Phandle = Get_PHandle(g_Pid);
	if (!(int)g_Phandle) {
		return FALSE;
	}

	g_TeamAddress = Get_Moudle(g_Pid,"hw.dll")->MAddress + ROLE_BASE;
	
	g_RoleMatrixAddress = Get_Moudle(g_Pid, "hw.dll")->MAddress + ROLE_MATRIX;

	g_RoleDeathAddress = Get_Moudle(g_Pid, "client.dll")->MAddress + ROLE_DEATH;

	g_hwnd = ::FindWindow(NULL,L"Condition Zero");

	if (g_hwnd > 0) {
		if (!isStart) {
			this->Start();
			
			kaishi = 1;
			return TRUE;

		}
	}
	
	return FALSE;



}


void CcsrevStart::获取数据(Role* role)
{
	Get_CHaraCterList(role);
	Set_location(role);
	Get_aim_len(role);


}


int CcsrevStart::Get_Camp(Role* role) {
	int camp = 0;
	for (int i = 0; i < 20;i++) {
		if (role[i].Isown == TRUE) {
			camp = role[i].camp;
			return camp;
		}
	}
	return camp;
}


void CcsrevStart::Get_aim_len(Role* role) {
	RECT rctA;
	::GetClientRect(g_hwnd,&rctA);

	D3DCOLOR color;
	int CKh, CKw;
	int xx, yy, ww, hh;

	CKh = (rctA.bottom - rctA.top) / 2;
	CKw = (rctA.right - rctA.left) / 2;

	float matrix[4][4];
	read_Memory(g_Phandle,(g_RoleMatrixAddress),matrix,sizeof(float)* 4* 4);

	int index = 0;
	int camp = Get_Camp(role);

	m_arrItems.clear();

	for (size_t i = 0; i < 20; i++) {
		if (role[i].IsExistence && (role[i].Death_Flags == 0) && role[i].Isown == false && to_RectMatrix(matrix, role[i].location, CKw, CKh, xx, yy, ww, hh)) {

			
				color = D3DCOLOR_XRGB(255, 255, 0);

				if (role[i].camp != camp) {
					color = D3DCOLOR_XRGB(255, 0, 0);

					int t_x = abs(CKw - (xx + (ww / 2)));
					int t_y = abs(CKh - (yy + (hh / 2)));
					role[i].aimbot_len = (int)sqrt((t_x * t_x) + (t_y * t_y));

				}
			

			if (toushi) {

				Team* item = new Team();
				m_arrItems.push_back(item);
				m_arrItems[index]->color = color;
				m_arrItems[index]->CKh = CKh;
				m_arrItems[index]->CKw = CKw;
				m_arrItems[index]->xx = xx;
				m_arrItems[index]->yy = yy;
				m_arrItems[index]->ww = ww;
				m_arrItems[index]->hh = hh;
				m_arrItems[index]->blood = role[i].blood;

			}

			else {
				if (g_pd3dDevice != NULL) {
					g_pd3dDevice->Clear(10, 0, D3DCLEAR_TARGET, 0, 1.0f, 0);
				}
			}
			index += 1;


		}
		else if (!toushi) {
			if (g_pd3dDevice != NULL) {
				g_pd3dDevice->Clear(10,0,D3DCLEAR_TARGET,0,1.0f,0);
			}
		}




	}

	if (toushi&& g_pd3dDevice != NULL && Font !=NULL) {
		
		绘制开始();
		for (size_t i = 0; i < m_arrItems.size(); i++)
		{
			画线(m_arrItems[i]->color,m_arrItems[i]->CKw,m_arrItems[i]->CKh * 2,m_arrItems[i]->xx + (m_arrItems[i]->ww /2), m_arrItems[i]->yy + (m_arrItems[i]->hh /2),2); 
			画框(m_arrItems[i]->xx,m_arrItems[i]->yy,m_arrItems[i]->ww,m_arrItems[i]->hh,2,m_arrItems[i]->color);


			std::string hp = std::to_string(m_arrItems[i]->blood);

			绘制文字(m_arrItems[i]->xx+5,m_arrItems[i]->yy,hp.c_str(), m_arrItems[i]->color);


		}
		绘制结束();

	}

}

bool CcsrevStart::to_RectMatrix(float matrix[4][4], float* location, int Window_w, int Window_h, int& x, int& y, int& w, int& h) {
	float Target = location[0] * matrix[0][2] + location[1] * matrix[1][2] + location[2] * matrix[2][2] + matrix[3][2];

	if (Target < 0.01f) {
		x = y = w = h = 0;
		return false;
	}

	Target = 1.0f / Target;

	float t_x = location[0] * matrix[0][0] + location[1] * matrix[1][0] + location[2] * matrix[2][0] + matrix[3][0];

	// 【关键修复3】location 极大概率是人物中心坐标，把 +60 和 -5 改成对半分布
	// 如果修改后发现方框变低了，可以自己微调这两个数字，比如 32 和 35
	float t_y = location[0] * matrix[0][1] + location[1] * matrix[1][1] + (location[2] + 35.0f) * matrix[2][1] + matrix[3][1];
	float t_y1 = location[0] * matrix[0][1] + location[1] * matrix[1][1] + (location[2] - 35.0f) * matrix[2][1] + matrix[3][1];

	t_x = Window_w + t_x * Target * Window_w;
	t_y = Window_h - t_y * Target * Window_h;
	t_y1 = Window_h - t_y1 * Target * Window_h;

	x = (int)t_x - (t_y1 - t_y) / 4.0f;
	y = (int)(t_y);
	w = (int)(t_y1 - t_y) / 2.0f;
	h = (int)(t_y1 - t_y);

	return true;
}


void CcsrevStart::Get_CHaraCterList(Role* role)
{
	for (size_t i = 0; i < 20;i++) {

		role[i].IsExistence = FALSE;
		


		DWORD objes_address;
		DWORD objes_address_two;
		DWORD obj_arrlayer[3] = {
			0x7C,0x04,0x160
		};

		read_Memory(g_Phandle,(this->g_RoleDeathAddress + i * 0x74),&role[i].Death_Flags,sizeof(int));
		

		//每个玩家的基址
		read_Memory(g_Phandle, (g_TeamAddress), &objes_address, sizeof(int));

		read_Memory(g_Phandle,(objes_address + 0x630C + i* 0x6788),&objes_address,sizeof(int));

		read_Memory(g_Phandle, (objes_address + 0x88), &role[i].location, sizeof(role[i].location));

		if (objes_address == 0) {
			continue;
		}

		for (int layer = 1; layer < 3;layer++) {


			read_Memory(g_Phandle,(objes_address + obj_arrlayer[layer-1]), &objes_address, sizeof(int));
			if (layer == 1) {
				objes_address_two = objes_address; //读取一级偏移给阵营使用

			}
			if (objes_address == 0) {
				Call_OutputDebug("读取人物结构\'%d\'层偏移错误\n",layer);
				break;
			}
			
		}
		read_Memory(g_Phandle, objes_address_two + 0x1C8, &role[i].camp, sizeof(int));

		if (role[i].camp != 1 && role[i].camp != 2) {
			continue;
		}

		if (objes_address == 0) {
			continue;
		}

		read_Memory(g_Phandle,(objes_address + obj_arrlayer[2]),&role[i].blood,sizeof(float));

		if (role[i].blood <= 0) {
			continue;
		}

		role[i].IsExistence = TRUE;
		role[i].aimbot_len = 999;

		
		
		











	}


}
void CcsrevStart::Get_location(float* location) {
	DWORD base_location;
	read_Memory(g_Phandle,g_TeamAddress,&base_location,sizeof(DWORD));
	read_Memory(g_Phandle,base_location+ 0x630C,&base_location,sizeof(DWORD));
	read_Memory(g_Phandle,base_location + 0x88,location,sizeof(float) * 3);

}


void CcsrevStart::Set_location(Role* role) {
	float location[3];
	Get_location(location);

	for (size_t i = 0; i < 20;i++) {
		if (role[i].IsExistence) {
			int x = abs((int)location[0] - (int)role[i].location[0]);
			int y = abs((int)location[1]- (int)role[i].location[1]);

			if (x < 10.0f && y < 10.0f) {
				role[i].Isown = TRUE;
				break;
			}
		}


	}


}



void CcsrevStart::cs_End()
{
	if (g_pd3dDevice != NULL) {
		g_pd3dDevice->Clear(10,0,D3DCLEAR_TARGET,0,1.0f,0);

		
	}
	kaishi = 0;


}




// 绘制文字 - 使用 Direct3D 绘制文本 (血量显示)
void 绘制文字(float X, float Y, const char* Str, D3DCOLOR color) {
	RECT rect = { (LONG)X,(LONG)Y };
	Font->DrawTextA(NULL, Str,-1,&rect, DT_CALCRECT,color);
	Font->DrawTextA(NULL,Str,-1,&rect,DT_LEFT,color);


}


// 画框 - 使用 Direct3D 绘制矩形框 (敌人位置框)

void 画框(float x,float y, float w, float h, float width,D3DCOLOR color) {

	D3DXVECTOR2 Vertex[5] = { {x,y},{x + w,y},{x + w,y + h},{x,y + h},{x,y} };
	pLine->SetWidth(width);
	pLine->Draw(Vertex,5,color);


}

// 绘制开始 - 清空缓冲区并开始场景绘制
void 绘制开始()
{
	g_pd3dDevice->Clear(10,0,D3DCLEAR_TARGET,0,1.0f,0);
	g_pd3dDevice->BeginScene();
}

void 画线(D3DCOLOR color, float x1, float y1, float x2, float y2, float width)
{
	D3DXVECTOR2 Vertex[2] = { {x1,y1},{x2,y2} };
	pLine->SetWidth(width);
	pLine->Draw(Vertex,2,color);



}

// 绘制结束 - 结束场景绘制并呈现到屏幕
void 绘制结束()
{
	g_pd3dDevice->EndScene();
	g_pd3dDevice->Present(0, 0, 0, 0);
}
