#pragma once
#include <wx/wx.h>
#include <vector>

class CalculatorProcessor
{
public:
    static CalculatorProcessor& GetInstance();
    wxString Calculate(const wxString& input);

private:
    CalculatorProcessor() = default;
    CalculatorProcessor(const CalculatorProcessor&) = delete;
    CalculatorProcessor& operator=(const CalculatorProcessor&) = delete;

    wxString CleanInput(wxString input);
    int GetPrecedence(const wxString& op);
    bool IsOperator(const wxString& token);
    bool IsFunction(const wxString& token);
};