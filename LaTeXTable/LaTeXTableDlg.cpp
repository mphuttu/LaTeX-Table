
// LaTeXTableDlg.cpp : implementation file
//

#include "stdafx.h"
#include "LaTeXTable.h"
#include "LaTeXTableDlg.h"
#include "CellContentDialog.h"
#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CAboutDlg dialog used for App About

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// Dialog Data
	enum { IDD = IDD_ABOUTBOX };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

// Implementation
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(CAboutDlg::IDD)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CLaTeXTableDlg dialog



CLaTeXTableDlg::CLaTeXTableDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CLaTeXTableDlg::IDD, pParent)
	, m_rows(0)
	, m_cols(0)
	, m_alignment(0)
	, m_caption(_T(""))
	, m_output(_T(""))
	, m_horizontalLines(FALSE)
	, m_boldHeader(FALSE)
	, m_headerBg(FALSE)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CLaTeXTableDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_ROWS, m_editRows);
	DDX_Control(pDX, IDC_EDIT_COLS, m_editCols);
	DDX_Control(pDX, IDC_EDIT_CAPTION, m_editCaption);
	DDX_Control(pDX, IDC_EDIT_OUTPUT, m_editOutput);
	DDX_Control(pDX, IDC_RADIO_LEFT, m_radioLeft);
	DDX_Control(pDX, IDC_RADIO_CENTER, m_radioCenter);
	DDX_Control(pDX, IDC_RADIO_RIGHT, m_radioRight);
	DDX_Text(pDX, IDC_EDIT_ROWS, m_rows);
	DDX_Text(pDX, IDC_EDIT_COLS, m_cols);
	DDX_Text(pDX, IDC_EDIT_CAPTION, m_caption);
	DDX_Control(pDX, IDC_CHECK_HLINES, m_checkHLines);
	DDX_Control(pDX, IDC_CHECK_BOLDHEADER, m_checkBoldHeader);
	DDX_Control(pDX, IDC_CHECK_HEADERBG, m_checkHeaderBg);
	DDX_Check(pDX, IDC_CHECK_HLINES, m_horizontalLines);
	DDX_Check(pDX, IDC_CHECK_BOLDHEADER, m_boldHeader);
	DDX_Check(pDX, IDC_CHECK_HEADERBG, m_headerBg);
}

BEGIN_MESSAGE_MAP(CLaTeXTableDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_BUTTON_GENERATE, &CLaTeXTableDlg::OnBnClickedButtonGenerate)
END_MESSAGE_MAP()


// CLaTeXTableDlg message handlers

BOOL CLaTeXTableDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// Add "About..." menu item to system menu.

	// IDM_ABOUTBOX must be in the system command range.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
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

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon

	// TODO: Add extra initialization here

	return TRUE;  // return TRUE  unless you set the focus to a control
}

void CLaTeXTableDlg::OnSysCommand(UINT nID, LPARAM lParam)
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

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CLaTeXTableDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

// The system calls this function to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CLaTeXTableDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}



void CLaTeXTableDlg::OnBnClickedButtonGenerate()
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);

	CString alignmentChar;

	if ( m_alignment == 0 ) {
		alignmentChar = _T("l");
	} else if ( alignmentChar == 1) {
		alignmentChar = _T("c");
	} else if ( m_alignment == 2) {
		alignmentChar = _T("r");
	}

	CString latex;
	latex.Format(_T("\\begin{table}[htbp]\n\\centering\n\\caption{%s}\n\\begin{tabular}{|"), m_caption);

	for (int i = 0; i < m_cols; ++i) {
		latex += alignmentChar + _T("|");
	}
	latex += _T("}\n");

	if (m_horizontalLines) {
		latex += _T("\\hline\n");
	}

	for ( int i = 0; i < m_rows; ++i) {
		for ( int j = 0; j < m_cols; ++j) {
			CCellContentDialog cellDialog(i+1,j+1, this);
			if ( cellDialog.DoModal() == IDOK) {
				CString cellContent = cellDialog.GetCellContent();	
				if ( i == 0 && m_boldHeader) {
					cellContent = _T("\\textbf{") + cellContent + _T("}");
				}
				latex += cellContent;
				if ( j < m_cols - 1) {
					latex += _T(" & ");
				}
			} else {
				return;
			}
		}
		latex += _T(" \\\\\n");
		if ( m_horizontalLines && i != m_rows -1) {
			latex += _T("\\hline\n");
		}
	}

	latex += _T("\\end{tabular}\n\\end{table}");

	m_output = latex;
	UpdateData(FALSE);
	m_editOutput.SetWindowText(m_output);
}
