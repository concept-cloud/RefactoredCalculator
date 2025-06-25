
#include "MainWindow.h"
#include "ButtonFactory.h"
#include "CalculatorProcessor.h"

//Merge with Dev added in PalculatorPrprocessor and ButtonFactor branches
wxBEGIN_EVENT_TABLE(MainWindow, wxFrame)

EVT_MENU(wxID_EXIT, MainWindow::OnExit)
EVT_MENU(wxID_ABOUT, MainWindow::OnAbout)
EVT_SIZE(MainWindow::OnResize) 

wxEND_EVENT_TABLE()

enum TrigFunk { SIN = 0, COS = 1, TAN = 2 };


MainWindow::MainWindow() : wxFrame(nullptr, wxID_ANY, "Calculator")
{
    Bind(wxEVT_BUTTON, &MainWindow::OnGenericButton, this, ID_BUTTON_BASE, ID_BUTTON_LAST);

    wxPanel* text = new wxPanel(this, wxID_ANY);
    Output = new wxTextCtrl(text, wxID_ANY, "", wxDefaultPosition, wxDefaultSize, wxBORDER_NONE);
    Output->Bind(wxEVT_CHAR, &MainWindow::OnCharBlock, this);
    wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);
    wxPanel* Numbers = new wxPanel(this, wxID_ANY);
    
    
    wxBoxSizer* textSizer = new wxBoxSizer(wxVERTICAL);
    textSizer->Add(Output, 1, wxEXPAND | wxALL, 5);
    text->SetSizer(textSizer);

    wxGridSizer* numGrid = new wxGridSizer(5, 5, 2, 2);
    for (const auto& [id, label] : ButtonInfo)
    {
        numGrid->Add(ButtonFactory::CreateAddButton(Numbers, id,label),  1, wxEXPAND | wxALL, 5);
    }

 
    Numbers->SetSizer(numGrid);
    mainSizer->Add(text, 1, wxEXPAND | wxALL, 5); 

    mainSizer->Add(Numbers, 3, wxEXPAND | wxALL, 5);

    SetSizer(mainSizer);
    SetMinSize(wxSize(400, 450)); 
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
    int id = event.GetId();
    wxString current = Output->GetValue();

    if (current == "Error: mismatched parentheses" || current == "Error" || current == "Error - divide by zero" ||  current == "Error - modulo by zero")
    {
        Output->Clear();
    }

    if (id == ID_BUTTON_BASE + 21 || id == ID_BUTTON_BASE + 22 || id == ID_BUTTON_BASE + 23)
    {
        if (lastBtnEquals)
        {
            Output->Clear();
            lastBtnEquals = false;
        }
        if (id == ID_BUTTON_BASE + 23)  // SIN
        {
            Output->AppendText("SIN (  )");
            Output->SetInsertionPoint(Output->GetInsertionPoint() - 2);
            return;
        }
        else if (id == ID_BUTTON_BASE + 22)  // COS
        {
            Output->AppendText("COS (  )");
            Output->SetInsertionPoint(Output->GetInsertionPoint() - 2);
            return;
        }
        else if (id == ID_BUTTON_BASE + 21)  // TAN
        {
            Output->AppendText("TAN (  )");
            Output->SetInsertionPoint(Output->GetInsertionPoint() - 2); 
            return;
        }
    }



    if (id == ID_BUTTON_BASE + 20)  // "=" button
    {
        CalculatorProcessor& Calc = CalculatorProcessor::GetInstance();
        wxString result = Calc.Calculate(Output->GetValue());
        Output->SetValue(result);
        Output->SetInsertionPointEnd(); // ensure im at the end of the text so i can keep using operators
        lastBtnEquals = true;
        return;
    }

    if (id == ID_BUTTON_BASE + 18)  // "del" button
    {
       
        if (!current.IsEmpty())
        {
            current.RemoveLast();
            Output->SetValue(current);
            Output->SetInsertionPointEnd();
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
        if (lastBtnEquals)
        {
            Output->Clear();
            lastBtnEquals = false;
        }
        Output->AppendText('-');
        return;
    }

    wxButton* btn = dynamic_cast<wxButton*>(event.GetEventObject());
    if (btn && Output)
    {
        wxString label = btn->GetLabel();
        
    
        if (lastBtnEquals) //let me keep using operators on my answers but clear if its a new number.
        {
            if (label.IsNumber() || label == ".")
            {
                Output->Clear();
            }
        }
        long insertionPoint = Output->GetInsertionPoint();
        wxString currentText = Output->GetValue();
        currentText.insert(insertionPoint, label);
        Output->SetValue(currentText);
        Output->SetInsertionPoint(insertionPoint + label.length());

        lastBtnEquals = false;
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
    event.Skip(); // allows the expand all functions to work (default behaviors)
    FontExpand(); 

}


void MainWindow::OnCharBlock(wxKeyEvent& event)
{
}

void MainWindow::FontExpand() //set the font of the buttons and the text window
{
    {
        wxSize size = GetClientSize();
        int width = size.GetWidth();
        int height = size.GetHeight();


        int fontSize = std::max(10, std::min(24, std::min(width, height) / 25));

        wxFont font(fontSize, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL); 

        if (Output)
            Output->SetFont(font);

        wxWindowList& children = GetChildren();
        for (wxWindowList::iterator it = children.begin(); it != children.end(); ++it)
        {
            wxWindow* child = *it;

            wxWindowList& subChildren = child->GetChildren();
            for (wxWindowList::iterator subIt = subChildren.begin(); subIt != subChildren.end(); ++subIt)
            {
                wxWindow* w = *subIt;
                wxButton* btn = dynamic_cast<wxButton*>(w);
                if (btn)
                    btn->SetFont(font);
            }
        }

        Layout(); 
    }
}
