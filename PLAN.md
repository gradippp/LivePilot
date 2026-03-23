# LivePilot (C++ + Dear ImGui) — Implementation Plan

## Goal

Build a lightweight Windows tray application ("LivePilot") that enhances Ableton Live workflow by indexing projects, enabling quick launch/search, tracking metadata, and later adding automation (tagging, Discord RPC, etc.).

---

# 1. Tech Stack

## Core

* Language: C++17 or newer
* UI: Nanogui (Modern, Lightweight C++ UI)
* Build System: CMake
* Storage:

  * MVP: JSON (nlohmann/json)
  * Later: SQLite
* OS APIs:

  * Win32 API
  * Shell_NotifyIcon (system tray)
  * ReadDirectoryChangesW (file watching)

## External Libraries

* Dear ImGui
* nlohmann/json
* (Later) SQLite3
* (Later) Discord Game SDK
* (Later) TagLib or FFmpeg for metadata

---

# 2. Application Architecture

## Modules

1. TrayManager

   * Handles system tray icon
   * Left click → toggle main UI
   * Right click → context menu

2. WindowManager

   * Creates hidden Win32 window
   * Handles message loop
   * Integrates ImGui rendering

3. UI Layer

   * ImGui-based interface
   * Displays project list, search, tags

4. ProjectIndexer

   * Scans directories for `.als` files
   * Builds project database

5. FileWatcher

   * Watches directories for changes
   * Updates index in real time

6. MetadataEngine

   * Stores tags, timestamps, hours worked
   * JSON read/write

7. ConfigManager

   * Stores user paths and preferences
   * JSON config file

---

# 3. Folder Structure

LivePilot/
│
├── CMakeLists.txt
├── src/
│   ├── main.cpp
│   ├── app/
│   │   ├── Application.cpp/h
│   │   ├── TrayManager.cpp/h
│   │   ├── WindowManager.cpp/h
│   │
│   ├── core/
│   │   ├── ProjectIndexer.cpp/h
│   │   ├── FileWatcher.cpp/h
│   │   ├── MetadataEngine.cpp/h
│   │   ├── ConfigManager.cpp/h
│   │
│   ├── ui/
│   │   ├── MainUI.cpp/h
│
├── external/
│   ├── imgui/
│   ├── json/
│
├── assets/
│   ├── icon.ico
│
├── data/
│   ├── projects.json
│   ├── config.json

---

# 4. Core Features (MVP)

## 4.1 System Tray

* Add tray icon using Shell_NotifyIcon
* Handle:

  * Left click → show/hide UI
  * Right click → context menu

## 4.2 Context Menu

* Open LivePilot
* Recent Projects (dynamic list)
* Exit

## 4.3 UI (ImGui)

Main window:

* Search bar (filter projects)
* Project list:

  * Name
  * Last modified
  * Tags (optional in MVP)

## 4.4 Project Indexing

* Scan user-defined directories
* Detect `.als` files
* Store:

  * file path
  * name
  * last modified timestamp

## 4.5 Launch Projects

* Double-click project in UI
* Open using:
  ShellExecute(NULL, "open", path, NULL, NULL, SW_SHOWNORMAL);

## 4.6 JSON Storage

projects.json:
[
{
"path": "...",
"name": "...",
"last_modified": 123456789
}
]

---

# 5. File Watching (Phase 2)

* Use ReadDirectoryChangesW
* Detect:

  * new files
  * modified files
* Update JSON index dynamically

---

# 6. Metadata System (Phase 2)

Extend project schema:

{
"path": "...",
"name": "...",
"tags": ["dnb", "dark"],
"hours_worked": 12.5,
"last_opened": 123456789
}

---

# 7. UI Layout (ImGui)

## Window

* Fixed size (approx 600x400)

## Sections

Top Bar:

* Search input

Main Panel:

* Scrollable project list

Optional Sidebar (later):

* Tags
* Filters

---

# 8. Event Flow

Startup:

1. Load config.json
2. Load projects.json
3. Run index scan
4. Start file watcher
5. Initialize tray icon

User Actions:

* Click tray → toggle UI
* Search → filter list
* Click project → open Ableton project

---

# 9. Build Instructions

* Use CMake
* Link:

  * d3d11
  * dxgi
  * user32
  * shell32
  * gdi32

---

# 10. Tasks (Execution Order)

## Phase 1 (Core App)

1. Setup CMake project
2. Integrate Dear ImGui (DX11 + Win32)
3. Create basic window + render loop

## Phase 2 (Tray)

4. Implement TrayManager
5. Handle left/right click events
6. Add context menu

## Phase 3 (Projects)

7. Implement ProjectIndexer
8. Load/save JSON
9. Display projects in UI

## Phase 4 (Interaction)

10. Add search/filter
11. Launch project via ShellExecute

## Phase 5 (Enhancement)

12. Add FileWatcher
13. Add metadata system

---

# 11. Constraints

* Must remain lightweight (low CPU usage)
* Must not block main thread (use async/threading for scanning)
* UI must be responsive (<16ms frame time target)

---

# 12. Future Features (Do NOT implement yet)

* Discord Rich Presence
* Auto render detection + ID3 tagging
* Analytics dashboard
* Cloud sync

---

# 13. Output Requirements for Gemini

Generate:

1. CMakeLists.txt
2. main.cpp with Win32 + ImGui setup
3. TrayManager implementation
4. Basic ProjectIndexer (scan directory)
5. Minimal UI rendering project list

Ensure:

* Code compiles on Windows (MSVC)
* No pseudocode
* Clean modular structure
