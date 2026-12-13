[README.en.md](https://github.com/user-attachments/files/36277386/README.en.md)
# WinUI Notes — C++/WinRT

[中文](README.md) | **English**

A multi-note desktop app built with **C++/WinRT + WinUI 3**, following the Fluent Design guidance for Windows 11. Notes are stored as plain `.txt` files in the app's local data folder.

---

## Features

- **Note list** — all notes in a card grid, newest first, so a new note appears at the top
- **Create and edit** — a centred, fixed-width editor; the title bar shows the note's date
- **Save** — writes to the app's private data folder and shows a brief success bar
- **Delete** — removes the file and returns to the list automatically
- **Keyboard** — `Ctrl+N` for a new note, `Ctrl+S` to save
- **Empty state** — a clear prompt when there are no notes, instead of a blank page
- **Back navigation** — the title bar back button enables and disables with the navigation stack

## Requirements

| Item | Version |
| --- | --- |
| OS | Windows 10 2004 (19041) or later; Windows 11 recommended |
| Visual Studio | 2022 (17.x) or later, with the **Desktop development with C++** workload |
| Windows App SDK | 2.6.5 (restored via NuGet) |
| C++/WinRT | 3.0.260818.1 (restored via NuGet) |
| Windows SDK | 10.0.26100.0 |

The app runs **unpackaged and self-contained**: no MSIX deployment is required, and the executable can be launched directly.

## Build and Run

### Visual Studio

1. Open `WinUINotesCpp.sln`
2. Select `Debug | x64` (or `Release | x64`)
3. Press `F5`

### Command line

The first build has to restore the NuGet packages; `-restore` handles that:

```bat
msbuild WinUINotesCpp.sln -restore -p:Configuration=Release -p:Platform=x64
```

The output lands in `x64\<Configuration>\WinUINotesCpp\WinUINotes.exe`.

> Building without `-restore` fails in MIDL with `undefined symbol: Microsoft.UI.Xaml.Data.Bindable`. The WinUI metadata reference is not available yet; running one restore fixes it.

## Project Structure

```
WinUINotesCpp.sln
WinUINotesCpp/
├── App.xaml(.h/.cpp)             Application entry point and global resources
├── MainWindow.xaml(.h/.cpp)      Window shell: Mica backdrop, custom title bar, navigation Frame
├── AllNotesPage.xaml(.h/.cpp)    Note list page
├── NotePage.xaml(.h/.cpp)        Note editor page
├── Project.idl                   WinRT type declarations (pages and data models)
├── pch.h / pch.cpp               Precompiled header and diagnostic logging
├── app.manifest                  Application manifest
├── WinUINotes.rc                 Resource script: embeds the app icon into the executable
├── WinUINotesCpp.vcxproj
├── Assets/
│   ├── WinUINotes.ico            Executable and shortcut icon (multi-size, 16–256 px)
│   ├── TitleBarIcon.png          Title bar icon (copied next to the executable on build)
│   └── Square44x44Logo.png etc.  Icon assets for MSIX packaging
└── Models/
    ├── Note.h / Note.cpp         A single note: filename, body, date, save/delete
    ├── AllNotes.h / AllNotes.cpp The note collection: directory enumeration, sorting, observable vector
    └── AppData.h                 Resolves the local data folder
```

## Implementation Notes

A few details worth calling out:

- **Window shell** — `MicaBackdrop` takes the window background from the desktop wallpaper. `ExtendsContentIntoTitleBar(true)` combined with the XAML `TitleBar` control replaces the system title bar, which puts the back button where Fluent Design expects it. Page backgrounds are set to `Transparent` so the Mica is not covered.
- **Navigation** — the start page is navigated to explicitly in the `MainWindow` constructor rather than via `Frame.SourcePageType` in XAML. The latter pushes a duplicate navigation entry, which makes the back button wrongly appear enabled on the first page.
- **Back button state** — the app subscribes to `Frame.Navigated` (raised for both forward and backward navigation) to keep `TitleBar.IsBackButtonEnabled` in sync.
- **Data binding** — `Models.Note` is marked `[Microsoft.UI.Xaml.Data.Bindable]`, and the view layer uses `{Binding}` throughout.
- **Loading performance** — file enumeration and reading run on a background thread (`resume_background()`); back on the UI thread the collection is replaced in one call with `IVector::ReplaceAll`, which raises a single Reset notification and avoids the flicker of item-by-item refreshes.
- **DPI handling** — `AppWindow` sizes are in physical pixels while XAML uses effective pixels. The window opens at a fixed 1080×720 physical pixels, centred in the display work area; the minimum size is converted through `GetDpiForWindow` (560×420 effective pixels) so the editor still fits at high scaling.
- **Diagnostic logging** — Debug builds always write to `%TEMP%\WinUINotes-startup.log`; Release builds only write when the environment variable `WINUINOTES_LOG=1` is set.

## Where Notes Are Stored

```
%LOCALAPPDATA%\WinUINotes\WinUINotes\
```

Each note is a single `notes<timestamp>_<index>.txt` file. The folder is resolved through `Microsoft.Windows.Storage.ApplicationData.GetForUnpackaged` and is private to the app.

## Background and Credits

The UI structure, data flow and feature scope follow the Microsoft Learn tutorial
[Build a WinUI 3 notes app](https://learn.microsoft.com/windows/apps/tutorials/winui-notes/) (five steps).
This project is a **C++/WinRT rewrite** of that tutorial, with engineering work added on top: empty state, save feedback, and DPI handling.

The tutorial's text, diagrams and sample code are copyright Microsoft. This repository contains only an independent C++ implementation.

## Known Limitations

- The list sorts by **creation time**, so editing an existing note does not move it up. Sorting by last-modified time would require switching to `DateModified` and updating the card wording accordingly.
- Delete has no confirmation step; the file is removed immediately.

## License

[MIT](LICENSE)
