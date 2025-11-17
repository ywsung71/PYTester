// PYTesterDlg.h: 헤더 파일
//

#pragma once
#include <windows.h>

// CPYTesterDlg 대화 상자
class CPYTesterDlg : public CDialogEx
{
// 생성입니다.
public:
	CPYTesterDlg(CWnd* pParent = nullptr);	// 표준 생성자입니다.

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_PYTESTER_DIALOG };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.


// 구현입니다.
protected:
	HICON m_hIcon;

	// 생성된 메시지 맵 함수
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	DECLARE_MESSAGE_MAP()

public:
	// Python 스크립트 실행 관련 변수
	CEdit m_editScript;
	CListBox m_listOutput;
	CEdit m_editPythonPath;
	CString m_strPythonPath;
	CString m_strScriptContent;
	CString m_strCurrentScriptPath;
	
	HANDLE m_hProcess;
	HANDLE m_hOutputRead;
	HANDLE m_hOutputWrite;
	bool m_bRunning;

	// 컨트롤 메시지 핸들러
	afx_msg void OnBnClickedBtnRun();
	afx_msg void OnBnClickedBtnStop();
	afx_msg void OnBnClickedBtnClear();
	afx_msg void OnBnClickedBtnBrowsePython();
	afx_msg void OnBnClickedBtnOpenScript();
	afx_msg void OnBnClickedBtnSaveScript();
	
	// Helper 함수
	void LoadSettings();
	void SaveSettings();
	void ResizeControls();
	void AddLogLine(const CString& text);
	DWORD WINAPI ReadOutputThread(LPVOID lpParam);
	static DWORD WINAPI StaticReadOutputThread(LPVOID lpParam);
};
