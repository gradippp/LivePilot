# LivePilot — UI Specification (Qt/QML, Splice-Inspired)

## Design Goal

A **clean, modern, music-production companion UI** that feels:

* fast
* minimal
* slightly technical
* never cluttered

Primary inspiration:

* Splice (layout + density)
* Linear (precision + spacing discipline)

---

# 1. Application Layout

## Structure

[ Sidebar ] [ Main Content ]

No right sidebar (for now)

---

# 2. Sidebar (Left Navigation)

## Dimensions

* Width: 220px (expanded, always visible)
* Fixed position

---

## Layout

### Top Section (Branding)

* Logo (1:1 square)

  * Size: 32×32
* App Name: **LivePilot**

Layout:
[ Logo ] LivePilot

Spacing:

* Padding: 16px
* Gap between logo & text: 12px

Typography:

* Medium weight
* Slightly larger than body text

---

### Navigation Section

Items:

* Home
* Search (optional for MVP later)

Style:

* Left-aligned text + optional icon
* Height: 36–40px per item
* Rounded hover background

Active state:

* Subtle background highlight
* Thin accent bar on left (2–3px)

---

### Bottom Section (Anchored)

* Settings

Position:

* Always bottom-left
* Same styling as nav items

---

# 3. Main Content Area

## Layout

Vertical structure:

[ Top Bar ]
[ Hero Section (Projects Grid) ]

---

# 4. Top Bar

Height: 56px

## Content

Left:

* Page title ("Projects")

Center:

* Search bar

Right:

* (empty for MVP)

---

## Search Bar

* Width: ~300–400px
* Rounded (8px radius)
* No visible border
* Background contrast instead

Placeholder:
"Search projects..."

---

# 5. Hero Section — Project Grid

## Layout

* Grid-based
* Responsive columns:

  * 3 columns (small)
  * 4–5 columns (large)

Spacing:

* Gap: 16px
* Padding: 24px

---

# 6. Project Card (PRIMARY COMPONENT)

## Dimensions

* Width: ~220px
* Height: ~140px

---

## Structure

### Top Row

* Project Name (bold)
* Optional menu (⋯)

---

### Middle

* Metadata line:

  * Last opened
  * Optional BPM / Key

---

### Bottom

* Tags (pill style)

---

## Visual Design

Background:

* Light: #ffffff
* Dark: #1a1a1a

Border:

* None OR ultra subtle (#eaeaea)

Radius:

* 10–12px

---

## Interaction

Hover:

* Slight elevation
* Shadow increase (light mode)
* Subtle brightness shift (dark mode)

Click:

* Opens Project View

---

# 7. Project View (Second Screen)

## Layout

[ Header ]
[ Content Sections ]

---

## Header

Height: ~80px

Contains:

* Project Name (large, bold)
* Subtext:

  * Author(s)
  * Last opened
* Tags (editable)

---

## Sections

Each section:

* Title (small, muted)
* Card container

---

### 7.1 Metadata

Grid layout:

* BPM
* Key
* Genre
* Hours worked

Inline editable

---

### 7.2 Files

Tabs:

* Backups
* Exports

List:

* Filename
* Date
* Size
* Actions:

  * Open
  * Reveal

---

### 7.3 Notes (ESSENTIAL)

* Plain text area
* Auto-save
* Minimal styling

---

# 8. Settings Page

## Layout

Centered column
Max width: 600px

---

## Sections

### General

* Theme:

  * Light (default)
  * Dark

* Project Directory:

  * Input + browse button

Default:
%USERPROFILE%/Documents/Ableton Projects

---

### Metadata Defaults

* Default artist
* Default genre
* Default tags

---

### Discord Rich Presence

* Toggle

Options:

* Show project name
* Show session time
* Show BPM/key

---

### Behavior

* Launch on startup
* Minimize to tray
* Auto-scan projects

---

# 9. Color System

## Light Mode

* Background: #f5f5f5
* Sidebar: #ffffff
* Surface: #ffffff
* Primary text: #111111
* Secondary text: #666666

---

## Dark Mode

* Background: #0f0f0f
* Sidebar: #141414
* Surface: #1a1a1a
* Primary text: #ffffff
* Secondary text: #aaaaaa

---

# 10. Typography

Font:

* Inter / system sans-serif

Hierarchy:

* Title → bold
* Section → medium
* Metadata → regular

---

# 11. Motion

* Duration: 120–180ms
* Ease-out

Used for:

* card hover
* navigation transitions
* modal entry

---

# 12. Micro-Interactions (IMPORTANT)

* Hover states on all clickable items
* Input focus glow (subtle)
* Button press feedback

---

# 13. Empty States

No projects:

* Message: "No projects found"
* Button: "Add Project Folder"

---

# 14. Constraints

* Must feel instant (no lag)
* No visual clutter
* No nested complexity

---

# 15. MVP UI Scope

Include:

* Sidebar
* Home (project grid)
* Project view
* Settings

Exclude:

* Analytics
* Timeline
* Artwork system

---

# End of UI Spec
