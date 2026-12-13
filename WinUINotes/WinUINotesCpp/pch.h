#pragma once
#include <windows.h>
#include <unknwn.h>
#include <restrictederrorinfo.h>
#include <hstring.h>

// Undefine the GetCurrentTime macro so it doesn't conflict with
// Storyboard::GetCurrentTime.
#undef GetCurrentTime

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.ApplicationModel.Activation.h>
#include <winrt/Windows.Graphics.h>
#include <winrt/Windows.Storage.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.UI.Xaml.Interop.h>

#include <winrt/Microsoft.UI.Composition.h>
#include <winrt/Microsoft.UI.Interop.h>
#include <winrt/Microsoft.UI.Windowing.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Xaml.Media.Animation.h>
#include <winrt/Microsoft.UI.Xaml.Controls.Primitives.h>
#include <winrt/Microsoft.UI.Xaml.Data.h>
#include <winrt/Microsoft.UI.Xaml.Interop.h>
#include <winrt/Microsoft.UI.Xaml.Markup.h>
#include <winrt/Microsoft.UI.Xaml.Media.h>
#include <winrt/Microsoft.UI.Xaml.Navigation.h>
#include <winrt/Microsoft.UI.Xaml.Shapes.h>
#include <winrt/Microsoft.UI.Dispatching.h>
#include <winrt/Microsoft.Windows.Storage.h>
#include <winrt/Windows.UI.Core.h>

#include <fstream>
#include <string>
#include <cstring>
#include <chrono>
#include <cmath>

// Writes startup diagnostics to %TEMP%\WinUINotes-startup.log.
// Enabled automatically in debug builds, and in release builds only when the
// WINUINOTES_LOG environment variable is set, so shipping builds stay quiet.
inline bool LogStartupEnabled() noexcept
{
#if defined(_DEBUG)
    return true;
#else
    static const bool enabled = []() noexcept
    {
        wchar_t buffer[8]{};
        return ::GetEnvironmentVariableW(L"WINUINOTES_LOG", buffer, 8) > 0;
    }();
    return enabled;
#endif
}

inline void LogStartup(std::wstring_view message) noexcept
{
    if (!LogStartupEnabled())
    {
        return;
    }

    try
    {
        wchar_t path[MAX_PATH]{};
        if (GetTempPathW(MAX_PATH, path) == 0)
        {
            return;
        }

        wcscat_s(path, L"WinUINotes-startup.log");
        std::ofstream file(path, std::ios::app);
        file << winrt::to_string(message) << "\n";
    }
    catch (...)
    {
    }
}

// Implementation headers for WinRT runtime classes used by XAML type info.
#include "Models/Note.h"
#include "Models/AllNotes.h"
