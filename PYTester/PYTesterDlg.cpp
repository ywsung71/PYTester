// PYTesterDlg.cpp: 구현 파일
//

#include "pch.h"
#include "framework.h"
#include "PYTester.h"
#include "PYTesterDlg.h"
#include "afxdialogex.h"
#include <fstream>
#include <string>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// 응용 프로그램 정보에 사용되는 CAboutDlg 대화 상자입니다.

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

// 구현입니다.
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


// CPYTesterDlg 대화 상자



CPYTesterDlg::CPYTesterDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_PYTESTER_DIALOG, pParent)
	, m_strPythonPath(_T(""))
	, m_strScriptContent(_T(""))
	, m_strCurrentScriptPath(_T(""))
	, m_hProcess(NULL)
	, m_hOutputRead(NULL)
	, m_hOutputWrite(NULL)
	, m_bRunning(false)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CPYTesterDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_SCRIPT, m_editScript);
	DDX_Control(pDX, IDC_EDIT_OUTPUT, m_editOutput);
	DDX_Control(pDX, IDC_EDIT_PYTHON_PATH, m_editPythonPath);
}

BEGIN_MESSAGE_MAP(CPYTesterDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_SIZE()
	ON_BN_CLICKED(IDC_BTN_RUN, &CPYTesterDlg::OnBnClickedBtnRun)
	ON_BN_CLICKED(IDC_BTN_STOP, &CPYTesterDlg::OnBnClickedBtnStop)
	ON_BN_CLICKED(IDC_BTN_CLEAR, &CPYTesterDlg::OnBnClickedBtnClear)
	ON_BN_CLICKED(IDC_BTN_BROWSE_PYTHON, &CPYTesterDlg::OnBnClickedBtnBrowsePython)
	ON_BN_CLICKED(IDC_BTN_OPEN_SCRIPT, &CPYTesterDlg::OnBnClickedBtnOpenScript)
	ON_BN_CLICKED(IDC_BTN_SAVE_SCRIPT, &CPYTesterDlg::OnBnClickedBtnSaveScript)
END_MESSAGE_MAP()


// CPYTesterDlg 메시지 처리기

BOOL CPYTesterDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 시스템 메뉴에 "정보..." 메뉴 항목을 추가합니다.

	// IDM_ABOUTBOX는 시스템 명령 범위에 있어야 합니다.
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

	// 이 대화 상자의 아이콘을 설정합니다.  응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	//  프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	ShowWindow(SW_MAXIMIZE);

	// TODO: 여기에 추가 초기화 작업을 추가합니다.

	// 설정 로드
	LoadSettings();

	// 샘플 스크립트 추가
	if (m_strScriptContent.IsEmpty())
	{
		m_strScriptContent = _T("# YOLO Training Script\r\n")
			_T("# Example script for YOLO training\r\n\r\n")
			_T("import os\r\n")
			_T("import sys\r\n\r\n")
			_T("print('Python version:', sys.version)\r\n")
			_T("print('Current directory:', os.getcwd())\r\n\r\n")
			_T("# Add your YOLO training code here\r\n")
			_T("# Example:\r\n")
			_T("# from ultralytics import YOLO\r\n")
			_T("# model = YOLO('yolov8n.pt')\r\n")
			_T("# model.train(data='dataset.yaml', epochs=100)\r\n");
		m_editScript.SetWindowText(m_strScriptContent);
	}

	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

void CPYTesterDlg::OnSysCommand(UINT nID, LPARAM lParam)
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

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면
//  아래 코드가 필요합니다.  문서/뷰 모델을 사용하는 MFC 애플리케이션의 경우에는
//  프레임워크에서 이 작업을 자동으로 수행합니다.

void CPYTesterDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트입니다.

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 클라이언트 사각형에서 아이콘을 가운데에 맞춥니다.
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 아이콘을 그립니다.
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다.
HCURSOR CPYTesterDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

void CPYTesterDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	ResizeControls();
}

