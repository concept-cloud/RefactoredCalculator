#include "pch.h"
#include "CppUnitTest.h"
#include "../SWE_App/ButtonFactory.h"
#include "../SWE_App/ButtonFactory.cpp"
#include <wx/wx.h>
//merge with dev from ustesting

namespace Microsoft::VisualStudio::CppUnitTestFramework {
    template<> inline std::wstring ToString<wxString>(const wxString& v) { return v.ToStdWstring(); }
} // having issues with wxString converting to c_str and upon research this was suggeted to make all unit tests easier.

class TestApp : public wxApp  //Needed to create an wxWidgets app instance to run on. im sure i could have linked it somehow but upon research and time constraints this was the fastest way to get it to work.
{
public:
    bool OnInit() override { return true; }
};
wxIMPLEMENT_APP_NO_MAIN(TestApp);

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace ButtonFactoryTest
{
    TEST_CLASS(ButtonFactoryTest)
    {
    public:
        static wxInitializer* StaticInit;
        

        TEST_CLASS_INITIALIZE(CreateInstance)
        {
            StaticInit = new wxInitializer();
            
        }

        TEST_CLASS_CLEANUP(RemoveInstance)
        {
            delete StaticInit;
            StaticInit = nullptr;
        }

        TEST_METHOD(SanityCheck)
        {
            Assert::AreEqual(true, true);
        }

        TEST_METHOD(ButtonisValidNotnullptr)
        {
            wxString Lable = "Lable";
            int staticID = 666;
            wxFrame* parent = new wxFrame(nullptr, wxID_ANY, wxEmptyString);
            wxButton* btn = ButtonFactory::CreateAddButton(parent, staticID, Lable);
            Assert::IsNotNull(btn);
            delete btn;
            delete parent;
        }

        TEST_METHOD(IsLableCorrect)
        {
            wxString Lable = "Lable";
            int staticID = 666;
            wxFrame* parent = new wxFrame(nullptr, wxID_ANY, wxEmptyString);
            wxButton* btn = ButtonFactory::CreateAddButton(parent, staticID, Lable);
            Assert::AreEqual(Lable, btn->GetLabel());
            delete btn;
            delete parent;
        }

        TEST_METHOD(isIdCorrect)
        {
            wxString Lable = "Lable";
            int staticID = 666;
            wxFrame* parent = new wxFrame(nullptr, wxID_ANY, wxEmptyString);
            wxButton* btn = ButtonFactory::CreateAddButton(parent, staticID, Lable);
            Assert::AreEqual(staticID, btn->GetId());
            delete btn;
            delete parent;
        }

        TEST_METHOD(IsParentSetCorrect)
        {
            wxString Lable = "Lable";
            int staticID = 666;
            wxFrame* parent = new wxFrame(nullptr, wxID_ANY, wxEmptyString);
            wxButton* btn = ButtonFactory::CreateAddButton(parent, staticID, Lable);
            Assert::IsTrue(btn->GetParent() == parent);
            delete btn;
            delete parent;
        }

        TEST_METHOD(IsTheButtonEnabled)
        {
            wxString Lable = "Lable";
            int staticID = 666;
            wxFrame* parent = new wxFrame(nullptr, wxID_ANY, wxEmptyString);
            wxButton* btn = ButtonFactory::CreateAddButton(parent, staticID, Lable);
            Assert::IsTrue(btn->IsEnabled());
            delete btn;
            delete parent;
        }

        TEST_METHOD(CanButtonBeDisabled)
        {
            wxString Lable = "Lable";
            int staticID = 666;
            wxFrame* parent = new wxFrame(nullptr, wxID_ANY, wxEmptyString);
            wxButton* btn = ButtonFactory::CreateAddButton(parent, staticID, Lable);
            btn->Disable(); 
            Assert::IsFalse(btn->IsEnabled());
            delete btn;
            delete parent;
        }

        TEST_METHOD(SeporateInstanceOfButtons)
        {
            wxString Lable = "Lable";
            wxFrame* parent = new wxFrame(nullptr, wxID_ANY, wxEmptyString);
            wxButton* btn1 = ButtonFactory::CreateAddButton(parent, wxID_ANY, Lable);
            wxButton* btn2 = ButtonFactory::CreateAddButton(parent, wxID_ANY, Lable);
            Assert::IsFalse(btn1 == btn2);
            delete btn1;
            delete btn2;
            delete parent;
        }

        TEST_METHOD(isNoLableAllowed)
        {
            wxFrame* parent = new wxFrame(nullptr, wxID_ANY, wxEmptyString);
            wxButton* btn = ButtonFactory::CreateAddButton(parent, wxID_ANY, wxEmptyString);
            Assert::AreEqual(wxEmptyString, btn->GetLabel());
            delete btn;
            delete parent;
        }

        TEST_METHOD(CanWeHideButton)
        {
            wxString Lable = "Lable";
            int staticID = 666;
            wxFrame* parent = new wxFrame(nullptr, wxID_ANY, wxEmptyString);
            wxButton* btn = ButtonFactory::CreateAddButton(parent, staticID, Lable);
            btn->Hide();
            Assert::IsTrue(!btn->IsShown());
            delete btn;
            delete parent;
        }

        TEST_METHOD(CanWeResetLable)
        {
            wxString Lable = "Lable";
            wxString SetDiff = "Not Lable";
            int staticID = 666;
            wxFrame* parent = new wxFrame(nullptr, wxID_ANY, wxEmptyString);
            wxButton* btn = ButtonFactory::CreateAddButton(parent, staticID, Lable);
            btn->SetLabel(SetDiff);
            Assert::AreEqual(SetDiff, btn->GetLabel());
            delete btn;
            delete parent;
        }
    };
}

wxInitializer* ButtonFactoryTest::ButtonFactoryTest::StaticInit = nullptr;
