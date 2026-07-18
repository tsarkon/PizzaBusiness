#include "mainframe.h"
#include "wnd_staff.h"
#include "wnd_stats.h"
#include "wnd_pizza.h"
#include "wnd_buy.h"
#include "wnd_bank.h"
#include "pbutils.h"
#include <wx/dcbuffer.h>
#include <wx/colour.h>
/*###########################################################################*/
//
//	CMainPanel Implementation
//
/*###########################################################################*/
wxBEGIN_EVENT_TABLE(CMainPanel, wxPanel)
	EVT_BUTTON(BTN_STATS, CMainPanel::OnStats)
	EVT_BUTTON(BTN_STAFF, CMainPanel::OnStaff)
	EVT_BUTTON(BTN_BUYSELL, CMainPanel::OnBuySell)
	EVT_BUTTON(BTN_PIZZAS, CMainPanel::OnPizzas)
	EVT_BUTTON(BTN_ENDTURN, CMainPanel::OnEndTurn)
	EVT_BUTTON(BTN_MAINMENU, CMainPanel::OnMainMenu)
	EVT_BUTTON(BTN_BANK, CMainPanel::OnBank)
	EVT_PAINT(CMainPanel::OnPaint)
// OBSOLETE REPAINT ()
//	REPAINT_BUTTONS(-1, CMainPanel::OnPaintButton)
wxEND_EVENT_TABLE()
/*---------------------------------------------------------------------------*/
CMainPanel::CMainPanel(wxFrame* frame, int x, int y, int width, int height) :
wxPanel(frame, -1, wxPoint(x, y), wxSize(width, height)),
m_BmpBk("bground.bmp", wxBITMAP_TYPE_BMP), // load the background bitmap
m_BmpUI("mainwnd.bmp", wxBITMAP_TYPE_BMP),
m_BmpTemp("mainbk.bmp", wxBITMAP_TYPE_BMP),
m_bFullScreen(false)
{
	m_pCurRestaurant = NULL;

	// nullify the pointers
	m_pBtnStaff = NULL;
	m_pBtnStats = NULL;
	m_pBtnBuySell = NULL;
	m_pBtnPizzas = NULL;
	m_pBtnBank = NULL;
	m_pBtnEndTurn = NULL;
	m_pBtnMainMenu = NULL;

	// set dimensions of the nav bars along the window
	m_navbar_width = 128;
	m_navbar_height = 48;

	// set dimensions of the nav bar buttons
	m_button_width = 100; 
	m_button_height = 30;

	// get a pointer to the Application object
	this->m_pApplication = &wxGetApp();

    this->SetBackgroundStyle(wxBG_STYLE_PAINT);
	this->SetBackgroundColour(wxColour(0,0,0));
}
/*---------------------------------------------------------------------------*/
CMainPanel::~CMainPanel()
{
	// delete the buttons
	if(m_pBtnStaff)
		this->m_pBtnStaff->Destroy();

	if(m_pBtnStats)
		m_pBtnStats->Destroy();

	if(m_pBtnBuySell)
		m_pBtnBuySell->Destroy();

	if(m_pBtnPizzas)
		m_pBtnPizzas->Destroy();

	if(m_pBtnBank)
		m_pBtnBank->Destroy();

	if(m_pBtnEndTurn)
		m_pBtnEndTurn->Destroy();

	if(m_pBtnMainMenu)
		m_pBtnMainMenu->Destroy();
}
/*---------------------------------------------------------------------------*/
void CMainPanel::CreateNavButtons()
{
	const short btn_spacing = 10;
	short b = 0, y = 0;

	// Load the UI bitmap to extract sub-images for buttons
	// In a real 3.2 app, you'd ideally have separate PNGs, 
	// but here we slice the existing m_BmpUI.
	wxBitmap btnSheet = m_BmpUI; 

	for(b = 0, y = btn_spacing * 3 ; b < 7 ; b++, y += btn_spacing + 30)
	{
		if(b == 5) y += btn_spacing * 2; // end turn spacing
		if(b == 6) continue;

		wxWindowID btnId = BTN_STATS + b;
		
		// Create the standard wxButton
		wxButton* pButton = new wxButton(this, btnId, "",
			FromDIP(wxPoint(((CMainFrame*)this->GetParent())->m_FrameWidth-(m_navbar_width/2)-(m_button_width/2), y)),
			FromDIP(wxSize(m_button_width, m_button_height)),
			wxBU_EXACTFIT | wxBORDER_NONE); // Remove borders for the custom look

		// Extract the button sub-bitmap from your sprite sheet (m_BmpUI)
		// Based on your original OnPaintButton logic: 
		// Normal: x=202, Hover: x=101, Pressed: x=0
		int spriteY = 0;
		switch(btnId) {
			case BTN_PIZZAS:  spriteY = 0;   break;
			case BTN_BUYSELL: spriteY = 31;  break;
			case BTN_ENDTURN: spriteY = 62;  break;
			case BTN_MAINMENU:spriteY = 93;  break;
			case BTN_BANK:    spriteY = 124; break;
			case BTN_STAFF:   spriteY = 155; break;
			case BTN_STATS:   spriteY = 186; break;
		}

		// Assign Bitmaps for different states (Modern wxWidgets 3.2 way)
		pButton->SetBitmap(btnSheet.GetSubBitmap(wxRect(202, spriteY, m_button_width, m_button_height)));
		pButton->SetBitmapCurrent(btnSheet.GetSubBitmap(wxRect(101, spriteY, m_button_width, m_button_height)));
		pButton->SetBitmapPressed(btnSheet.GetSubBitmap(wxRect(0, spriteY, m_button_width, m_button_height)));

		// Assign to member pointers
		switch(b) {
			case 0: m_pBtnStats = pButton; break;
			case 1: m_pBtnStaff = pButton; break;
			case 2: m_pBtnBuySell = pButton; break;
			case 3: m_pBtnPizzas = pButton; break;
			case 4: m_pBtnBank = pButton; break;
			case 5: m_pBtnEndTurn = pButton; break;
		}
	}

	// Create Main Menu Button (separate loop in your original code)
	int menuY = 600 - 48 - 30;
	m_pBtnMainMenu = new wxButton(this, BTN_MAINMENU, "",
		FromDIP(wxPoint(((CMainFrame*)this->GetParent())->m_FrameWidth-(m_navbar_width/2)-(m_button_width/2), menuY)),
		FromDIP(wxSize(m_button_width, m_button_height)),
		wxBU_EXACTFIT | wxBORDER_NONE);
	
	m_pBtnMainMenu->SetBitmap(btnSheet.GetSubBitmap(wxRect(202, 93, m_button_width, m_button_height)));
	m_pBtnMainMenu->SetBitmapCurrent(btnSheet.GetSubBitmap(wxRect(101, 93, m_button_width, m_button_height)));
	m_pBtnMainMenu->SetBitmapPressed(btnSheet.GetSubBitmap(wxRect(0, 93, m_button_width, m_button_height)));
}/*---------------------------------------------------------------------------*/
void CMainPanel::OnBuySell(wxCommandEvent& event)
{
	CDataPool *pDataPool = &this->m_pApplication->m_Simulator.m_DataPool;
	//CBuySellDlg dialog(this, this->m_pCurRestaurant, pDataPool->m_TableList,
	//	pDataPool->m_OvenList, pDataPool->m_IngList, pDataPool->m_AdList,
	//	pDataPool->m_Chair_price);
    CBuySellDlg dialog(this, this->m_pCurRestaurant, pDataPool);
	dialog.Centre();
	dialog.ShowModal();
}
/*---------------------------------------------------------------------------*/
void CMainPanel::OnEndTurn(wxCommandEvent& event)
{
	this->m_pApplication->m_Simulator.SimulateTurn();
	this->Refresh();
	this->m_pBtnBank->Refresh();
	this->m_pBtnBuySell->Refresh();
	this->m_pBtnEndTurn->Refresh();
	this->m_pBtnMainMenu->Refresh();
	this->m_pBtnPizzas->Refresh();
	this->m_pBtnStaff->Refresh();
	this->m_pBtnStats->Refresh();

	this->ShowStatsDialog();
}
/*---------------------------------------------------------------------------*/
void CMainPanel::OnMainMenu(wxCommandEvent& event)
{
	this->ShowMainMenu();
}
/*---------------------------------------------------------------------------*/
void CMainPanel::OnPizzas(wxCommandEvent& event)
{
	CPizzasDlg dlg(this, this->m_pCurRestaurant);
	dlg.Centre();
	dlg.ShowModal();
}
/*---------------------------------------------------------------------------*/
void CMainPanel::OnBank(wxCommandEvent& event)
{
	CBankDlg dlg(this, this->m_pCurRestaurant);
	dlg.ShowModal();
}
/*---------------------------------------------------------------------------*/
void CMainPanel::OnPaint(wxPaintEvent& event)
{
    // wxAutoBufferedPaintDC (no graphical glitches)
    wxAutoBufferedPaintDC dc(this);
    wxSize frame_size = GetClientSize();

    if (!m_pApplication->m_Simulator.IsGameInSession())
    {
        // Scale the background image to the size of the whole panel (High-DPI safe)
        wxImage img = m_BmpBk.ConvertToImage();
        wxBitmap scaledBk(img.Scale(frame_size.x, frame_size.y, wxIMAGE_QUALITY_HIGH));
        dc.DrawBitmap(scaledBk, 0, 0);
    }
    else
    {
        wxMemoryDC memDC;

        // Designed for 800x600 resolution
        const int base_width = 800;
        const int base_height = 600;
        const int snav_width = 128;
        const int bnav_height = 48;

        // Draw a scaled UI bitmap
        memDC.SelectObject(m_BmpUI);
        dc.StretchBlit(FromDIP(wxPoint(base_width - snav_width, 0)), FromDIP(wxSize(snav_width, base_height)),
                       &memDC, wxPoint(base_width - snav_width, 0), wxSize(snav_width, base_height));

        dc.StretchBlit(FromDIP(wxPoint(0, base_height - bnav_height)), FromDIP(wxSize(base_width, bnav_height)),
                       &memDC, wxPoint(0, base_height - bnav_height), wxSize(base_width, bnav_height));
        memDC.SelectObject(wxNullBitmap);

        // Draw the "budget" text
        if (m_pCurRestaurant)
        {
            double rest_budget = m_pCurRestaurant->GetBudget();
            wxString budgetStr = wxString::Format("Budget: $%.2f", rest_budget);

            dc.SetTextForeground(*wxBLACK);

            // FromDIP is important for 4K display readability
            wxFont infoFont(FromDIP(12), wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL);
            dc.SetFont(infoFont);

            // Place the text relative to the scaled navbar
            dc.DrawText(budgetStr, FromDIP(wxPoint(250, base_height - bnav_height - 0)));
        }

        // Draw the temporary background image
        memDC.SelectObject(m_BmpTemp);
        dc.StretchBlit(FromDIP(wxPoint(0, 0)), FromDIP(wxSize(base_width - snav_width, base_height - bnav_height)),
                       &memDC, wxPoint(0, 0), wxSize(base_width - snav_width, base_height - bnav_height));
        memDC.SelectObject(wxNullBitmap);
    }
}