void CPYTesterDlg::ResizeControls()
{
	if (!::IsWindow(m_editScript.m_hWnd))
		return;

	CRect rcClient;
	GetClientRect(&rcClient);

	int margin = 7;
	int buttonHeight = 20;
	int editHeight = 14;
	int labelHeight = 8;

	// Python 경로 컨트롤
	CWnd* pPythonLabel = GetDlgItem(IDC_STATIC_PYTHON_PATH);
	CWnd* pBrowseBtn = GetDlgItem(IDC_BTN_BROWSE_PYTHON);
	if (pPythonLabel && pBrowseBtn && ::IsWindow(m_editPythonPath.m_hWnd))
	{
		pPythonLabel->SetWindowPos(NULL, margin, margin + 3, 60, labelHeight, SWP_NOZORDER);
		m_editPythonPath.SetWindowPos(NULL, 70, margin, rcClient.Width() - 140, editHeight, SWP_NOZORDER);
		pBrowseBtn->SetWindowPos(NULL, rcClient.Width() - 65, margin, 60, editHeight, SWP_NOZORDER);
	}

	// 스크립트 레이블 및 버튼
	int scriptLabelY = margin + editHeight + margin;
	CWnd* pScriptLabel = GetDlgItem(IDC_STATIC_SCRIPT);
	CWnd* pOpenBtn = GetDlgItem(IDC_BTN_OPEN_SCRIPT);
	CWnd* pSaveBtn = GetDlgItem(IDC_BTN_SAVE_SCRIPT);
	if (pScriptLabel && pOpenBtn && pSaveBtn)
	{
		pScriptLabel->SetWindowPos(NULL, margin, scriptLabelY + 3, 40, labelHeight, SWP_NOZORDER);
		pOpenBtn->SetWindowPos(NULL, rcClient.Width() - 68, scriptLabelY, 30, editHeight, SWP_NOZORDER);
		pSaveBtn->SetWindowPos(NULL, rcClient.Width() - 35, scriptLabelY, 30, editHeight, SWP_NOZORDER);
	}

	// 스크립트 편집기
	int scriptY = scriptLabelY + editHeight + 3;
	int scriptHeight = (rcClient.Height() - scriptY - margin * 3 - buttonHeight - labelHeight - 90) / 2;
	if (scriptHeight < 100) scriptHeight = 100;
	m_editScript.SetWindowPos(NULL, margin, scriptY, rcClient.Width() - margin * 2, scriptHeight, SWP_NOZORDER);

	// 실행 버튼들
	int buttonY = scriptY + scriptHeight + margin;
	CWnd* pRunBtn = GetDlgItem(IDC_BTN_RUN);
	CWnd* pStopBtn = GetDlgItem(IDC_BTN_STOP);
	CWnd* pClearBtn = GetDlgItem(IDC_BTN_CLEAR);
	if (pRunBtn && pStopBtn && pClearBtn)
	{
		pRunBtn->SetWindowPos(NULL, margin, buttonY, 60, buttonHeight, SWP_NOZORDER);
		pStopBtn->SetWindowPos(NULL, margin + 65, buttonY, 60, buttonHeight, SWP_NOZORDER);
		pClearBtn->SetWindowPos(NULL, margin + 130, buttonY, 60, buttonHeight, SWP_NOZORDER);
	}

	// 출력 레이블
	int outputLabelY = buttonY + buttonHeight + margin;
	CWnd* pOutputLabel = GetDlgItem(IDC_STATIC_OUTPUT);
	if (pOutputLabel)
	{
		pOutputLabel->SetWindowPos(NULL, margin, outputLabelY, 40, labelHeight, SWP_NOZORDER);
	}

	// 출력 창
	int outputY = outputLabelY + labelHeight + 3;
	int outputHeight = rcClient.Height() - outputY - margin;
	if (outputHeight < 50) outputHeight = 50;
	m_editOutput.SetWindowPos(NULL, margin, outputY, rcClient.Width() - margin * 2, outputHeight, SWP_NOZORDER);
}

