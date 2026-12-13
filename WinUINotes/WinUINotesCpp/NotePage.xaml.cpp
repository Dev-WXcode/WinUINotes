#include "pch.h"
#include "NotePage.xaml.h"
#if __has_include("NotePage.g.cpp")
#include "NotePage.g.cpp"
#endif

#include <winrt/WinUINotes.Models.h>
#include "Models\Note.h"

namespace winrt
{
    using namespace Microsoft::UI::Xaml;
    using namespace Microsoft::UI::Xaml::Controls;
    using namespace Microsoft::UI::Xaml::Navigation;
    using namespace Microsoft::UI::Dispatching;
    using namespace Windows::Foundation;
    using namespace WinUINotes::Models;
}

namespace winrt::WinUINotes::implementation
{
    namespace
    {
        // How long the "Note saved" confirmation stays on screen.
        constexpr auto kSaveConfirmationInterval = std::chrono::seconds(2);
    }

    NotePage::NotePage()
    {
        InitializeComponent();

        // Focus after the page has been laid out. Focusing in the constructor
        // silently fails because the TextBox is not in the visual tree yet.
        Loaded({ get_weak(), &NotePage::NotePage_Loaded });
    }

    void NotePage::NotePage_Loaded(
        winrt::Windows::Foundation::IInspectable const&,
        winrt::Microsoft::UI::Xaml::RoutedEventArgs const&)
    {
        FocusEditor();
    }

    void NotePage::OnNavigatedTo(NavigationEventArgs const& args)
    {
        __super::OnNavigatedTo(args);

        // A Note parameter means "edit this note"; anything else means "new note".
        if (auto note = args.Parameter().try_as<Models::Note>())
        {
            m_noteModel = note;
        }
        else
        {
            m_noteModel = winrt::make<Models::implementation::Note>();
        }

        DataContext(m_noteModel);

        // Hide any confirmation left over from a previous note.
        SaveInfoBar().IsOpen(false);
    }

    void NotePage::FocusEditor()
    {
        auto editor = NoteEditor();
        if (editor.Focus(FocusState::Programmatic))
        {
            // Put the caret at the end of the existing text instead of selecting it.
            editor.SelectionStart(editor.Text().size());
        }
    }

    void NotePage::SaveButton_Click(
        winrt::Windows::Foundation::IInspectable const&,
        winrt::Microsoft::UI::Xaml::RoutedEventArgs const&)
    {
        SaveAsync();
    }

    void NotePage::DeleteButton_Click(
        winrt::Windows::Foundation::IInspectable const&,
        winrt::Microsoft::UI::Xaml::RoutedEventArgs const&)
    {
        DeleteAsync();
    }

    winrt::fire_and_forget NotePage::SaveAsync()
    {
        auto lifetime = get_strong();
        auto note = m_noteModel;
        auto weakThis = get_weak();

        // Read the editor directly so a not-yet-flushed TwoWay binding can never
        // cause the last keystrokes to be lost.
        note.Text(NoteEditor().Text());

        try
        {
            co_await note.SaveAsync();
        }
        catch (winrt::hresult_error const& ex)
        {
            LogStartup(L"NotePage: save failed 0x" +
                std::to_wstring(static_cast<uint32_t>(ex.code())) + L": " +
                std::wstring(ex.message()));
            co_return;
        }

        if (auto self = weakThis.get())
        {
            self->ShowSaveConfirmation();
        }
    }

    winrt::fire_and_forget NotePage::DeleteAsync()
    {
        auto lifetime = get_strong();
        winrt::apartment_context ui_thread;

        try
        {
            co_await m_noteModel.DeleteAsync();
        }
        catch (winrt::hresult_error const& ex)
        {
            LogStartup(L"NotePage: delete failed 0x" +
                std::to_wstring(static_cast<uint32_t>(ex.code())) + L": " +
                std::wstring(ex.message()));
        }

        co_await ui_thread;

        if (Frame() && Frame().CanGoBack())
        {
            Frame().GoBack();
        }
    }

    void NotePage::ShowSaveConfirmation()
    {
        auto infoBar = SaveInfoBar();
        infoBar.IsOpen(true);

        // Auto-dismiss, so the confirmation does not linger while the user keeps typing.
        auto dispatcher = DispatcherQueue();
        if (!dispatcher)
        {
            return;
        }

        if (!m_saveConfirmationTimer)
        {
            m_saveConfirmationTimer = dispatcher.CreateTimer();
            m_saveConfirmationTimer.IsRepeating(false);
            m_saveConfirmationTimer.Interval(kSaveConfirmationInterval);

            m_saveConfirmationTimer.Tick([weak = get_weak()](auto const& sender, auto const&)
            {
                sender.Stop();
                if (auto self = weak.get())
                {
                    self->SaveInfoBar().IsOpen(false);
                }
            });
        }

        m_saveConfirmationTimer.Stop();
        m_saveConfirmationTimer.Start();
    }
}
