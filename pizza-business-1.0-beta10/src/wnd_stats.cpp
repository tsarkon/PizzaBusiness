#include "wnd_stats.h"
#include <wx/notebook.h>
#include <wx/dcclient.h>
#include <format>

BEGIN_EVENT_TABLE(CDayStatsDlg, wxDialog)
	EVT_PAINT(CDayStatsDlg::OnPaint)
	EVT_BUTTON(-1, CDayStatsDlg::OnOKClicked)
END_EVENT_TABLE()

CDayStatsDlg::CDayStatsDlg(wxWindow *parent, CRestaurant* pRestaurant)
	:wxDialog(parent, -1, "Statistics Dialog", wxPoint(-1, -1), wxSize(500, 500), wxDEFAULT_DIALOG_STYLE, "dialogBox"),
	m_pRestaurant(pRestaurant)
{
	this->Centre();

	// FIX: Use .Printf() instead of the removed .sprintf()
	wxString caption;
	caption.Printf("Statistics for Restaurant [%d]", this->m_pRestaurant->GetId());
	this->SetTitle(caption);

	// create the notebook window
	const short nb_space_sides = 10;
	const short nb_space_bottom = 50;

	wxSize wndSize = this->wxWindow::GetClientSize();
	m_pNoteBook = new wxNotebook(this, -1, wxPoint(nb_space_sides, nb_space_sides),
		wxSize(wndSize.GetWidth() - (nb_space_sides * 2), wndSize.GetHeight() - nb_space_bottom));
	
	CStatsPage1 *page1 = new CStatsPage1(m_pNoteBook);
	m_pNoteBook->AddPage(page1, "Daily Statistics");
	page1->Initialize(this->m_pRestaurant);

	CStatsPage2 *page2 = new CStatsPage2(m_pNoteBook);
	m_pNoteBook->AddPage(page2, "Expenditures");
	page2->Initialize(this->m_pRestaurant);

	CStatsPage3 *page3 = new CStatsPage3(m_pNoteBook);
	m_pNoteBook->AddPage(page3, "Money Made");
	page3->Initialize(this->m_pRestaurant);

	const short button_width = 75;
	const short button_height = 25;
	this->m_pOkButton = new wxButton(this, -1, "&Ok", 
		wxPoint(wndSize.GetWidth() - button_width - nb_space_sides,
		wndSize.GetHeight() - button_height - nb_space_sides),
		wxSize(button_width, button_height));
}

CDayStatsDlg::~CDayStatsDlg()
{
	this->m_pNoteBook->Destroy();
	this->m_pOkButton->Destroy();
}

void CDayStatsDlg::OnPaint([[maybe_unused]] wxPaintEvent &e)
{
	wxPaintDC paint(this);
}

void CDayStatsDlg::OnOKClicked([[maybe_unused]] wxCommandEvent &e)
{
	this->EndModal(wxID_OK);
}

wxBEGIN_EVENT_TABLE(CStatsPage1, wxWindow)
	EVT_BUTTON(101, CStatsPage1::OnClicked_PrevStats)
	EVT_BUTTON(102, CStatsPage1::OnClicked_NextStats)
	EVT_CHECKBOX(202, CStatsPage1::OnChecked_FilterChange)
wxEND_EVENT_TABLE()

CStatsPage1::CStatsPage1(wxWindow *parent) 
	: wxWindow(parent, -1, wxDefaultPosition, wxSize(470, 390)),
	  m_CurStatIndex(1), m_ColCount(0)
{}

CStatsPage1::~CStatsPage1()
{
	this->line->Destroy();
	this->income->Destroy();
	this->pizzasSold->Destroy();
	this->custsVisits->Destroy();
	this->custsLeft->Destroy();
	this->popularity->Destroy();
	this->m_pDayTitle->Destroy();
	this->m_pDayText->Destroy();

	m_BmpStatsBk->Destroy();
	this->m_pPrevButton->Destroy();
	this->m_pNextButton->Destroy();

	this->m_pListView->Destroy();
	this->m_pStaffTitle->Destroy();
	this->m_pCheckCook->Destroy();
	this->m_pCheckWaiter->Destroy();
	this->m_pCheckManager->Destroy();
}

