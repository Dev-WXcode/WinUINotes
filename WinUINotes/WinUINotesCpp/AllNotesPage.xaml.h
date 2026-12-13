#pragma once
#include "AllNotesPage.g.h"
#include "pch.h"

#include <winrt/WinUINotes.Models.h>

namespace winrt::WinUINotes::implementation
{
    struct AllNotesPage : AllNotesPageT<AllNotesPage>
    {
        AllNotesPage();

        void NewNoteButton_Click(
            winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::RoutedEventArgs const& args);

        void ItemsView_ItemInvoked(
            winrt::Microsoft::UI::Xaml::Controls::ItemsView const& sender,
            winrt::Microsoft::UI::Xaml::Controls::ItemsViewItemInvokedEventArgs const& args);

        void AllNotesPage_Loaded(
            winrt::Windows::Foundation::IInspectable const& sender,
            winrt::Microsoft::UI::Xaml::RoutedEventArgs const& args);

        void RefreshNotes();

    private:
        winrt::fire_and_forget LoadNotesAsync();
        void UpdateEmptyState();

        winrt::WinUINotes::Models::AllNotes m_notesModel{ nullptr };
    };
}

namespace winrt::WinUINotes::factory_implementation
{
    struct AllNotesPage : AllNotesPageT<AllNotesPage, implementation::AllNotesPage>
    {
    };
}
