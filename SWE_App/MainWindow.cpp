#include "MainWindow.h"
#include <wx/filedlg.h>

wxBEGIN_EVENT_TABLE(MainWindow, wxFrame)



wxEND_EVENT_TABLE()

enum TrigFunk { SIN = 0, COS = 1, TAN = 2 };

MainWindow::MainWindow() : wxFrame(nullptr, wxID_ANY, "Calculator")
{
    
    wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);
    wxPanel* STCPanel = new wxPanel(this, wxID_ANY);
    wxPanel* Numbers = new wxPanel(this, wxID_ANY);
    wxPanel* text = new wxPanel(this, wxID_ANY); 
    wxTextCtrl* Output = new wxTextCtrl(text,wxID_ANY | wxEXPAND | wxALL); 
    wxBoxSizer* textSizer = new wxBoxSizer(wxVERTICAL);
    textSizer->Add(Output, 1, wxEXPAND | wxALL, 5);
    text->SetSizer(textSizer);

    wxGridSizer* STCGrid = new wxGridSizer(1, 3, 2, 2);
    wxButton* TrigSin = new wxButton(STCPanel, wxID_ANY, "SIN");
    wxButton* TrigCos = new wxButton(STCPanel, wxID_ANY, "COS");
    wxButton* TrigTan = new wxButton(STCPanel, wxID_ANY, "TAN");
    STCGrid->Add(TrigSin, 0, wxEXPAND | wxALL, 5);
    STCGrid->Add(TrigCos, 0, wxEXPAND | wxALL, 5);
    STCGrid->Add(TrigTan, 0, wxEXPAND | wxALL, 5);

    
    STCPanel->SetSizer(STCGrid);

    wxGridSizer* numGrid = new wxGridSizer(4, 5, 2, 2);
    wxButton* button0 = new wxButton(Numbers, wxID_ANY, "0");
    wxButton* button1 = new wxButton(Numbers, wxID_ANY, "1");
    wxButton* button2 = new wxButton(Numbers, wxID_ANY, "2"); 
    wxButton* button3 = new wxButton(Numbers, wxID_ANY, "3"); 
    wxButton* button4 = new wxButton(Numbers, wxID_ANY, "4"); 
    wxButton* button5 = new wxButton(Numbers, wxID_ANY, "5"); 
    wxButton* button6 = new wxButton(Numbers, wxID_ANY, "6"); 
    wxButton* button7 = new wxButton(Numbers, wxID_ANY, "7"); 
    wxButton* button8 = new wxButton(Numbers, wxID_ANY, "8"); 
    wxButton* button9 = new wxButton(Numbers, wxID_ANY, "9"); 
    wxButton* buttondot = new wxButton(Numbers, wxID_ANY, "."); 
    wxButton* buttonneg = new wxButton(Numbers, wxID_ANY, "( - )"); 
    wxButton* buttonplus = new wxButton(Numbers, wxID_ANY, "+"); 
    wxButton* buttonminus = new wxButton(Numbers, wxID_ANY, "-");
    wxButton* buttondivide = new wxButton(Numbers, wxID_ANY, "/"); 
    wxButton* buttonmultiply = new wxButton(Numbers, wxID_ANY, "*"); 
    wxButton* buttonpercent = new wxButton(Numbers, wxID_ANY, "%"); 
    wxButton* buttondel = new wxButton(Numbers, wxID_ANY, "DEL"); 
    wxButton* buttonclear = new wxButton(Numbers, wxID_ANY, "AC"); 
    wxButton* buttonsum = new wxButton(Numbers, wxID_ANY, "="); 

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
    numGrid->Add(buttonplus, 0, wxEXPAND | wxALL, 5);
    numGrid->Add(buttonminus, 0, wxEXPAND | wxALL, 5);

    //line 3
    numGrid->Add(button1, 0, wxEXPAND | wxALL, 5);
    numGrid->Add(button2, 0, wxEXPAND | wxALL, 5);
    numGrid->Add(button3, 0, wxEXPAND | wxALL, 5);
    numGrid->Add(buttonmultiply, 0, wxEXPAND | wxALL, 5); 
    numGrid->Add(buttondivide, 0, wxEXPAND | wxALL, 5); 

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
    SetMinSize(wxSize(400, 600)); 
    SetSize(400, 600);
    Layout();
    wxMenu * menuFile = new wxMenu;
    menuFile->Append(1,"&Advanced Features...\tCtrl-H",
        "Check out our advanced features");
    menuFile->AppendSeparator();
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
    //need change to commit

}
