#include "app.h"
#include "mainFrame.h"
#include <wx/wx.h>


wxIMPLEMENT_APP(App);

bool App::OnInit()
{
	mainFrame *mainframe = new mainFrame("DM Tool");
    mainframe->SetClientSize(800, 600);
    mainframe->Center();
    mainframe->Show();
    return true;
}

