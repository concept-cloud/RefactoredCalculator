#pragma once
#include "App.h"
#include <wx/wx.h>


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
    bool lastBtnEquals = false;

	std::vector<std::pair<int, const wxString>> ButtonInfo =
	{
    {ID_BUTTON_BASE + 23, " SIN "},
    {ID_BUTTON_BASE + 22, " COS "},
    {ID_BUTTON_BASE + 21, " TAN "},
    {ID_BUTTON_BASE + 24, " ( "},
    {ID_BUTTON_BASE + 25, " ) "},

    {ID_BUTTON_BASE + 7, "7"},
    {ID_BUTTON_BASE + 8, "8"},
    {ID_BUTTON_BASE + 9, "9"},
    {ID_BUTTON_BASE + 18, "DEL"},
    {ID_BUTTON_BASE + 19, "AC"},

    {ID_BUTTON_BASE + 4, "4"},
    {ID_BUTTON_BASE + 5, "5"},
    {ID_BUTTON_BASE + 6, "6"},
    {ID_BUTTON_BASE + 15, " * "},
    {ID_BUTTON_BASE + 14, " / "},

    {ID_BUTTON_BASE + 1, "1"},
    {ID_BUTTON_BASE + 2, "2"},
    {ID_BUTTON_BASE + 3, "3"},
    {ID_BUTTON_BASE + 12, " + "},
    {ID_BUTTON_BASE + 13, " - "},

    {ID_BUTTON_BASE + 0, "0"},
    {ID_BUTTON_BASE + 10, "."},
    {ID_BUTTON_BASE + 11, "( - )"},
    {ID_BUTTON_BASE + 20, "="},
    {ID_BUTTON_BASE + 17, " % "}

	};


	//Command Events

	void OnGenericButton(wxCommandEvent& event);
	void OnExit(wxCommandEvent& event);             
	void OnAbout(wxCommandEvent& event);             
	void OnAdvancedFeatures(wxCommandEvent& event);  
	void OnResize(wxSizeEvent& event);
    void OnCharBlock(wxKeyEvent& event);
    void FontExpand();
    
};

