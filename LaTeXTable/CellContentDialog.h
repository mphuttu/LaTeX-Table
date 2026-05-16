#pragma once


// CCellContentDialog dialog

class CCellContentDialog : public CDialogEx
{
	DECLARE_DYNAMIC(CCellContentDialog)

public:
	CCellContentDialog(int row, int col, CWnd* pParent = nullptr);   // standard constructor, NULL
	virtual ~CCellContentDialog();

// Dialog Data
	enum { IDD = IDD_CELLCONTENT_DIALOG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()
private:
	int m_row;
	int m_col;
	CString m_cellContent;
	CEdit m_editCellContent;
public:

	CString GetCellContent(void) const
	{
		return m_cellContent;
	}
};
