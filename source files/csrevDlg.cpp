
// csrevDlg.cpp: 实现文件
//

#include "pch.h"
#include "framework.h"
#include "csrev.h"
#include "csrevDlg.h"
#include "afxdialogex.h"
#include "csrev_start.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// 用于应用程序“关于”菜单项的 CAboutDlg 对话框

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

// 实现
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CcsrevDlg 对话框



CcsrevDlg::CcsrevDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_CSREV_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CcsrevDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CcsrevDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_BUTTON1, &CcsrevDlg::OnBnClickedButton1)
	ON_BN_CLICKED(IDC_CHECK2, &CcsrevDlg::OnBnClickedCheck2)
END_MESSAGE_MAP()


// CcsrevDlg 消息处理程序

BOOL CcsrevDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 将“关于...”菜单项添加到系统菜单中。

	// IDM_ABOUTBOX 必须在系统命令范围内。
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 设置此对话框的图标。  当应用程序主窗口不是对话框时，框架将自动
	//  执行此操作
	SetIcon(m_hIcon, TRUE);			// 设置大图标
	SetIcon(m_hIcon, FALSE);		// 设置小图标
	
	// TODO: 在此添加额外的初始化代码
	stateButton.SubclassWindow((::GetDlgItem(this->m_hWnd,IDC_BUTTON1)));
	m_PersPective.SubclassWindow(::GetDlgItem(this->m_hWnd,IDC_CHECK2));
	
	return TRUE;  // 除非将焦点设置到控件，否则返回 TRUE
}

void CcsrevDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// 如果向对话框添加最小化按钮，则需要下面的代码
//  来绘制该图标。  对于使用文档/视图模型的 MFC 应用程序，
//  这将由框架自动完成。

void CcsrevDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 用于绘制的设备上下文

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 使图标在工作区矩形中居中
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 绘制图标
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

//当用户拖动最小化窗口时系统调用此函数取得光标
//显示。
HCURSOR CcsrevDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}






void NewsThread(HWND hwnd) {
	创建透明窗口(hwnd,NULL);
	窗口消息循环();
}



void CcsrevDlg::OnBnClickedButton1()
{
	HWND tmck = ::FindWindow(NULL, L"透明窗口");
	if (tmck == NULL) {
		// 查找游戏窗口 "Counter-Strike: Global Offensive"
		HWND hwnd = ::FindWindow(NULL, L"Condition Zero");
		if (hwnd == NULL) {
			// 游戏未运行，提示用户
			MessageBox(_T("请先启动游戏"), _T("提示"), MB_OK);
			return;
		}
		// 创建独立线程来创建透明窗口和消息循环
		CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)NewsThread, hwnd, 0, NULL);
	}

	CString btitle;
	stateButton.GetWindowTextW(btitle);

	if (btitle == _T("开启远程读写")) {

		stateButton.SetWindowTextW(_T("结束远程读写"));

		if (!cs.start()) {
			return;
		}

	}
	else {
		cs.cs_End();

		stateButton.SetWindowTextW(_T("开启远程读写"));
	}


	
}

void CcsrevDlg::OnBnClickedCheck2()
{
	if (m_PersPective.GetCheck() == 0) {
		cs.toushi = 0;
	}
	else {
		cs.toushi = 1;
	}

	// TODO: 在此添加控件通知处理程序代码
}
