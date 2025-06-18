
#include "MainWindow.h"
#include "ButtonFactory.h"

//merged button factory

wxBEGIN_EVENT_TABLE(MainWindow, wxFrame)

EVT_MENU(wxID_EXIT, MainWindow::OnExit)
EVT_MENU(wxID_ABOUT, MainWindow::OnAbout)
EVT_SIZE(MainWindow::OnResize) 

wxEND_EVENT_TABLE()



MainWindow::MainWindow() : wxFrame(nullptr, wxID_ANY, "Calculator")
{
    Bind(wxEVT_BUTTON, &MainWindow::OnGenericButton, this, ID_BUTTON_BASE, ID_BUTTON_LAST);

    wxPanel* text = new wxPanel(this, wxID_ANY);
    Output = new wxTextCtrl(text, wxID_ANY, "", wxDefaultPosition, wxDefaultSize, wxTE_READONLY | wxBORDER_NONE);
    wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);
    wxPanel* STCPanel = new wxPanel(this, wxID_ANY);
    wxPanel* Numbers = new wxPanel(this, wxID_ANY);
    
    
    wxBoxSizer* textSizer = new wxBoxSizer(wxVERTICAL);
    textSizer->Add(Output, 1, wxEXPAND | wxALL, 5);
    text->SetSizer(textSizer);

    wxGridSizer* STCGrid = new wxGridSizer(1, 3, 2, 2);
    for (const auto& [id, lable] : TrigButtonInfo)
    {
        STCGrid->Add(ButtonFactory::CreateAddButton(STCPanel, id, lable), 0, wxEXPAND | wxALL, 5);
    }

    STCPanel->SetSizer(STCGrid);

    wxGridSizer* numGrid = new wxGridSizer(4, 5, 2, 2);
    for (const auto& [id, label] : ButtonInfo)
    {
        numGrid->Add(ButtonFactory::CreateAddButton(Numbers, id,label),  0, wxEXPAND | wxALL, 5);
    }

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
    wxMessageBox("This calculator was created by\nGreg Hudler\nThis is a College Lab Assignment currently on Version 1.0.0\n\nCreated with wxWidgets in C++ on Visual Stuidio 2022",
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