void CPYTesterDlg::LoadSettings()
{
	// 레지스트리에서 Python 경로 읽기
	HKEY hKey;
	if (RegOpenKeyEx(HKEY_CURRENT_USER, _T("Software\\PYTester"), 0, KEY_READ, &hKey) == ERROR_SUCCESS)
	{
		TCHAR szPath[MAX_PATH] = { 0 };
		DWORD dwSize = sizeof(szPath);
		DWORD dwType = REG_SZ;
		
		if (RegQueryValueEx(hKey, _T("PythonPath"), NULL, &dwType, (LPBYTE)szPath, &dwSize) == ERROR_SUCCESS)
		{
			m_strPythonPath = szPath;
			m_editPythonPath.SetWindowText(m_strPythonPath);
		}
		
		RegCloseKey(hKey);
	}
	
	// 기본 Python 경로 설정 (레지스트리에 없는 경우)
	if (m_strPythonPath.IsEmpty())
	{
		m_strPythonPath = _T("python.exe");
		m_editPythonPath.SetWindowText(m_strPythonPath);
	}
}

void CPYTesterDlg::SaveSettings()
{
	m_editPythonPath.GetWindowText(m_strPythonPath);
	
	// 레지스트리에 Python 경로 저장
	HKEY hKey;
	DWORD dwDisposition;
	if (RegCreateKeyEx(HKEY_CURRENT_USER, _T("Software\\PYTester"), 0, NULL, 
		REG_OPTION_NON_VOLATILE, KEY_WRITE, NULL, &hKey, &dwDisposition) == ERROR_SUCCESS)
	{
		RegSetValueEx(hKey, _T("PythonPath"), 0, REG_SZ, 
			(LPBYTE)(LPCTSTR)m_strPythonPath, (m_strPythonPath.GetLength() + 1) * sizeof(TCHAR));
		RegCloseKey(hKey);
	}
}

void CPYTesterDlg::AppendOutput(const CString& text)
{
	int len = m_editOutput.GetWindowTextLength();
	m_editOutput.SetSel(len, len);
	m_editOutput.ReplaceSel(text);
}

DWORD WINAPI CPYTesterDlg::StaticReadOutputThread(LPVOID lpParam)
{
	CPYTesterDlg* pDlg = (CPYTesterDlg*)lpParam;
	return pDlg->ReadOutputThread(lpParam);
}

DWORD WINAPI CPYTesterDlg::ReadOutputThread(LPVOID lpParam)
{
	char buffer[4096];
	DWORD bytesRead;

	while (m_bRunning && m_hOutputRead)
	{
		if (ReadFile(m_hOutputRead, buffer, sizeof(buffer) - 1, &bytesRead, NULL) && bytesRead > 0)
		{
			buffer[bytesRead] = '\0';
			CString output(buffer);
			AppendOutput(output);
		}
		else
		{
			break;
		}
	}

	return 0;
}

