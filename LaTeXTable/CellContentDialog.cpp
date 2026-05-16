// CellContentDialog.cpp : implementation file
//

#include "stdafx.h"
#include "LaTeXTable.h"
#include "CellContentDialog.h"
#include "afxdialogex.h"


// CCellContentDialog dialog

IMPLEMENT_DYNAMIC(CCellContentDialog, CDialogEx)

CCellContentDialog::CCellContentDialog(int row, int col, CWnd* pParent /*=NULL*/)
	: CDialogEx(CCellContentDialog::IDD, pParent)
	, m_row(row)
	, m_col(col)
	, m_cellContent(_T(""))
{

}

CCellContentDialog::~CCellContentDialog()
{
}

void CCellContentDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_CELLCONTENT, m_cellContent);
	DDX_Control(pDX, IDC_EDIT_CELLCONTENT, m_editCellContent);
}


BEGIN_MESSAGE_MAP(CCellContentDialog, CDialogEx)
END_MESSAGE_MAP()


// CCellContentDialog message handlers
BOOL CCellContentDialog::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	CString title;
	title.Format(_T("Content for the cell (%d, %d)"), m_row, m_col);
	SetWindowText(title);
	return TRUE;
}