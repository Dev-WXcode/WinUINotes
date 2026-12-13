#include "pch.h"
#include "MainWindow.xaml.h"
#if __has_include("MainWindow.g.cpp")
#include "MainWindow.g.cpp"
#endif

#include <winrt/WinUINotes.h>

namespace winrt
{
    using namespace Microsoft::UI::Xaml;
    using namespace Microsoft::UI::Xaml::Controls;
    using namespace Microsoft::UI::Xaml::Navigation;
}

namespace winrt::WinUINotes::implementation
{
    MainWindow::MainWindow()
    {
        LogStartup(L"MainWindow: before InitializeComponent");
        InitializeComponent();
        LogStartup(L"MainWindow: after InitializeComponent");

        // Use the WinUI TitleBar control instead of the system title bar.
        ExtendsContentIntoTitleBar(true);
        SetTitleBar(AppTitleBar());
        LogStartup(L"MainWindow: title bar configured");

        // AppWindow works in physical pixels, while XAML layout works in effective
        // pixels. Without the DPI factor the window would open too small on a
        // scaled display, so convert explicitly.
        const double scale = DpiScale();
        auto toPixels = [scale](double dips)
        {
            return static_cast<int32_t>(std::lround(dips * scale));
        };

        AppWindow().Resize({ 1080, 720 });

        // Centre the window inside the work area of its display.
        auto displayArea = winrt::Microsoft::UI::Windowing::DisplayArea::GetFromWindowId(
            AppWindow().Id(),
            winrt::Microsoft::UI::Windowing::DisplayAreaFallback::Primary);
        auto workArea = displayArea.WorkArea();
        auto windowSize = AppWindow().Size();
        AppWindow().Move({
            workArea.X + (workArea.Width - windowSize.Width) / 2,
            workArea.Y + (workArea.Height - windowSize.Height) / 2 });

        // Keep the layout usable: below this size the fixed-width editor column
        // and the card grid stop making sense.
        if (auto presenter = AppWindow().Presenter().try_as<winrt::Microsoft::UI::Windowing::OverlappedPresenter>())
        {
            presenter.PreferredMinimumWidth(toPixels(560));
            presenter.PreferredMinimumHeight(toPixels(420));
        }
        LogStartup(L"MainWindow: resized");

        // Keep the TitleBar back button in sync with the frame's back stack.
        // Navigated fires for every forward and backward navigation.
        rootFrame().Navigated([weak = get_weak()](IInspectable const&, NavigationEventArgs const&)
        {
            if (auto self = weak.get())
            {
                self->UpdateBackButton();
            }
        });

        // A navigation failure would otherwise be silent until the frame renders
        // its own error page, so record which page failed.
        rootFrame().NavigationFailed([](IInspectable const&, NavigationFailedEventArgs const& args)
        {
            LogStartup(L"MainWindow: NavigationFailed: " +
                std::wstring(args.SourcePageType().Name));
        });

        // Navigate to the start page explicitly. Doing this here (rather than via
        // Frame.SourcePageType in XAML) guarantees a single, non-duplicated entry
        // that is not pushed onto the back stack.
        if (!rootFrame().Content())
        {
            rootFrame().Navigate(xaml_typename<WinUINotes::AllNotesPage>());
        }

        UpdateBackButton();
        LogStartup(L"MainWindow: ctor done, CanGoBack=" +
            std::to_wstring(rootFrame().CanGoBack() ? 1 : 0));
    }

    void MainWindow::UpdateBackButton()
    {
        // Enable the back button only when there is somewhere to go back to.
        AppTitleBar().IsBackButtonEnabled(rootFrame().CanGoBack());
    }

    double MainWindow::DpiScale()
    {
        const auto hwnd = winrt::Microsoft::UI::GetWindowFromWindowId(AppWindow().Id());
        const UINT dpi = hwnd ? ::GetDpiForWindow(hwnd) : 96;
        return dpi ? dpi / 96.0 : 1.0;
    }

    void MainWindow::AppTitleBar_BackRequested(
        winrt::Microsoft::UI::Xaml::Controls::TitleBar const&,
        winrt::Windows::Foundation::IInspectable const&)
    {
        if (rootFrame().CanGoBack())
        {
            rootFrame().GoBack();
        }
    }
}