void CPYTesterDlg::OnBnClickedBtnRun()
{
	if (m_bRunning)
	{
		AppendOutput(_T("이미 실행 중입니다.\r\n"));
		return;
	}

	// Python 경로 가져오기
	m_editPythonPath.GetWindowText(m_strPythonPath);
	if (m_strPythonPath.IsEmpty())
	{
		MessageBox(_T("Python 실행 경로를 입력하세요."), _T("오류"), MB_ICONERROR);
		return;
	}

	// 스크립트 내용 가져오기
	m_editScript.GetWindowText(m_strScriptContent);
	if (m_strScriptContent.IsEmpty())
	{
		MessageBox(_T("실행할 스크립트를 입력하세요."), _T("오류"), MB_ICONERROR);
		return;
	}

	// 임시 스크립트 파일 생성
	TCHAR tempPath[MAX_PATH];
	TCHAR tempFile[MAX_PATH];
	GetTempPath(MAX_PATH, tempPath);
	GetTempFileName(tempPath, _T("pyt"), 0, tempFile);
	
	// .py 확장자로 변경
	CString scriptPath = tempFile;
	scriptPath = scriptPath.Left(scriptPath.GetLength() - 3) + _T("py");
	
	// UTF-8로 저장
	std::ofstream file;
	file.open((LPCTSTR)scriptPath, std::ios::out | std::ios::binary);
	if (!file.is_open())
	{
		MessageBox(_T("임시 스크립트 파일을 생성할 수 없습니다."), _T("오류"), MB_ICONERROR);
		return;
	}

	// UTF-8 BOM 없이 저장
	CT2A utf8Script(m_strScriptContent, CP_UTF8);
	file.write(utf8Script, strlen(utf8Script));
	file.close();

	// 출력 창 초기화
	AppendOutput(_T("=== 스크립트 실행 시작 ===\r\n"));

	// 파이프 생성
	SECURITY_ATTRIBUTES sa;
	sa.nLength = sizeof(SECURITY_ATTRIBUTES);
	sa.bInheritHandle = TRUE;
	sa.lpSecurityDescriptor = NULL;

	if (!CreatePipe(&m_hOutputRead, &m_hOutputWrite, &sa, 0))
	{
		AppendOutput(_T("파이프 생성 실패\r\n"));
		DeleteFile(scriptPath);
		return;
	}

	SetHandleInformation(m_hOutputRead, HANDLE_FLAG_INHERIT, 0);

	// 프로세스 시작 정보 설정
	STARTUPINFO si;
	ZeroMemory(&si, sizeof(si));
	si.cb = sizeof(si);
	si.dwFlags = STARTF_USESTDHANDLES | STARTF_USESHOWWINDOW;
	si.hStdOutput = m_hOutputWrite;
	si.hStdError = m_hOutputWrite;
	si.wShowWindow = SW_HIDE;

	PROCESS_INFORMATION pi;
	ZeroMemory(&pi, sizeof(pi));

	// 명령줄 생성
	CString cmdLine;
	cmdLine.Format(_T("\"%s\" \"%s\""), m_strPythonPath, scriptPath);

	// 프로세스 생성
	m_bRunning = true;
	if (!CreateProcess(NULL, cmdLine.GetBuffer(), NULL, NULL, TRUE, 
		CREATE_NO_WINDOW, NULL, NULL, &si, &pi))
	{
		AppendOutput(_T("Python 프로세스를 시작할 수 없습니다.\r\n"));
		AppendOutput(_T("Python 경로를 확인하세요.\r\n"));
		m_bRunning = false;
		CloseHandle(m_hOutputRead);
		CloseHandle(m_hOutputWrite);
		m_hOutputRead = NULL;
		m_hOutputWrite = NULL;
		DeleteFile(scriptPath);
		return;
	}

	m_hProcess = pi.hProcess;
	CloseHandle(pi.hThread);
	CloseHandle(m_hOutputWrite);
	m_hOutputWrite = NULL;

	// 출력 읽기 스레드 시작
	CreateThread(NULL, 0, StaticReadOutputThread, this, 0, NULL);

	// 프로세스 완료 대기 (별도 스레드에서)
	CreateThread(NULL, 0, [](LPVOID lpParam) -> DWORD {
		CPYTesterDlg* pDlg = (CPYTesterDlg*)lpParam;
		WaitForSingleObject(pDlg->m_hProcess, INFINITE);
		
		DWORD exitCode = 0;
		GetExitCodeProcess(pDlg->m_hProcess, &exitCode);
		
		CString msg;
		msg.Format(_T("\r\n=== 실행 완료 (종료 코드: %d) ===\r\n"), exitCode);
		pDlg->AppendOutput(msg);
		
		CloseHandle(pDlg->m_hProcess);
		if (pDlg->m_hOutputRead)
		{
			CloseHandle(pDlg->m_hOutputRead);
			pDlg->m_hOutputRead = NULL;
		}
		
		pDlg->m_hProcess = NULL;
		pDlg->m_bRunning = false;
		
		return 0;
	}, this, 0, NULL);

	// 설정 저장
	SaveSettings();
}

