
// LaTeXTableDlg.h : header file
//

#pragma once
#include "afxwin.h"


// CLaTeXTableDlg dialog
class CLaTeXTableDlg : public CDialogEx
{
// Construction
public:
	CLaTeXTableDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	enum { IDD = IDD_LATEXTABLE_DIALOG };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support


// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	
private:
	CEdit m_editRows;
	CEdit m_editCols;
	CEdit m_editCaption;
	CEdit m_editOutput;
	int m_rows;
	int m_cols;
	int m_alignment;
	CString m_caption;
	CString m_output;
	CButton m_radioLeft;
	CButton m_radioCenter;
	CButton m_radioRight;
public:
	afx_msg void OnBnClickedButtonGenerate();
private:
	CButton m_checkHLines;
	CButton m_checkBoldHeader;
	CButton m_checkHeaderBg;
	BOOL m_horizontalLines;
	BOOL m_boldHeader;
	BOOL m_headerBg;
};
