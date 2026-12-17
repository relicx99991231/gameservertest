#include "stdafx.h"


// CServerFrameDlg 对话框

CRichEditCtrl *				g_pRichEditCtrl = NULL;
CServerFrameDlg *			g_pServerFrameDlg = NULL;


#define WindowFormatText				L"短信服务器-- %s -- [ %s ]"

#define WM_TIMERID_UPDATE				1
#define WM_TIMERTIME_UPDATE				1000


const wchar g_sServiceStatusName[SS_Max][NameLen] = {
	TEXT("正在启动..."),
	TEXT("正在运行..."),
	TEXT("正在停止..."),
	TEXT("等待启动..."),
};


CServerFrameDlg::CServerFrameDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_SERVERFRAME_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);

	ZeroMemory(this->m_sName, sizeof(this->m_sName));

	this->m_eStatus = SS_Stopped;

	this->m_bNeedQuit = false;
	this->m_pThread = NULL;
	this->m_pTabCtrl = NULL;
}

CServerFrameDlg::~CServerFrameDlg()
{
	FrameService* pFrameService = PFrameService;

	SafeDelete(pFrameService);

	MenuManager* pMenuManager = MenuManager::GetInstance();

	SafeDelete(pMenuManager);

	if (this->m_pThread)
	{
		this->m_pThread->join();
		SafeDelete(this->m_pThread);
	}
}

void CServerFrameDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CServerFrameDlg, CDialogEx)
	ON_WM_PAINT()
	ON_WM_TIMER()
	ON_WM_QUERYDRAGICON()
	ON_COMMAND_RANGE(MenuBaseId, MenuBaseId + (MainMenuCountMax * SubMenuCountMax), &CServerFrameDlg::OnMenuCommandRange)
	ON_WM_ERASEBKGND()
	ON_NOTIFY(TCN_SELCHANGE, IDC_TABVIEW, &CServerFrameDlg::OnTcnSelchangeTabView)
END_MESSAGE_MAP()


// CServerFrameDlg 消息处理程序

BOOL CServerFrameDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 设置此对话框的图标。  当应用程序主窗口不是对话框时，框架将自动
	//  执行此操作
	SetIcon(m_hIcon, TRUE);			// 设置大图标
	SetIcon(m_hIcon, FALSE);		// 设置小图标

	ShowWindow(SW_SHOW);

	//_CrtSetBreakAlloc(417);

	// TODO: 在此添加额外的初始化代码

	
	g_pRichEditCtrl = (CRichEditCtrl*)this->GetDlgItem(IDC_LOGTEXT);

	COLORREF crf;
	crf = RGB(0, 0, 0);
	g_pRichEditCtrl->SetBackgroundColor(FALSE, crf);

	g_pServerFrameDlg = this;

	this->m_pTabCtrl = (CTabCtrl *)this->GetDlgItem(IDC_TABVIEW);

	this->ChangeWindowName(TEXT("短信服务器"));

	FrameService* pFrameService = GNew FrameService();

	if (pFrameService == NULL)
	{
		MessageBox(TEXT("启动失败，框架模块创建失败！"));
		ExitProcess(0);
		return FALSE;
	}

	if (pFrameService->Initialize() == false)
	{
		MessageBox(TEXT("启动失败，框架模块创建失败！"));
		ExitProcess(0);
		return FALSE;
	}

	pFrameService->InitStartParameter();

	this->ChangeWindowName(pFrameService->m_GameRuntimeConfig.sName);

	MenuManager* pMenuManager = GNew MenuManager();

	if (pMenuManager == NULL)
	{
		MessageBox(TEXT("启动失败，菜单管理创建失败！"));
		ExitProcess(0);
		return FALSE;
	}

	if (pMenuManager->Initialize() == true)
	{
		this->ChangeStatus(SS_Stopped);
	}

	InitInfoTabs(this->m_pTabCtrl);

	this->SetTimer(WM_TIMERID_UPDATE, WM_TIMERTIME_UPDATE, NULL);

	this->OnBnClickedStart();

	return TRUE;  // 除非将焦点设置到控件，否则返回 TRUE
}