void CStatsPage1::Initialize(CRestaurant* pRestaurant)
{
	this->m_pRestaurant = pRestaurant;
	wxSize wndSize = this->GetClientSize();

	wxBitmap bmpStatsBk;
	bmpStatsBk.LoadFile("stats_bk.bmp", wxBITMAP_TYPE_BMP);
	wxMask *bk_mask = new wxMask(bmpStatsBk, wxColour(0,0,255));
	bmpStatsBk.SetMask(bk_mask);
	m_BmpStatsBk = new wxStaticBitmap(this, -1, bmpStatsBk, wxPoint(100, 50), wxSize(354, 97));

	line = new wxStaticLine(this, -1, wxPoint(10, 200), wxSize(wndSize.GetWidth()-20, 2));
	this->income = new wxStaticText(this, wxID_ANY, "", wxPoint(140, 60));
	this->pizzasSold = new wxStaticText(this, wxID_ANY, "", wxPoint(310, 60));
	this->custsVisits =  new wxStaticText(this, wxID_ANY, "", wxPoint(140, 90));
	this->custsLeft = new wxStaticText(this, wxID_ANY, "", wxPoint(140, 120));
	this->popularity = new wxStaticText(this, wxID_ANY, "", wxPoint(310, 90));

	this->income->SetBackgroundColour(wxColour(255,255,255));
	this->pizzasSold->SetBackgroundColour(wxColour(255,255,255));
	this->custsVisits->SetBackgroundColour(wxColour(255,255,255));
	this->custsLeft->SetBackgroundColour(wxColour(255,255,255));
	this->popularity->SetBackgroundColour(wxColour(255,255,255));

	wxFont statsFont(FromDIP(18), wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL,
				 wxFONTWEIGHT_BOLD, false, "Comic Sans MS", wxFONTENCODING_SYSTEM);

	this->m_pDayTitle = new wxStaticText(this, wxID_ANY, "Daily Statistics", FromDIP(wxPoint(100, 10)));
	this->m_pDayTitle->SetFont(statsFont);

	wxBitmap prev_bitmap;
	prev_bitmap.LoadFile("l_arrow.bmp", wxBITMAP_TYPE_BMP);
	wxMask *prev_mask = new wxMask(prev_bitmap, wxColour(255,255,255));
	prev_bitmap.SetMask(prev_mask);
	this->m_pPrevButton = new wxBitmapButton(this, 101, prev_bitmap, wxPoint(100, 155), wxSize(50, 36));

	wxBitmap next_bitmap;
	next_bitmap.LoadFile("r_arrow.bmp", wxBITMAP_TYPE_BMP);
	wxMask *next_mask = new wxMask(next_bitmap, wxColour(255,255,255));
	next_bitmap.SetMask(next_mask);
	this->m_pNextButton = new wxBitmapButton(this, 102, next_bitmap, wxPoint(wndSize.GetWidth()-60, 155), wxSize(50, 36));

	this->m_pDayText = new wxStaticText(this, -1, "Sunday", wxPoint(150, 165), 
		wxSize((wndSize.GetWidth()-60)-150, 25), wxALIGN_CENTRE);

	m_pStaffTitle = new wxStaticText(this, -1, "", wxPoint(100, 210));
	m_pStaffTitle->SetFont(statsFont);
	m_pStaffTitle->SetLabel("The Staff");

	this->m_pListView = new wxListCtrl(this, -1, wxPoint(100, 245), 
		wxSize(wndSize.GetWidth()-110, wndSize.GetHeight()-255), wxLC_REPORT);

	m_pCheckCook = new wxCheckBox(this, 202, "Cooks", wxPoint(20, 265));
	m_pCheckWaiter = new wxCheckBox(this, 202, "Waiters", wxPoint(20, 295));
	m_pCheckManager = new wxCheckBox(this, 202, "Managers", wxPoint(20, 325));

	m_pCheckCook->SetValue(true);
	m_pCheckWaiter->SetValue(true);
	m_pCheckManager->SetValue(true);

	this->RefreshStatistics();
	this->RefreshStaffList();
}

void CStatsPage1::OnChecked_FilterChange([[maybe_unused]] wxCommandEvent &e)
{
	this->RefreshStaffList();
}

