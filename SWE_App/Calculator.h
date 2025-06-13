#pragma once
#include <vector>
#include <wx/string.h>
#include <wx/wx.h>

enum class myTokenType {Number, Operator, Function};

struct Token {
	myTokenType type;
	wxString value;
};

class Calculator
{
public:
	wxString Calculate(const wxString& input);
};

