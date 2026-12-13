#pragma once
#include "Models.AllNotes.g.h"
#include "pch.h"

#include <vector>

namespace winrt::WinUINotes::Models::implementation
{
    struct AllNotes : AllNotesT<AllNotes>
    {
        AllNotes();

        winrt::Windows::Foundation::Collections::IObservableVector<winrt::WinUINotes::Models::Note> Notes();
        winrt::Windows::Foundation::IAsyncAction LoadNotesAsync();

    private:
        winrt::Windows::Foundation::IAsyncAction GetFilesInFolderAsync(
            winrt::Windows::Storage::StorageFolder const& folder,
            std::vector<winrt::WinUINotes::Models::Note>& notes);

        winrt::Windows::Foundation::Collections::IObservableVector<winrt::WinUINotes::Models::Note> m_notes{ nullptr };
    };
}

namespace winrt::WinUINotes::Models::factory_implementation
{
    struct AllNotes : AllNotesT<AllNotes, implementation::AllNotes>
    {
    };
}