// 如果向对话框添加最小化按钮，则需要下面的代码
//  来绘制该图标。  对于使用文档/视图模型的 MFC 应用程序，
//  这将由框架自动完成。

void CServerFrameDlg::OnPaint()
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
		//CDialogEx::OnPaint();

		CPaintDC dc(this);//对话框的dc//通常CPaintDC用来响应WM_PAINT消息。
		//CPaintDC是从CDC派生出来的：在构造时自动调用CWnd::BeginPaint,析构时调用CWnd::EndPaint。

		RECT rect;// 客户区矩形
		GetClientRect(&rect);

		// 使用双缓冲避免屏幕刷新时闪烁
		CDC dcMem;// 内存dc
		CBitmap bmpMem; // 位图
		dcMem.CreateCompatibleDC(NULL);// 创建兼容dc
		bmpMem.CreateCompatibleBitmap(&dc, rect.right - rect.left, rect.bottom - rect.top);//创建跟客户区域大小一样的(空)位图
		// 把位图选到设备上下文环境中
		CBitmap* pOld = dcMem.SelectObject(&bmpMem);
		dcMem.FillSolidRect(&rect, dc.GetBkColor());
		//  dcMem.FillSolidRect(&rect, RGB(255,255,255));  
		// 在此处将绘制内容全画到dcMem内存中，（即把之前使用CPaintDC绘制的dc换成dcMem即可）

		// 至此，内存中绘图完毕
		this->SetDCFont(&dcMem);
		this->DrawTabView(&dcMem);

		// 从内存拷贝到设备dc
		dc.BitBlt(0, 0, rect.right - rect.left, rect.bottom - rect.top, &dcMem, 0, 0, SRCCOPY);

		dc.SelectObject(pOld);
		// 释放资源
		bmpMem.DeleteObject();
		dcMem.DeleteDC();
	}
}

void CServerFrameDlg::SetDCFont(CDC* pDC)
{
	CFont font;

	font.CreateFont(
		15, // nHeight
		0, // nWidth
		0, // nEscapement
		0, // nOrientation
		FW_NORMAL, // nWeight
		FALSE, // bItalic
		FALSE, // bUnderline
		0, // cStrikeOut
		ANSI_CHARSET, // nCharSet
		OUT_DEFAULT_PRECIS, // nOutPrecision
		CLIP_DEFAULT_PRECIS, // nClipPrecision
		DEFAULT_QUALITY, // nQuality
		DEFAULT_PITCH | FF_SWISS,
		_T("Arial") // nPitchAndFamily Arial
	);

	pDC->SelectObject(&font);
}

void CServerFrameDlg::DrawTabView(CDC* pDC)
{
	CRect rcTabView;
	this->GetDlgItem(IDC_TABINFO)->GetWindowRect(&rcTabView);
	ScreenToClient(&rcTabView);

	DrawTabInfo(pDC, &rcTabView);
}

//当用户拖动最小化窗口时系统调用此函数取得光标
//显示。
HCURSOR CServerFrameDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


//确定消息
void CServerFrameDlg::OnOK()
{
	
}

//取消函数
void CServerFrameDlg::OnCancel()
{
	//获取状态
	bool bRuning = PFrameService->IsStart();

	//询问退出
	if (bRuning == true)
	{
		CString strMessage = TEXT("服务器正在运行中，确实要退出吗？");
		int iRetCode = AfxMessageBox(strMessage, MB_YESNO | MB_ICONQUESTION | MB_DEFBUTTON2);
		if (iRetCode != IDYES) return;
	}

	//停止服务
	if (bRuning == true)
	{
		this->OnBnClickedStop();
	}

	this->m_bNeedQuit = true;
}

void CServerFrameDlg::OnRealCancel()
{
	CDialogEx::OnCancel();
}

void CServerFrameDlg::ChangeWindowName(wchar* sWindowName)
{
	_tcsncpy_s(this->m_sName, sWindowName, NameLen - 1);
}

