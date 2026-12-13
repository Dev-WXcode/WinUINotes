#pragma once
#include "MainWindow.g.h"
#include "pch.h"

namespace winrt::WinUINotes::implementation
{
    struct MainWindow : MainWindowT<MainWindow>
    {
        MainWindow();

        void AppTitleBar_BackRequested(
            winrt::Microsoft::UI::Xaml::Controls::TitleBar const& sender,
            winrt::Windows::Foundation::IInspectable const& args);

    private:
        void UpdateBackButton();
        double DpiScale();
    };
}

namespace winrt::WinUINotes::factory_implementation
{
    struct MainWindow : MainWindowT<MainWindow, implementation::MainWindow>
    {
    };
}
