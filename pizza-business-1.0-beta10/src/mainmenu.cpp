#include "mainmenu.h"
#include <wx/filedlg.h>
#include "mainframe.h"
/*###########################################################################*/
//
//	CMainMenu Implementation
//
/*###########################################################################*/
wxBEGIN_EVENT_TABLE(CMainMenu, wxDialog)
	EVT_PAINT(CMainMenu::OnPaint)
	EVT_LEFT_DOWN(CMainMenu::OnPressed)

	// button events
	EVT_BUTTON(IDC_NEWGAME, CMainMenu::OnNewGame)
	EVT_BUTTON(IDC_LOADGAME, CMainMenu::OnLoadGame)
	EVT_BUTTON(IDC_SAVEGAME, CMainMenu::OnSaveGame)
	EVT_BUTTON(IDC_QUIT, CMainMenu::OnQuit)

	REPAINT_BUTTONS(-1, CMainMenu::OnPaintButton)
wxEND_EVENT_TABLE()
/*---------------------------------------------------------------------------*/
CMainMenu::CMainMenu(wxWindow* parent, wxWindowID id, const wxString& title,
                     const wxPoint& pos, const wxSize& size, long style, const wxString& name)
    : wxDialog(parent, id, title, pos, size, style, name)
{
    // Null pointer init
    m_BtnNewGame = nullptr;
    m_BtnLoadGame = nullptr;
    m_BtnSaveGame = nullptr;
    m_BtnQuit = nullptr;

    // Load menu bitmap
    m_Bmp = wxBitmap("menu.bmp", wxBITMAP_TYPE_BMP);

    // Check if the bitmap loaded correctly or not
    if (!m_Bmp.IsOk()) {
        wxLogError("Could not load menu.bmp");
    }

    // Put the dialog window at the center of the screen
    this->Centre();

    // Create buttons
	wxBoxSizer* mainHorizontalSizer = new wxBoxSizer(wxHORIZONTAL);
	wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
	sizer->AddStretchSpacer();
	m_BtnNewGame = new wxButton(this, IDC_NEWGAME, "New Game", wxDefaultPosition, FromDIP(wxSize(130, 25)));
	m_BtnLoadGame = new wxButton(this, IDC_LOADGAME, "Load Game", wxDefaultPosition, FromDIP(wxSize(130, 25)));
	m_BtnSaveGame = new wxButton(this, IDC_SAVEGAME, "Save Game", wxDefaultPosition, FromDIP(wxSize(125, 25)));
	
	sizer->Add(m_BtnNewGame, 0, wxALL | wxEXPAND, 5);
	sizer->Add(m_BtnLoadGame, 0, wxALL | wxEXPAND, 5);
	sizer->Add(m_BtnSaveGame, 0, wxALL | wxEXPAND, 5);

	sizer->AddStretchSpacer();
		
	CApplication& app = wxGetApp();
	
		
	m_BtnQuit = new wxButton(this, IDC_QUIT, "Quit", wxDefaultPosition, FromDIP(wxSize(56, 30)));
	sizer->Add(m_BtnQuit, 0, wxALL | wxALIGN_RIGHT, 5);
	mainHorizontalSizer->AddStretchSpacer();    
	mainHorizontalSizer->Add(sizer, 0, wxALIGN_CENTER); 
	mainHorizontalSizer->AddStretchSpacer(); 

	this->SetSizer(mainHorizontalSizer);
	bool inSession = app.m_Simulator.IsGameInSession();
	m_BtnSaveGame->Show(inSession); 
	
	// Adjust the sizers
	this->Layout();
	

	


}