void CStatsPage1::OnClicked_NextStats([[maybe_unused]] wxCommandEvent &e)
{
	if (this->m_CurStatIndex > 1) {
		this->m_CurStatIndex--;
		this->RefreshStatistics();
	}
}

void CStatsPage1::OnClicked_PrevStats([[maybe_unused]] wxCommandEvent &e)
{
	unsigned int count = this->m_pRestaurant->m_StatsList.GetCount();
	if (this->m_CurStatIndex < count) {
		this->m_CurStatIndex++;
		this->RefreshStatistics();
	}
}

void CStatsPage1::RefreshStaffList()
{
	this->m_pListView->DeleteAllItems();
	while (this->m_ColCount > 0) {
		this->m_pListView->DeleteColumn(0);
		this->m_ColCount--;
	}

	long index_name = 0, index_title = 1, index_ordered = 4, index_served = 5,
		 index_cooked = 6, index_days_worked = 2, index_salary = 3;

	this->m_pListView->InsertColumn(index_name, "Name", wxLIST_FORMAT_LEFT, 200);
	this->m_pListView->InsertColumn(index_title, "Position", wxLIST_FORMAT_LEFT, 100);
	this->m_pListView->InsertColumn(index_days_worked, "Days Worked", wxLIST_FORMAT_LEFT, 100);
	this->m_pListView->InsertColumn(index_salary, "Salary", wxLIST_FORMAT_LEFT, 100);
	this->m_ColCount = 4;

	if (this->m_pCheckWaiter->GetValue()) {
		this->m_pListView->InsertColumn(index_ordered, "Pizzas Ordered", wxLIST_FORMAT_LEFT, 100);
		this->m_pListView->InsertColumn(index_served, "Pizzas Served", wxLIST_FORMAT_LEFT, 100);
		this->m_ColCount += 2;
	}
	if (this->m_pCheckCook->GetValue()) {
		index_cooked = this->m_ColCount;
		this->m_pListView->InsertColumn(index_cooked, "Pizzas Cooked", wxLIST_FORMAT_LEFT, 100);
		this->m_ColCount++;
	}

	for (unsigned int c = 1; c <= this->m_pRestaurant->m_EmpList.GetCount(); c++) {
		CEmployee *pWorker = this->m_pRestaurant->m_EmpList.GetItem(c);
		Emp_Title title = pWorker->GetTitle();

		if ((this->m_pCheckWaiter->GetValue() && title == TITLE_WAITER) ||
			(this->m_pCheckCook->GetValue() && title == TITLE_CHEF) ||
			(this->m_pCheckManager->GetValue() && title == TITLE_MANAGER)) 
		{
			auto name = pWorker->GetName();
			
			wxListItem item;
			item.m_mask = wxLIST_MASK_TEXT;
			item.m_text = wxString(name.data(), name.size());
			item.m_itemId = this->m_pListView->InsertItem(item);

			item.m_text = std::format("{}", pWorker->GetDaysEmployed());
			item.m_col = index_days_worked;
			this->m_pListView->SetItem(item);

			item.m_text = std::format("${:.2f}", pWorker->GetSalary());
			item.m_col = index_salary;
			this->m_pListView->SetItem(item);

			if (title == TITLE_CHEF) {
				item.m_text = "Cook";
				item.m_col = index_title;
				this->m_pListView->SetItem(item);

				item.m_text = std::format("{}", pWorker->GetStatistic(PIZZAS_COOKED, INDEX_STATS_TOTALS));
				item.m_col = index_cooked;
				this->m_pListView->SetItem(item);
			}
			else if (title == TITLE_WAITER) {
				item.m_text = "Waiter";
				item.m_col = index_title;
				this->m_pListView->SetItem(item);

				item.m_text = std::format("{}", pWorker->GetStatistic(PIZZAS_ORDERED, INDEX_STATS_TOTALS));
				item.m_col = index_ordered;
				this->m_pListView->SetItem(item);

				item.m_text = std::format("{}", pWorker->GetStatistic(PIZZAS_SERVED, INDEX_STATS_TOTALS));
				item.m_col = index_served;
				this->m_pListView->SetItem(item);
			}
			else if (title == TITLE_MANAGER) {
				item.m_text = "Manager";
				item.m_col = index_title;
				this->m_pListView->SetItem(item);
			}
		}
	}
}