void CPYTesterDlg::OnBnClickedBtnStop()
{
	if (!m_bRunning || !m_hProcess)
	{
		AppendOutput(_T("실행 중인 프로세스가 없습니다.\r\n"));
		return;
	}

	AppendOutput(_T("\r\n=== 프로세스 중지 중... ===\r\n"));
	TerminateProcess(m_hProcess, 1);
	m_bRunning = false;
}

void CPYTesterDlg::OnBnClickedBtnClear()
{
	m_editOutput.SetWindowText(_T(""));
}

void CPYTesterDlg::OnBnClickedBtnBrowsePython()
{
	CFileDialog dlg(TRUE, _T("exe"), _T("python.exe"),
		OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST,
		_T("실행 파일 (*.exe)|*.exe|모든 파일 (*.*)|*.*||"));

	if (dlg.DoModal() == IDOK)
	{
		m_strPythonPath = dlg.GetPathName();
		m_editPythonPath.SetWindowText(m_strPythonPath);
		SaveSettings();
	}
}

void CPYTesterDlg::OnBnClickedBtnOpenScript()
{
	CFileDialog dlg(TRUE, _T("py"), NULL,
		OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST,
		_T("Python 파일 (*.py)|*.py|모든 파일 (*.*)|*.*||"));

	if (dlg.DoModal() == IDOK)
	{
		m_strCurrentScriptPath = dlg.GetPathName();
		
		// UTF-8 파일 읽기
		std::ifstream file;
		file.open((LPCTSTR)m_strCurrentScriptPath, std::ios::in | std::ios::binary);
		if (file.is_open())
		{
			std::string content((std::istreambuf_iterator<char>(file)),
				std::istreambuf_iterator<char>());
			file.close();

			// UTF-8을 유니코드로 변환
			int len = MultiByteToWideChar(CP_UTF8, 0, content.c_str(), -1, NULL, 0);
			if (len > 0)
			{
				wchar_t* wbuf = new wchar_t[len];
				MultiByteToWideChar(CP_UTF8, 0, content.c_str(), -1, wbuf, len);
				m_strScriptContent = wbuf;
				delete[] wbuf;
			}
			else
			{
				m_strScriptContent = CA2T(content.c_str());
			}

			m_editScript.SetWindowText(m_strScriptContent);
		}
		else
		{
			MessageBox(_T("파일을 열 수 없습니다."), _T("오류"), MB_ICONERROR);
		}
	}
}

void CPYTesterDlg::OnBnClickedBtnSaveScript()
{
	CFileDialog dlg(FALSE, _T("py"), 
		m_strCurrentScriptPath.IsEmpty() ? _T("script.py") : m_strCurrentScriptPath,
		OFN_OVERWRITEPROMPT,
		_T("Python 파일 (*.py)|*.py|모든 파일 (*.*)|*.*||"));

	if (dlg.DoModal() == IDOK)
	{
		m_strCurrentScriptPath = dlg.GetPathName();
		m_editScript.GetWindowText(m_strScriptContent);

		// UTF-8로 저장
		std::ofstream file;
		file.open((LPCTSTR)m_strCurrentScriptPath, std::ios::out | std::ios::binary);
		if (file.is_open())
		{
			CT2A utf8Script(m_strScriptContent, CP_UTF8);
			file.write(utf8Script, strlen(utf8Script));
			file.close();
			
			AppendOutput(_T("파일이 저장되었습니다: "));
			AppendOutput(m_strCurrentScriptPath);
			AppendOutput(_T("\r\n"));
		}
		else
		{
			MessageBox(_T("파일을 저장할 수 없습니다."), _T("오류"), MB_ICONERROR);
		}
	}
}

