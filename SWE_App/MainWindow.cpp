
#include "MainWindow.h"

//merge with dev
//merge with main



wxBEGIN_EVENT_TABLE(MainWindow, wxFrame)
EVT_BUTTON(ID_BUTTON_BASE + 0, MainWindow::OnGenericButton)
EVT_BUTTON(ID_BUTTON_BASE + 1, MainWindow::OnGenericButton)
EVT_BUTTON(ID_BUTTON_BASE + 2, MainWindow::OnGenericButton)
EVT_BUTTON(ID_BUTTON_BASE + 3, MainWindow::OnGenericButton)
EVT_BUTTON(ID_BUTTON_BASE + 4, MainWindow::OnGenericButton)
EVT_BUTTON(ID_BUTTON_BASE + 5, MainWindow::OnGenericButton)
EVT_BUTTON(ID_BUTTON_BASE + 6, MainWindow::OnGenericButton)
EVT_BUTTON(ID_BUTTON_BASE + 7, MainWindow::OnGenericButton)
EVT_BUTTON(ID_BUTTON_BASE + 8, MainWindow::OnGenericButton)
EVT_BUTTON(ID_BUTTON_BASE + 9, MainWindow::OnGenericButton)
EVT_BUTTON(ID_BUTTON_BASE + 10, MainWindow::OnGenericButton)
EVT_BUTTON(ID_BUTTON_BASE + 11, MainWindow::OnGenericButton)
EVT_BUTTON(ID_BUTTON_BASE + 12, MainWindow::OnGenericButton)
EVT_BUTTON(ID_BUTTON_BASE + 13, MainWindow::OnGenericButton)
EVT_BUTTON(ID_BUTTON_BASE + 14, MainWindow::OnGenericButton)
EVT_BUTTON(ID_BUTTON_BASE + 15, MainWindow::OnGenericButton)
EVT_BUTTON(ID_BUTTON_BASE + 16, MainWindow::OnGenericButton)
EVT_BUTTON(ID_BUTTON_BASE + 17, MainWindow::OnGenericButton)
EVT_BUTTON(ID_BUTTON_BASE + 18, MainWindow::OnGenericButton)
EVT_BUTTON(ID_BUTTON_BASE + 19, MainWindow::OnGenericButton)
EVT_BUTTON(ID_BUTTON_BASE + 20, MainWindow::OnGenericButton)
EVT_BUTTON(ID_BUTTON_BASE + 21, MainWindow::OnGenericButton)
EVT_BUTTON(ID_BUTTON_BASE + 22, MainWindow::OnGenericButton)
EVT_BUTTON(ID_BUTTON_BASE + 23, MainWindow::OnGenericButton)
EVT_MENU(wxID_EXIT, MainWindow::OnExit)
EVT_MENU(wxID_ABOUT, MainWindow::OnAbout)
EVT_SIZE(MainWindow::OnResize) 

wxEND_EVENT_TABLE()

//enum TrigFunk { SIN = 0, COS = 1, TAN = 2 };