/*---------------------------------------------------------------------------*/
void CMainPanel::OnStaff(wxCommandEvent& event)
{
	CStaffDlg dialog(this, this->m_pCurRestaurant,
		&this->m_pApplication->m_Simulator.m_DataPool.m_CanList);
	//dialog.SetPeopleList(&this->m_pApplication->m_Simulator.m_DataPool.m_CanList);

	dialog.Centre();
	dialog.ShowModal();
}
/*---------------------------------------------------------------------------*/
void CMainPanel::OnStats(wxCommandEvent& event)
{
	this->ShowStatsDialog();
}
/*---------------------------------------------------------------------------*/
void CMainPanel::ShowMainMenu()
{
    // Create the dialog med High-DPI support using FromDIP
    
    this->m_MainMenu = new CMainMenu(this, wxID_ANY, "Main Menu",
        wxDefaultPosition,
        FromDIP(wxSize(400, 300)),
        wxSIMPLE_BORDER);

    // Set the dialog as modal
    int iResult = this->m_MainMenu->ShowModal();

    switch(iResult)
    {
    case IDC_NEWGAME:
        if (m_pApplication) {
            m_pApplication->m_Simulator.StartNewGame();
            m_pCurRestaurant = m_pApplication->m_Simulator.GetHumanPlayer()->GetRestaurant();
        }
        break;

    case IDC_QUIT:
        // Close(true) is standard, 'TRUE' (upper-case) is old-school Win32
        if (GetParent()) {
            GetParent()->Close(true);
        }
        break;
    }

    // Destroy() dialog windows after using ShowModal for memory-safety reasons.
    this->m_MainMenu->Destroy();
    this->m_MainMenu = nullptr;

    // Force a redraw of the panel.
    this->Refresh();
    this->Update();
}

