#pragma once

#include <filesystem>

#include <winrt/Windows.Storage.h>
#include <winrt/Microsoft.Windows.Storage.h>

namespace winrt::WinUINotes::Models::implementation
{
    // Returns the local app-data folder used by the notes app.
    // Microsoft.Windows.Storage.ApplicationData is the Windows App SDK
    // replacement for Windows.Storage.ApplicationData in unpackaged apps.
    inline winrt::Windows::Storage::StorageFolder GetNotesFolder()
    {
        try
        {
            LogStartup(L"GetNotesFolder: calling GetForUnpackaged");
            auto appData = winrt::Microsoft::Windows::Storage::ApplicationData::GetForUnpackaged(
                L"WinUINotes", L"WinUINotes");
            LogStartup(L"GetNotesFolder: got ApplicationData");

            // GetForUnpackaged does not create its LocalState directory.
            // The tutorial's packaged app got that folder from its package,
            // so create the per-user folder ourselves before asking for it.
            auto localPath = appData.LocalPath();
            LogStartup(L"GetNotesFolder: local path = " + std::wstring(localPath));
            std::error_code createError;
            std::filesystem::create_directories(
                std::filesystem::path(localPath.c_str()), createError);
            if (createError)
            {
                LogStartup(L"GetNotesFolder: create_directories failed: " +
                    std::to_wstring(createError.value()));
            }

            auto folder = appData.LocalFolder();
            LogStartup(L"GetNotesFolder: folder path = " + std::wstring(folder.Path()));
            appData.Close();
            return folder;
        }
        catch (winrt::hresult_error const& ex)
        {
            LogStartup(L"GetNotesFolder: hresult 0x" +
                std::to_wstring(static_cast<uint32_t>(ex.code())) + L": " +
                std::wstring(ex.message()));
            throw;
        }
    }
}