MainWindow::MainWindow() : wxFrame(nullptr, wxID_ANY, "Calculator")
{
    wxPanel* text = new wxPanel(this, wxID_ANY);
    Output = new wxTextCtrl(text, wxID_ANY, "", wxDefaultPosition, wxDefaultSize, wxTE_READONLY | wxBORDER_NONE);
    wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);
    wxPanel* STCPanel = new wxPanel(this, wxID_ANY);
    wxPanel* Numbers = new wxPanel(this, wxID_ANY);
    
    
    wxBoxSizer* textSizer = new wxBoxSizer(wxVERTICAL);
    textSizer->Add(Output, 1, wxEXPAND | wxALL, 5);
    text->SetSizer(textSizer);

    wxGridSizer* STCGrid = new wxGridSizer(1, 3, 2, 2);
    wxButton* TrigSin = new wxButton(STCPanel, ID_BUTTON_BASE + 23, "SIN ");
    wxButton* TrigCos = new wxButton(STCPanel, ID_BUTTON_BASE + 22, "COS ");
    wxButton* TrigTan = new wxButton(STCPanel, ID_BUTTON_BASE + 21, "TAN ");
    STCGrid->Add(TrigSin, 0, wxEXPAND | wxALL, 5);
    STCGrid->Add(TrigCos, 0, wxEXPAND | wxALL, 5);
    STCGrid->Add(TrigTan, 0, wxEXPAND | wxALL, 5);

    
    STCPanel->SetSizer(STCGrid);

    wxGridSizer* numGrid = new wxGridSizer(4, 5, 2, 2);
    wxButton* button0 = new wxButton(Numbers, ID_BUTTON_BASE + 0, "0");
    wxButton* button1 = new wxButton(Numbers, ID_BUTTON_BASE + 1, "1");
    wxButton* button2 = new wxButton(Numbers, ID_BUTTON_BASE + 2, "2");
    wxButton* button3 = new wxButton(Numbers, ID_BUTTON_BASE + 3, "3");
    wxButton* button4 = new wxButton(Numbers, ID_BUTTON_BASE + 4, "4");
    wxButton* button5 = new wxButton(Numbers, ID_BUTTON_BASE + 5, "5");
    wxButton* button6 = new wxButton(Numbers, ID_BUTTON_BASE + 6, "6");
    wxButton* button7 = new wxButton(Numbers, ID_BUTTON_BASE + 7, "7");
    wxButton* button8 = new wxButton(Numbers, ID_BUTTON_BASE + 8, "8");
    wxButton* button9 = new wxButton(Numbers, ID_BUTTON_BASE + 9, "9");
    wxButton* buttondot = new wxButton(Numbers, ID_BUTTON_BASE + 10, ".");
    wxButton* buttonneg = new wxButton(Numbers, ID_BUTTON_BASE + 11, "( - )");
    wxButton* buttonplus = new wxButton(Numbers, ID_BUTTON_BASE + 12, " + ");
    wxButton* buttonminus = new wxButton(Numbers, ID_BUTTON_BASE + 13, " - ");
    wxButton* buttondivide = new wxButton(Numbers, ID_BUTTON_BASE + 14, " / ");
    wxButton* buttonmultiply = new wxButton(Numbers, ID_BUTTON_BASE + 15, " * ");
    wxButton* buttonpercent = new wxButton(Numbers, ID_BUTTON_BASE + 17, " % ");
    wxButton* buttondel = new wxButton(Numbers, ID_BUTTON_BASE + 18, "DEL");
    wxButton* buttonclear = new wxButton(Numbers, ID_BUTTON_BASE + 19, "AC");
    wxButton* buttonsum = new wxButton(Numbers, ID_BUTTON_BASE + 20, "=");

    //line 1
    numGrid->Add(button7, 0, wxEXPAND | wxALL, 5);
    numGrid->Add(button8, 0, wxEXPAND | wxALL, 5);
    numGrid->Add(button9, 0, wxEXPAND | wxALL, 5);
    numGrid->Add(buttondel, 0, wxEXPAND | wxALL, 5);
    numGrid->Add(buttonclear, 0, wxEXPAND | wxALL, 5);

    //line 2
    numGrid->Add(button4, 0, wxEXPAND | wxALL, 5);
    numGrid->Add(button5, 0, wxEXPAND | wxALL, 5);
    numGrid->Add(button6, 0, wxEXPAND | wxALL, 5); 
    numGrid->Add(buttonmultiply, 0, wxEXPAND | wxALL, 5);
    numGrid->Add(buttondivide, 0, wxEXPAND | wxALL, 5);
  

    //line 3
    numGrid->Add(button1, 0, wxEXPAND | wxALL, 5);
    numGrid->Add(button2, 0, wxEXPAND | wxALL, 5);
    numGrid->Add(button3, 0, wxEXPAND | wxALL, 5);
    numGrid->Add(buttonplus, 0, wxEXPAND | wxALL, 5);
    numGrid->Add(buttonminus, 0, wxEXPAND | wxALL, 5);

    //line 4
    numGrid->Add(button0, 0, wxEXPAND | wxALL, 5);
    numGrid->Add(buttondot, 0, wxEXPAND | wxALL, 5);
    numGrid->Add(buttonneg, 0, wxEXPAND | wxALL, 5);
    numGrid->Add(buttonsum, 0, wxEXPAND | wxALL, 5);
    numGrid->Add(buttonpercent, 0, wxEXPAND | wxALL, 5);

    Numbers->SetMinSize(wxSize(400, 200));
    Numbers->SetSizer(numGrid);
    mainSizer->Add(text, wxSizerFlags(1).Expand().Border(wxLEFT | wxRIGHT)); 
    mainSizer->Add(STCPanel, wxSizerFlags(1).Expand().Border(wxLEFT | wxRIGHT));
    mainSizer->Add(Numbers, wxSizerFlags(1).Expand().Border(wxLEFT | wxRIGHT | wxBOTTOM));

    SetSizer(mainSizer);
    SetMinSize(wxSize(400, 400)); 
    SetSize(400, 400);
    Layout();
    wxMenu * menuFile = new wxMenu;
    menuFile->Append(wxID_EXIT);

    wxMenu* menuHelp = new wxMenu;
    menuHelp->Append(wxID_ABOUT);

    wxMenuBar* menuBar = new wxMenuBar;
    menuBar->Append(menuFile, "&File");
    menuBar->Append(menuHelp, "&Help");

    SetMenuBar(menuBar);
    
    
    CreateStatusBar();
    SetStatusText("Welcome to Greg Hudler's basic Calculator");
}

