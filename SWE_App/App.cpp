
#include "App.h"

wxIMPLEMENT_APP(App);

bool App::OnInit()
{
	MainWindow* mainwindow = new MainWindow();
	mainwindow->Show(true);
	return true;
}