/*---------------------------------------------------------------------------*/
CMainMenu::~CMainMenu()
{
	if(this->m_BtnNewGame)
		this->m_BtnNewGame->Destroy();

	if(this->m_BtnLoadGame)
		this->m_BtnLoadGame->Destroy();

	if(this->m_BtnSaveGame)
		this->m_BtnSaveGame->Destroy();

	if(this->m_BtnQuit)
		this->m_BtnQuit->Destroy();
}
/*---------------------------------------------------------------------------*/
void CMainMenu::OnLoadGame(wxCommandEvent& event)
{
	// Create the dialog with wxFD_FILE_MUST_EXIST to ensure the user picks a valid file.
	// Using _() for the title allows for future translation support.
	wxFileDialog fileDialog(this, 
							_("Load file"), 
							wxEmptyString, 
							wxEmptyString, 
							"Saved games (*.pbg)|*.pbg", 
							wxFD_OPEN | wxFD_FILE_MUST_EXIST);

	if (fileDialog.ShowModal() == wxID_OK)
	{
		CApplication *pApp = &wxGetApp();
		
		// Safely convert the path to UTF-8 to handle special characters (like ö, ä, å).
		// This avoids the 'index out of bounds' risk associated with raw GetData() calls.
		wxString path = fileDialog.GetPath();
		pApp->m_Simulator.w_LoadGame(path.mb_str(wxConvUTF8));

		// Get the parent panel. Using wxDynamicCast is safer than a raw C-style cast.
		CMainPanel *pMainPanel = wxDynamicCast(this->GetParent(), CMainPanel);

		if (pMainPanel)
		{
			// Update the UI to reflect the loaded game state.
			COwner *pPlayer = pApp->m_Simulator.m_OwnerList.GetItem(1);
			if (pPlayer)
			{
				pMainPanel->SetCurrentRestaurant(pPlayer->GetRestaurant());
			}
		}

		// Close the modal dialog and return a result code.
		this->EndModal(wxID_OK);
	}
}
/*---------------------------------------------------------------------------*/
void CMainMenu::OnNewGame(wxCommandEvent& event)
{
	this->EndModal(IDC_NEWGAME);
}
/*---------------------------------------------------------------------------*/
void CMainMenu::OnPaint(wxPaintEvent& event)
{
	wxPaintDC hdc(this);

	// draw the background bitmap
	hdc.DrawBitmap(this->m_Bmp, 0, 0, false);
}
/*---------------------------------------------------------------------------*/
void CMainMenu::OnQuit(wxCommandEvent& event)
{
	this->EndModal(IDC_QUIT);
}
/*---------------------------------------------------------------------------*/
void CMainMenu::OnPaintButton(wxEvent &e)
{
	wxButton	*pButton = 0;
	int x = 0, y = 0;

	int id = e.GetId();
	switch(id)
	{
	case IDC_NEWGAME:
		{
			pButton = this->m_BtnNewGame;
			x = 0;
			y = 301;
		}
		break;

	case IDC_LOADGAME:
		{
			pButton = this->m_BtnLoadGame;
			x = 126;
			y = 301;
		}
		break;

	case IDC_SAVEGAME:
		{
			pButton = this->m_BtnSaveGame;
			x = 257;
			y = 301;
		}
		break;

	case IDC_QUIT:
		{
			pButton = this->m_BtnQuit;
			y = 353;
		}
		break;
	}

	if(pButton)
	{
		// create a memoryDC for the bitmap
		// and blit portion defined by x and y
		wxSize size = pButton->GetClientSize();

		wxClientDC dc(pButton);
		wxMemoryDC temp_dc;
		temp_dc.SelectObject(this->m_Bmp);
		dc.Blit(0, 0, size.GetWidth(), size.GetHeight(), &temp_dc, x, y);
		temp_dc.SelectObject(wxNullBitmap);
	}
}
/*---------------------------------------------------------------------------*/
void CMainMenu::OnPressed(wxMouseEvent &e)
{
	CApplication *pApp = &wxGetApp();
	if(pApp->m_Simulator.IsGameInSession() == true)
		this->EndModal(0);
}
/*---------------------------------------------------------------------------*/
void CMainMenu::OnSaveGame(wxCommandEvent& event)
{
	// Create the dialog with wxFD_OVERWRITE_PROMPT to warn if the file already exists.
	// This is standard behavior in modern applications to prevent accidental data loss.
	wxFileDialog fileDialog(this, 
							_("Save file"), 
							wxEmptyString, 
							wxEmptyString, 
							"Saved games (*.pbg)|*.pbg", 
							wxFD_SAVE | wxFD_OVERWRITE_PROMPT);

	// Show the dialog and check if the user clicked "OK"
	if (fileDialog.ShowModal() == wxID_OK)
	{
		CApplication *pApp = &wxGetApp();
		
		// Retrieve the path as a wxString. 
		// Modern wxWidgets handles Unicode paths (like those with Swedish characters) automatically.
		wxString path = fileDialog.GetPath();

		// Safely convert the string to the encoding expected by your simulator.
		// Using mb_str(wxConvUTF8) is the standard way in 3.2 to get a 'const char*' 
		// that is compatible with most C++ logic while remaining memory-safe.
		pApp->m_Simulator.w_SaveGame(path.mb_str(wxConvUTF8));
	}
}
/*---------------------------------------------------------------------------*/





