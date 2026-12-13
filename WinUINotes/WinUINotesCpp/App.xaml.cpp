#include "pch.h"
#include "App.xaml.h"
#if __has_include("App.g.cpp")
#include "App.g.cpp"
#endif
#include "MainWindow.xaml.h"

namespace winrt
{
    using namespace Windows::Foundation;
    using namespace Microsoft::UI::Xaml;
}

namespace winrt::WinUINotes::implementation
{
    App::App()
    {
        LogStartup(L"App: before InitializeComponent");
        InitializeComponent();
        LogStartup(L"App: after InitializeComponent");

#if defined _DEBUG && !defined DISABLE_XAML_GENERATED_BREAK_ON_UNHANDLED_EXCEPTION
        UnhandledException([](IInspectable const&, UnhandledExceptionEventArgs const& e)
        {
            LogStartup(L"App: UnhandledException: " + std::wstring(e.Message()));
            if (IsDebuggerPresent())
            {
                auto message = e.Message();
                UNREFERENCED_PARAMETER(message);
                __debugbreak();
            }
        });
#endif
    }

    void App::OnLaunched(winrt::LaunchActivatedEventArgs const&)
    {
        try
        {
            LogStartup(L"App: OnLaunched begin");
            m_window = winrt::make<MainWindow>();
            LogStartup(L"App: MainWindow created");
            m_window.Activate();
            LogStartup(L"App: MainWindow activated");
        }
        catch (winrt::hresult_error const& ex)
        {
            LogStartup(L"App: OnLaunched hresult_error 0x" +
                std::to_wstring(static_cast<uint32_t>(ex.code())) + L": " +
                std::wstring(ex.message()));
            throw;
        }
        catch (std::exception const& ex)
        {
            LogStartup(L"App: OnLaunched std::exception: " +
                std::wstring(ex.what(), ex.what() + std::strlen(ex.what())));
            throw;
        }
    }
}
