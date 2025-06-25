#pragma once

#include <wx/wx.h>

class ButtonFactory
{
public:
	static wxButton* CreateAddButton(wxWindow* parentPanel, int ID, const wxString& lable);


};

