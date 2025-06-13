#pragma once
#include "App.h"
#include <wx/wx.h>
#include "Calculator.h"


enum {
	ID_BUTTON_BASE = 1000, ID_BUTTON_LAST = 1025
};


class MainWindow : public wxFrame
{
public:
	MainWindow();
	~MainWindow();
	wxDECLARE_EVENT_TABLE();

private:
	wxTextCtrl* Output;

	//Command Events

	void OnGenericButton(wxCommandEvent& event);
	void OnExit(wxCommandEvent& event);             
	void OnAbout(wxCommandEvent& event);             
	void OnAdvancedFeatures(wxCommandEvent& event);  
	void OnResize(wxSizeEvent& event);
};

