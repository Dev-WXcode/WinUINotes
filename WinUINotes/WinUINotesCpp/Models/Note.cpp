#include "pch.h"
#include "Note.h"
#if __has_include("Models.Note.g.cpp")
#include "Models.Note.g.cpp"
#endif
#include "AppData.h"

#include <atomic>
#include <chrono>
#include <ctime>

namespace winrt
{
    using namespace Windows::Foundation;
    using namespace Windows::Storage;
}

namespace winrt::WinUINotes::Models::implementation
{
    namespace
    {
        std::atomic<unsigned long long> g_noteCounter{ 0 };

        // "notes" + monotonic timestamp + counter + ".txt". The counter keeps the
        // name unique even when two notes are created inside the same microsecond.
        hstring MakeNoteFilename()
        {
            const auto micros = std::chrono::duration_cast<std::chrono::microseconds>(
                std::chrono::system_clock::now().time_since_epoch()).count();
            const auto suffix = g_noteCounter.fetch_add(1);

            wchar_t buffer[96]{};
            swprintf_s(buffer, L"notes%lld_%llu.txt",
                static_cast<long long>(micros), suffix);
            return hstring(buffer);
        }

        hstring FormatDate(DateTime const& date)
        {
            std::time_t time = winrt::clock::to_time_t(date);
            std::tm local{};
            localtime_s(&local, &time);

            wchar_t buffer[64]{};
            swprintf_s(buffer, L"%04d/%02d/%02d %02d:%02d",
                local.tm_year + 1900,
                local.tm_mon + 1,
                local.tm_mday,
                local.tm_hour,
                local.tm_min);
            return hstring(buffer);
        }
    }

    Note::Note()
        : m_filename(MakeNoteFilename()),
          m_text(L""),
          m_date(winrt::clock::now())
    {
    }

    hstring Note::Filename()
    {
        return m_filename;
    }

    void Note::Filename(hstring const& value)
    {
        m_filename = value;
    }

    hstring Note::Text()
    {
        return m_text;
    }

    void Note::Text(hstring const& value)
    {
        m_text = value;
    }

    DateTime Note::Date()
    {
        return m_date;
    }

    void Note::Date(DateTime const& value)
    {
        m_date = value;
    }

    hstring Note::DateText()
    {
        return FormatDate(m_date);
    }

    IAsyncAction Note::SaveAsync()
    {
        auto lifetime = get_strong();
        auto folder = GetNotesFolder();
        auto filename = Filename();
        auto text = Text();

        try
        {
            StorageFile file{ nullptr };
            if (auto item = co_await folder.TryGetItemAsync(filename))
            {
                file = item.try_as<StorageFile>();
            }

            if (!file)
            {
                file = co_await folder.CreateFileAsync(
                    filename, CreationCollisionOption::ReplaceExisting);
            }

            co_await FileIO::WriteTextAsync(file, text);
            LogStartup(L"Note: saved " + std::wstring(filename));
        }
        catch (winrt::hresult_error const& ex)
        {
            LogStartup(L"Note: save failed 0x" +
                std::to_wstring(static_cast<uint32_t>(ex.code())) + L": " +
                std::wstring(ex.message()));
            throw;
        }
    }

    IAsyncAction Note::DeleteAsync()
    {
        auto lifetime = get_strong();
        auto folder = GetNotesFolder();
        auto filename = Filename();

        try
        {
            if (auto item = co_await folder.TryGetItemAsync(filename))
            {
                if (auto file = item.try_as<StorageFile>())
                {
                    co_await file.DeleteAsync(StorageDeleteOption::PermanentDelete);
                }
            }
            LogStartup(L"Note: deleted " + std::wstring(filename));
        }
        catch (winrt::hresult_error const& ex)
        {
            LogStartup(L"Note: delete failed 0x" +
                std::to_wstring(static_cast<uint32_t>(ex.code())) + L": " +
                std::wstring(ex.message()));
            throw;
        }
    }
}
