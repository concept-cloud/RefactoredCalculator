#include "ButtonFactory.h"

wxButton* ButtonFactory::CreateAddButton(wxWindow* parentPanel, int ID, const wxString& lable)
{
    wxButton* button = new wxButton(parentPanel, ID, lable);



    return button;
}