MainWindow::~MainWindow()
{
    
}

void MainWindow::OnGenericButton(wxCommandEvent& event)
{
    Calculator Calc;
    int id = event.GetId();
    wxString current = Output->GetValue();
    if (current == "Undefined - Cant Divide by 0" || current == "Error with % by 0" || current == "Invalid Number" || current == "Invalid Trig")
    {
        Output->Clear();
    }

    if (id == ID_BUTTON_BASE + 21 || id == ID_BUTTON_BASE + 22 || id == ID_BUTTON_BASE + 23)
    {
        Output->Clear();
    }

    if (id == ID_BUTTON_BASE + 20)  // "=" button
    {
            wxString result = Calc.Calculate(Output->GetValue());
            Output->SetValue(result);
        return;
    }

    if (id == ID_BUTTON_BASE + 18)  // "del" button
    {
       
        if (!current.IsEmpty())
        {
            current.RemoveLast();
            Output->SetValue(current);
        }
        return;
    }
    if (id == ID_BUTTON_BASE + 19)  // "AC" button
    {
        wxString current = Output->GetValue();
        if (!current.IsEmpty())
        {
            current.clear(); 
            Output->SetValue(current);
        }
        return;
    }
    if (id == ID_BUTTON_BASE + 11)  // "Neg" button
    {
        Output->AppendText('-');
        return;
    }

    wxButton* btn = dynamic_cast<wxButton*>(event.GetEventObject());
    if (btn && Output)
    {
        Output->AppendText(btn->GetLabel());
    }
}

void MainWindow::OnExit(wxCommandEvent& event)
{
    Close(true);  // Close the frame
}

void MainWindow::OnAbout(wxCommandEvent& event)
{
    wxMessageBox("This calculator was created\nGreg Hudler\nThis is a College Lab Assignment currently on Version 1.0.0\n\nCreated with wxWidgets in C++ on Visual Stuidio 2022",
        "About", wxOK | wxICON_INFORMATION, this);
}

void MainWindow::OnAdvancedFeatures(wxCommandEvent& event)
{
    wxMessageBox("Advanced features are coming soon!",
        "Advanced Features", wxOK | wxICON_INFORMATION, this);
}

void MainWindow::OnResize(wxSizeEvent& event)
{

}