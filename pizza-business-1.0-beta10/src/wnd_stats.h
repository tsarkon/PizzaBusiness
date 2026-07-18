#ifndef _J_WND_STATS_H_
#define _J_WND_STATS_H_

#include <wx/notebook.h>
#include <wx/dialog.h>
#include <wx/button.h>
#include <wx/statline.h>
#include <wx/stattext.h>
#include <wx/textctrl.h>
#include <wx/listctrl.h>
#include <wx/checkbox.h>
#include <wx/bmpbuttn.h>
#include <wx/statbmp.h>

#undef new
#include "datarest.h"
#include "pie_chart.h"
#include "graph.h"

class CDayStatsDlg : public wxDialog
{
public:
	CDayStatsDlg(wxWindow *parent, CRestaurant* pRestaurant);
	~CDayStatsDlg() override;

	void OnPaint(wxPaintEvent &e);
	void OnOKClicked(wxCommandEvent &e);

private:
	wxNotebook *m_pNoteBook;
	wxButton *m_pOkButton;
	CRestaurant *m_pRestaurant;

	DECLARE_EVENT_TABLE()
};

class CStatsPage1 : public wxWindow
{
public:
	CStatsPage1(wxWindow *parent);
	~CStatsPage1() override;

	void Initialize(CRestaurant* pRestaurant);
	void OnChecked_FilterChange(wxCommandEvent &e);
	void OnClicked_PrevStats(wxCommandEvent &e);
	void OnClicked_NextStats(wxCommandEvent &e);

private:
	void RefreshStatistics();
	void RefreshStaffList();

private:
	wxStaticLine* line;
	wxStaticText* income;
	wxStaticText* pizzasSold;
	wxStaticText* custsVisits;
	wxStaticText* custsLeft;
	wxStaticText* popularity;
	wxStaticText* m_pDayText;
	wxStaticText* m_pDayTitle;
	wxBitmapButton *m_pPrevButton;
	wxBitmapButton *m_pNextButton;
	wxStaticBitmap *m_BmpStatsBk;

	wxStaticText* m_pStaffTitle;
	wxListCtrl *m_pListView;
	wxCheckBox *m_pCheckCook;
	wxCheckBox *m_pCheckWaiter;
	wxCheckBox *m_pCheckManager;

	CRestaurant *m_pRestaurant;
	unsigned int m_CurStatIndex;
	unsigned short m_ColCount;

	DECLARE_EVENT_TABLE()
};

class CStatsPage2 : public wxWindow
{
public:
	CStatsPage2(wxWindow *parent);
	~CStatsPage2() override;

	void Initialize(CRestaurant* pRestaurant);

private:
	CRestaurant *m_pRestaurant;
	CPieChartWnd *m_pChartIncome;

	DECLARE_EVENT_TABLE()
};

class CStatsPage3 : public wxWindow
{
public:
	CStatsPage3(wxWindow *parent);
	~CStatsPage3() override;

	void Initialize(CRestaurant* pRestaurant);

protected:
	void OnPaint(wxPaintEvent &e);

private:
	CRestaurant *m_pRestaurant;
	LineGraph income;
	
	DECLARE_EVENT_TABLE()
};

#endif