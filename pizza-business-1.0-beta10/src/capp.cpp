#include "capp.h"
#include "mainframe.h"
/*---------------------------------------------------------------------------*/
// Use the modern macro (no semicolon needed, but harmless if present)
wxIMPLEMENT_APP(CApplication);

bool CApplication::OnInit()
{
    if (!wxApp::OnInit())
        return false;

    if (!m_Simulator.Initialize())
        return false;

    // Use hardcoded pixels for now if FromDIP is missing
    wxSize initialSize = wxSize(800, 600);

    CMainFrame *frame = new CMainFrame("Pizza Business", wxPoint(50, 50), initialSize);

    // Crucial: Set the size again explicitly if it's coming up tiny
    frame->SetClientSize(initialSize);
    frame->Centre();

    // In 3.2, it's cleaner to Show() here rather than inside the constructor
    frame->Show(true);
    SetTopWindow(frame);

    return true;
}
/*---------------------------------------------------------------------------*/





