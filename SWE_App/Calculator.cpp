#define _CRT_SECURE_NO_WARNINGS 
#pragma once
#include "Calculator.h"
#include <stack>
#include <stdexcept>
#include <wx/tokenzr.h>
#include <cmath>
#define DEG_TO_RAD(x) ((x) * M_PI / 180.0)


wxString Calculator::Calculate(const wxString& input)
{
    std::vector<Token> tokens;
    wxStringTokenizer tokenizer(input, " ");
    while (tokenizer.HasMoreTokens()) {
        wxString token = tokenizer.GetNextToken();

        if (wxIsdigit(token[0]) || token[0] == '-' || token.Contains('.'))
            tokens.push_back({ myTokenType::Number, token });
        else
            tokens.push_back({ myTokenType::Operator, token });
    }

    if (tokens.empty()) return "0";

    double result;
    bool hasResult = false;
    for (size_t i = 0; i < tokens.size(); ++i)
    {
        if (tokens[i].type == myTokenType::Operator)
        {
            wxString op = tokens[i].value;

            if (op == "SIN" || op == "COS" || op == "TAN")
            {
                if (i + 1 >= tokens.size() || tokens[i + 1].type != myTokenType::Number)
                    return "Invalid Trig";

                double trigDegree;
                if (!tokens[i + 1].value.ToDouble(&trigDegree))
                    return "Invalid Number";

                double trigRad = DEG_TO_RAD(trigDegree);
                double trigResult = 0.0;

                if (op == "SIN") trigResult = sin(trigRad);
                else if (op == "COS") trigResult = cos(trigRad);
                else if (op == "TAN")
                {
                    if (fmod(fabs(trigDegree), 180.0) == 90.0)
                        return "Undefined - tan";
                    trigResult = tan(trigRad);
                }
                if (!hasResult) {
                    result = trigResult;
                    hasResult = true;
                }
                else
                {
                    result = trigResult;
                }
                ++i;
            }

            else if (!tokens[0].value.ToDouble(&result))
            {
                return "Invalid Number";
            }

            for (size_t i = 1; i < tokens.size(); i += 2)
            {
                if (i + 1 >= tokens.size()) break;

                wxString op = tokens[i].value;



                double nextValue;
                if (!tokens[i + 1].value.ToDouble(&nextValue))
                {
                    return "Invalid Number";
                }


                if (op == "+") result += nextValue;
                else if (op == "-") result -= nextValue;
                else if (op == "*") result *= nextValue;
                else if (op == "/")
                {
                    if (nextValue == 0)
                        return "Undefined - Cant Divide by 0";
                    result /= nextValue;
                }
                else if (op == "%")
                {
                    if (nextValue == 0)
                        return "Error with % by 0";
                    result = fmod(result, nextValue);
                }
            }
           
        }
        else if (tokens[i].type == myTokenType::Number && !hasResult)
        {
            if (!tokens[i].value.ToDouble(&result))
                return "Invalid Number";
            hasResult = true;
        }
  
    }

    return wxString::Format("%.10g", result);
}