/*---------------------------------------------------------------------------*/
void CMainPanel::ShowStatsDialog()
{
	CDayStatsDlg dialog(this, this->m_pCurRestaurant);
	dialog.Centre();
	dialog.ShowModal();
}
/*###########################################################################*/
//
//	CMainFrame Implementation
//
/*###########################################################################*/
wxBEGIN_EVENT_TABLE(CMainFrame, wxFrame)
	EVT_BUTTON(BUTTON_TEST, CMainFrame::OnCommand)
wxEND_EVENT_TABLE()
/*---------------------------------------------------------------------------*/
CMainFrame::CMainFrame(const wxString& title, const wxPoint& pos, const wxSize& size) :
wxFrame((wxFrame*)NULL, -1, title, pos, size, wxCAPTION|wxMINIMIZE_BOX|wxSYSTEM_MENU)
{
	// get a pointer to the Application object
	this->m_pApplication = &wxGetApp();

	this->m_FrameWidth = 800;
	this->m_FrameHeight = 600;

	this->SetBackgroundColour(wxColour(0,0,0));

	this->SetClientSize(wxSize(m_FrameWidth, m_FrameHeight));
	this->Centre();

	// create the panel
	this->m_Panel = new CMainPanel(this, 0, 0, -1, -1);
	this->Show(TRUE);

  	this->m_Panel->ShowMainMenu();
	this->m_Panel->CreateNavButtons();
}
/*---------------------------------------------------------------------------*/
CMainFrame::~CMainFrame()
{
	this->m_Panel->Destroy();
}
/*---------------------------------------------------------------------------*/
void CMainFrame::OnCommand(wxCommandEvent& event)
{

}
/*---------------------------------------------------------------------------*/