void CStatsPage1::RefreshStatistics()
{
	DayStats *pStats = this->m_pRestaurant->m_StatsList.GetItem(m_CurStatIndex);
	if (pStats) {
		this->income->SetLabel(std::format("Money Income: ${:.2f}", pStats->money_made));
		this->pizzasSold->SetLabel(std::format("Pizzas Sold: {}", pStats->pizzas_sold));
		this->custsVisits->SetLabel(std::format("Customer Visits: {}", pStats->customers_enter));
		this->custsLeft->SetLabel(std::format("Customers that left: {}", pStats->customers_longwait + pStats->customers_nospace));
		this->popularity->SetLabel(std::format("Popularity: {:.2f}", pStats->popularity));

		int day = pStats->turn_id % 7;
		switch (day) {
			case 0: this->m_pDayText->SetLabel("Sunday"); break;
			case 1: this->m_pDayText->SetLabel("Monday"); break;
			case 2: this->m_pDayText->SetLabel("Tuesday"); break;
			case 3: this->m_pDayText->SetLabel("Wednesday"); break;
			case 4: this->m_pDayText->SetLabel("Thursday"); break;
			case 5: this->m_pDayText->SetLabel("Friday"); break;
			case 6: this->m_pDayText->SetLabel("Saturday"); break;
		}
	} else {
		this->m_pDayTitle->SetLabel("Daily Statistics (None yet)");
	}
}

BEGIN_EVENT_TABLE(CStatsPage2, wxWindow)
END_EVENT_TABLE()

CStatsPage2::CStatsPage2(wxWindow *parent) : wxWindow(parent, -1, wxDefaultPosition, wxSize(470, 390))
{
	m_pChartIncome = new CPieChartWnd(this, -1, wxPoint(20,20), wxSize(400, 200));
}

CStatsPage2::~CStatsPage2()
{
	m_pChartIncome->Destroy();
}

void CStatsPage2::Initialize(CRestaurant *pRestaurant)
{
	this->m_pRestaurant = pRestaurant;
	Expenditures temp = this->m_pRestaurant->expenses;

	m_pChartIncome->AddSlice(const_cast<char*>("Advertisements"), static_cast<long>(temp.ads));
	m_pChartIncome->AddSlice(const_cast<char*>("Chairs"), static_cast<long>(temp.chairs));
	m_pChartIncome->AddSlice(const_cast<char*>("Ingredients"), static_cast<long>(temp.ingredients));
	m_pChartIncome->AddSlice(const_cast<char*>("Ovens"), static_cast<long>(temp.ovens));
	m_pChartIncome->AddSlice(const_cast<char*>("Tables"), static_cast<long>(temp.tables));
}

BEGIN_EVENT_TABLE(CStatsPage3, wxWindow)
	EVT_PAINT(CStatsPage3::OnPaint)
END_EVENT_TABLE()

CStatsPage3::CStatsPage3(wxWindow *parent) : wxWindow(parent, -1, wxDefaultPosition, wxSize(470, 390))
{}

CStatsPage3::~CStatsPage3() = default;

void CStatsPage3::Initialize(CRestaurant *pRestaurant)
{
	this->m_pRestaurant = pRestaurant;
	
	income.SetGraphHeight(380);
	income.SetGraphWidth(460);
	income.SetGraphPosition(wxPoint(0,0));
	income.SetPadding(20, 30, 30, 10);
	income.SetXAxisLabel("Day");
	income.SetYAxisLabel("Money Made in dollars");
	unsigned int count = this->m_pRestaurant->m_StatsList.GetCount();

	std::vector<lgCoord> points;
	points.reserve(count);

	for (unsigned int i = 1; i <= count; i++) {
		int j = this->m_pRestaurant->m_StatsList.GetItem(i)->turn_id;
		points.push_back(lgCoord(j, this->m_pRestaurant->m_StatsList.GetItem(i)->money_made));
	}
	income.SetGraphPoints(points);
}

void CStatsPage3::OnPaint([[maybe_unused]] wxPaintEvent &e)
{
	wxPaintDC paint(this);
	income.DrawGraph(paint);

	if (this->income.GetNumPoints() == 0)
		paint.DrawText("This graph will not show until you have simulated a turn", 10, 10);
}