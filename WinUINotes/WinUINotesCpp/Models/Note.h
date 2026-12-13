#pragma once
#include "Models.Note.g.h"
#include "pch.h"

namespace winrt::WinUINotes::Models::implementation
{
    struct Note : NoteT<Note>
    {
        Note();

        hstring Filename();
        void Filename(hstring const& value);

        hstring Text();
        void Text(hstring const& value);

        winrt::Windows::Foundation::DateTime Date();
        void Date(winrt::Windows::Foundation::DateTime const& value);

        hstring DateText();

        winrt::Windows::Foundation::IAsyncAction SaveAsync();
        winrt::Windows::Foundation::IAsyncAction DeleteAsync();

    private:
        hstring m_filename;
        hstring m_text;
        winrt::Windows::Foundation::DateTime m_date{};
    };
}

namespace winrt::WinUINotes::Models::factory_implementation
{
    struct Note : NoteT<Note, implementation::Note>
    {
    };
}
