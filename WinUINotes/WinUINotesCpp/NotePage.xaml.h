#pragma once
#include "NotePage.g.h"
#include "pch.h"

#include <winrt/WinUINotes.Models.h>
#include <winrt/Microsoft.UI.Dispatching.h>

namespace winrt::WinUINotes::implementation
{
    struct NotePage : NotePageT<NotePage>
    {
        NotePage();

        void SaveButton_Click(
            winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::RoutedEventArgs const& args);

        void DeleteButton_Click(
            winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::RoutedEventArgs const& args);

        void NotePage_Loaded(
            winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::RoutedEventArgs const& args);

        void OnNavigatedTo(
            winrt::Microsoft::UI::Xaml::Navigation::NavigationEventArgs const& args);

        void FocusEditor();

    private:
        winrt::fire_and_forget SaveAsync();
        winrt::fire_and_forget DeleteAsync();
        void ShowSaveConfirmation();

        winrt::WinUINotes::Models::Note m_noteModel{ nullptr };
        winrt::Microsoft::UI::Dispatching::DispatcherQueueTimer m_saveConfirmationTimer{ nullptr };
    };
}

namespace winrt::WinUINotes::factory_implementation
{
    struct NotePage : NotePageT<NotePage, implementation::NotePage>
    {
    };
}
