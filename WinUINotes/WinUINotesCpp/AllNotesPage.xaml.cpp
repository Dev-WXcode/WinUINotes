#include "pch.h"
#include "AllNotesPage.xaml.h"
#if __has_include("AllNotesPage.g.cpp")
#include "AllNotesPage.g.cpp"
#endif

#include <winrt/WinUINotes.Models.h>
#include "Models\AllNotes.h"

namespace winrt
{
    using namespace Microsoft::UI::Xaml;
    using namespace Microsoft::UI::Xaml::Controls;
    using namespace Microsoft::UI::Xaml::Navigation;
    using namespace Windows::Foundation;
    using namespace WinUINotes::Models;
}

namespace winrt::WinUINotes::implementation
{
    AllNotesPage::AllNotesPage()
        : m_notesModel(winrt::make<Models::implementation::AllNotes>())
    {
        LogStartup(L"AllNotesPage: before InitializeComponent");
        InitializeComponent();
        LogStartup(L"AllNotesPage: after InitializeComponent");

        NotesView().ItemsSource(m_notesModel.Notes());
        UpdateEmptyState();

        // The frame re-creates this page on every navigation, so Loaded is the
        // place to pick up notes that were added, edited or deleted meanwhile.
        Loaded({ get_weak(), &AllNotesPage::AllNotesPage_Loaded });
    }

    void AllNotesPage::NewNoteButton_Click(
        winrt::Windows::Foundation::IInspectable const&,
        winrt::Microsoft::UI::Xaml::RoutedEventArgs const&)
    {
        // Navigate without a parameter: NotePage treats a missing Note as "new".
        Frame().Navigate(xaml_typename<WinUINotes::NotePage>());
    }

    void AllNotesPage::ItemsView_ItemInvoked(
        winrt::Microsoft::UI::Xaml::Controls::ItemsView const&,
        winrt::Microsoft::UI::Xaml::Controls::ItemsViewItemInvokedEventArgs const& args)
    {
        Frame().Navigate(xaml_typename<WinUINotes::NotePage>(), args.InvokedItem());
    }

    void AllNotesPage::AllNotesPage_Loaded(
        winrt::Windows::Foundation::IInspectable const&,
        winrt::Microsoft::UI::Xaml::RoutedEventArgs const&)
    {
        RefreshNotes();
    }

    void AllNotesPage::RefreshNotes()
    {
        LoadNotesAsync();
    }

    void AllNotesPage::UpdateEmptyState()
    {
        const bool isEmpty = m_notesModel.Notes().Size() == 0;
        EmptyState().Visibility(isEmpty ? Visibility::Visible : Visibility::Collapsed);
    }

    winrt::fire_and_forget AllNotesPage::LoadNotesAsync()
    {
        auto lifetime = get_strong();
        try
        {
            LogStartup(L"AllNotesPage: loading notes");
            co_await m_notesModel.LoadNotesAsync();
            UpdateEmptyState();
            LogStartup(L"AllNotesPage: notes loaded, count=" +
                std::to_wstring(m_notesModel.Notes().Size()));
        }
        catch (winrt::hresult_error const& ex)
        {
            LogStartup(L"AllNotesPage: load hresult_error 0x" +
                std::to_wstring(static_cast<uint32_t>(ex.code())) + L": " +
                std::wstring(ex.message()));
        }
        catch (std::exception const& ex)
        {
            LogStartup(L"AllNotesPage: load std::exception: " +
                std::wstring(ex.what(), ex.what() + std::strlen(ex.what())));
        }
    }
}
