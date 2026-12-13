#include "pch.h"
#include "AllNotes.h"
#include "Note.h"
#if __has_include("Models.AllNotes.g.cpp")
#include "Models.AllNotes.g.cpp"
#endif
#include "AppData.h"

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>

#include <algorithm>
#include <vector>

namespace winrt
{
    using namespace Windows::Foundation;
    using namespace Windows::Foundation::Collections;
    using namespace Windows::Storage;
}

namespace winrt::WinUINotes::Models::implementation
{
    namespace
    {
        bool IsNoteFile(hstring const& name)
        {
            // Only files this app created are notes. Anything else that ends up in
            // LocalState (settings, caches, ...) must not show up in the list.
            const std::wstring_view view(name);
            constexpr std::wstring_view extension = L".txt";
            return view.size() > extension.size() &&
                view.substr(view.size() - extension.size()) == extension;
        }
    }

    AllNotes::AllNotes()
        : m_notes(winrt::single_threaded_observable_vector<winrt::WinUINotes::Models::Note>())
    {
    }

    IObservableVector<winrt::WinUINotes::Models::Note> AllNotes::Notes()
    {
        return m_notes;
    }

    IAsyncAction AllNotes::LoadNotesAsync()
    {
        auto lifetime = get_strong();

        // The observable collection is bound to the UI, so it may only be mutated
        // on the thread that created it.
        winrt::apartment_context ui_thread;

        // Resolve the folder on the calling (UI) thread, but enumerate and read the
        // files on a background thread so a large library cannot stall the UI.
        auto folder = GetNotesFolder();

        std::vector<winrt::WinUINotes::Models::Note> loaded;
        co_await winrt::resume_background();
        co_await GetFilesInFolderAsync(folder, loaded);

        // Newest first: the notes list reads like a timeline. Notes created in the
        // same clock tick are ordered by filename descending, which matches the
        // timestamp embedded in the name.
        std::sort(loaded.begin(), loaded.end(),
            [](winrt::WinUINotes::Models::Note const& left,
               winrt::WinUINotes::Models::Note const& right)
            {
                const auto leftTime = winrt::clock::to_time_t(left.Date());
                const auto rightTime = winrt::clock::to_time_t(right.Date());
                if (leftTime != rightTime)
                {
                    return leftTime > rightTime;
                }
                return std::wstring_view(left.Filename()) > std::wstring_view(right.Filename());
            });

        co_await ui_thread;

        // ReplaceAll raises a single Reset notification instead of one per item,
        // which keeps the ItemsView from rebuilding itself repeatedly.
        if (auto vector = m_notes.try_as<IVector<winrt::WinUINotes::Models::Note>>())
        {
            vector.ReplaceAll(loaded);
        }
        else
        {
            m_notes.Clear();
            for (auto const& note : loaded)
            {
                m_notes.Append(note);
            }
        }
    }

    IAsyncAction AllNotes::GetFilesInFolderAsync(
        StorageFolder const& folder,
        std::vector<winrt::WinUINotes::Models::Note>& notes)
    {
        auto items = co_await folder.GetItemsAsync();
        for (auto const& item : items)
        {
            if (item.IsOfType(StorageItemTypes::Folder))
            {
                co_await GetFilesInFolderAsync(item.as<StorageFolder>(), notes);
            }
            else if (item.IsOfType(StorageItemTypes::File))
            {
                auto file = item.as<StorageFile>();
                if (!IsNoteFile(file.Name()))
                {
                    continue;
                }

                auto note = winrt::make<winrt::WinUINotes::Models::implementation::Note>();
                note.Filename(file.Name());
                note.Text(co_await FileIO::ReadTextAsync(file));
                note.Date(file.DateCreated());
                notes.push_back(note);
            }
        }
    }
}
