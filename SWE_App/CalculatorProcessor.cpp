#include "CalculatorProcessor.h"
#include <wx/tokenzr.h>
#include <stack>
#include <cmath>


CalculatorProcessor& CalculatorProcessor::GetInstance()
{
    static CalculatorProcessor instance;
    return instance;
}

int CalculatorProcessor::GetPrecedence(const wxString& op)
{
    if (op == "+" || op == "-") return 1;
    if (op == "*" || op == "/" || op == "%") return 2;
    if (op == "SIN" || op == "COS" || op == "TAN") return 3;
    return 0;
}

bool CalculatorProcessor::IsOperator(const wxString& token)
{
    return token == "+" || token == "-" || token == "*" || token == "/" || token == "%";
}

bool CalculatorProcessor::IsFunction(const wxString& token)
{
    return token == "SIN" || token == "COS" || token == "TAN";
}

wxString CalculatorProcessor::CleanInput(wxString input)
{
    input.Trim(true);
    input.Trim(false);

    wxString cleaned;
    wxStringTokenizer tokenizer(input, " ", wxTOKEN_DEFAULT);

    while (tokenizer.HasMoreTokens())
    {
        wxString token = tokenizer.GetNextToken();
        cleaned += token + " ";
    }
    cleaned.Trim(true);

    return cleaned;
}

wxString CalculatorProcessor::Calculate(const wxString& input)
{
    std::vector<wxString> tokens;
    wxString cleaned = CleanInput(input);
    wxStringTokenizer tokenizer(cleaned, " ");
    wxString prev;

    while (tokenizer.HasMoreTokens())
    {
        wxString token = tokenizer.GetNextToken();

        if (token == "-" && (prev.IsEmpty() || prev == "(" || IsOperator(prev) || IsFunction(prev)))
        {
            if (tokenizer.HasMoreTokens()) {
                wxString next = tokenizer.GetNextToken();
                tokens.push_back("-" + next);
                prev = next;
                continue;
            }
        }

        tokens.push_back(token);
        prev = token;
    }

    std::vector<wxString> outputNum; 
    std::stack<wxString> opStack;

    for (const wxString& token : tokens)
    {
        if (wxIsdigit(token[0]) || token.Contains(".") || (token[0] == '-' && token.Length() > 1 && wxIsdigit(token[1])))
        {
            outputNum.push_back(token);
        }
        else if (IsFunction(token))
        {
            opStack.push(token);
        }
        else if (token == "(")
        {
            opStack.push(token);
        }
        else if (token == ")")
        {
            bool foundParen = false;

            while (!opStack.empty())
            {
                if (opStack.top() == "(")
                {
                    opStack.pop();
                    foundParen = true;
                    break;
                }

                outputNum.push_back(opStack.top());
                opStack.pop();
            }

            if (!foundParen)
                return "Error: mismatched parentheses";

            if (!opStack.empty() && IsFunction(opStack.top()))
            {
                outputNum.push_back(opStack.top());
                opStack.pop();
            }
        }
        else if (IsOperator(token))
        {
            while (!opStack.empty() && GetPrecedence(opStack.top()) >= GetPrecedence(token))
            {
                outputNum.push_back(opStack.top());
                opStack.pop();
            }
            opStack.push(token);
        }
    }

    while (!opStack.empty())
    {
        outputNum.push_back(opStack.top());
        opStack.pop();
    }

    std::stack<double> eval;
    for (const auto& token : outputNum)
    {
        if (wxIsdigit(token[0]) || token.Contains(".") || (token[0] == '-' && token.Length() > 1 && wxIsdigit(token[1])))
        {
            double val;
            token.ToDouble(&val);
            eval.push(val);
        }
        else if (IsFunction(token))
        {
            if (eval.empty()) return "Error";
            double arg = eval.top(); eval.pop();
            double result = 0.0;

            if (token == "SIN") result = sin(arg);
            else if (token == "COS") result = cos(arg);
            else if (token == "TAN")
            {
                if (fmod(fabs(arg), M_PI) == (M_PI / 2)) return "Error";
                result = tan(arg);
            }

            eval.push(result);
        }
        else if (IsOperator(token))
        {
            if (eval.size() < 2) return "Error";
            double b = eval.top(); eval.pop();
            double a = eval.top(); eval.pop();
            double result = 0;

            if (token == "+") result = a + b;
            else if (token == "-") result = a - b;
            else if (token == "*") result = a * b;
            else if (token == "/")
            {
                if (b == 0) return "Error - divide by zero";
                result = a / b;
            }
            else if (token == "%")
            {
                if (b == 0) return "Error - modulo by zero";
                result = fmod(a, b);
            }

            eval.push(result);
        }
    }

    if (eval.size() != 1) return "Error";
    double finalResult = eval.top();
    return wxString::Format("%.10g", finalResult);
}