void CServerFrameDlg::AddLogText(COLORREF color, wchar* sText)
{
	if (g_pRichEditCtrl)
	{
		g_pRichEditCtrl->SetSel(-1, -1);						//插入点移动到最后

		CHARFORMAT cf;

		// Initialize character format structure
		cf.cbSize = sizeof(CHARFORMAT);
		cf.dwMask = CFM_COLOR;
		cf.dwEffects = 0;
		cf.crTextColor = color;

		g_pRichEditCtrl->SetSelectionCharFormat(cf);

		g_pRichEditCtrl->ReplaceSel(sText);					//插入文字
	}
	else
	{
		wprintf(sText);
	}
}

void CServerFrameDlg::ClsLogText()
{
	if (g_pRichEditCtrl)
	{
		//g_pRichEditCtrl->SetSel(0, -1);
		//g_pRichEditCtrl->Clear();
		g_pRichEditCtrl->SetWindowText(TEXT(""));
	}
	else
	{
		
	}
}

//消息解释
BOOL CServerFrameDlg::PreTranslateMessage(MSG * pMsg)
{
	// TODO: 在此添加专用代码和/或调用基类

	switch (pMsg->message)
	{
	case WM_KEYDOWN:
		{
			switch (pMsg->wParam)
			{
			case VK_ESCAPE:
				return TRUE;
			case VK_RETURN:
				return TRUE;
			default:
				break;
			}
		}
		break;
	default:
		break;
	}


	return CDialogEx::PreTranslateMessage(pMsg);
}

void CServerFrameDlg::ChangeStatus(ServiceStatus s)
{
	this->m_eStatus = s;
	
	MenuManager* pMenuManager = MenuManager::GetInstance();

	if (pMenuManager)
	{
		pMenuManager->OnStatusChange(s);
	}
}

void CServerFrameDlg::OnBnClickedStart()
{
	if (this->m_pThread == NULL)
	{
		this->m_pThread = GNew std::thread([this]() {

			while (true)
			{
				Waiting(1000);

				if (this->m_eStatus == SS_Starting)
				{
					if (PFrameService->Start() == false)
					{
						this->ChangeStatus(SS_Stopped);
						continue;
					}

					this->ChangeStatus(SS_Running);
				}
				else if (this->m_eStatus == SS_Stoping)
				{
					PFrameService->Stop();
					this->ChangeStatus(SS_Stopped);
				}
				else if (this->m_eStatus == SS_Stopped)
				{
					if (this->m_bNeedQuit) break;
				}
			}

			PFrameService->UnInitialize();
			this->OnRealCancel();
		});
	}

	InfoLog(TEXT("正在启动服务..."));
	this->ChangeStatus(SS_Starting);
}

void CServerFrameDlg::OnBnClickedStop()
{
	InfoLog(TEXT("正在停止服务..."));
	this->ChangeStatus(SS_Stoping);
}

void CServerFrameDlg::OnTimer(UINT_PTR nIdEvent)
{
	switch (nIdEvent)
	{
	case WM_TIMERID_UPDATE:
		{
			TCHAR sWindowText[128] = { 0 };

			_stprintf_s(sWindowText, WindowFormatText, this->m_sName, g_sServiceStatusName[this->m_eStatus]);

			this->SetWindowText(sWindowText);

			this->Invalidate(FALSE);
		}
		break;
	}
}

void CServerFrameDlg::OnMenuCommandRange(UINT uId)
{
	MenuManager* pMenuManager = MenuManager::GetInstance();

	if (pMenuManager)
	{
		pMenuManager->OnClick(uId);
	}
}


BOOL CServerFrameDlg::OnEraseBkgnd(CDC* pDC)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值

	//return CDialogEx::OnEraseBkgnd(pDC);
	return TRUE;
}

void CServerFrameDlg::OnTcnSelchangeTabView(NMHDR* pNMHDR, LRESULT* pResult)
{
	// TODO: 在此添加控件通知处理程序代码
	uint uSel = (uint)this->m_pTabCtrl->GetCurSel();

	OnTabChange(uSel);

	this->Invalidate(FALSE);

	*pResult = 0;
}