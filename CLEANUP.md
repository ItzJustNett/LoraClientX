# XoperrClient Codebase Cleanup Instructions

## Goal
Remove unnecessary code to streamline the XoperrClient launcher, keeping only essential features for the custom build.

## What to KEEP
- **Xoperr theme only** (ui/themes/XoperrTheme.cpp/h)
- **English language only**
- **ONE icon theme** (recommend keeping "pe_colored" or "flat")
- **Core launcher functionality**
- **Modern UI widgets** (ModernHomeView, ModernSidebar, ModernUserCard, etc.)

## What to REMOVE

### 1. Setup Wizard (High Priority)
**Location:** `launcher/ui/setupwizard/`
- Delete entire directory: `launcher/ui/setupwizard/`
- Files to remove:
  - AutoJavaWizardPage.cpp/h/ui
  - JavaWizardPage.cpp/h/ui
  - LanguageWizardPage.cpp/h/ui
  - LoginWizardPage.cpp/h/ui
  - PasteWizardPage.cpp/h/ui
  - SetupWizard.cpp/h
  - ThemeWizardPage.cpp/h

**CMakeLists.txt changes:**
- Remove from `launcher/CMakeLists.txt` all setupwizard files from the build
- Search for: "setupwizard" and remove those lines

**Application.cpp changes:**
- Remove setup wizard initialization code
- Search for: "SetupWizard" in `launcher/Application.cpp`
- Remove the wizard call on first launch

### 2. Themes to Remove
**Location:** `launcher/ui/themes/`

**Keep ONLY:**
- `XoperrTheme.cpp/h`
- `ThemeManager.cpp/h`
- `ITheme.cpp/h`

**Remove:**
- `BrightTheme.cpp/h`
- `DarkTheme.cpp/h`
- `FusionTheme.cpp/h`
- `SystemTheme.cpp/h` (may need to keep for base functionality)
- `CustomTheme.cpp/h`
- `CatPainter.cpp/h`
- `CatPack.cpp/h`

**Resource files to remove:**
- `launcher/resources/OSX/` (entire directory)
- `launcher/resources/iOS/` (entire directory)
- `launcher/resources/pe_dark/`
- `launcher/resources/pe_light/`
- `launcher/resources/pe_blue/`
- `launcher/resources/breeze_dark/`
- `launcher/resources/breeze_light/`
- `launcher/resources/flat_white/`
- Keep: `launcher/resources/pe_colored/` OR `launcher/resources/flat/`

**QRC files to update:**
- Edit `launcher/CMakeLists.txt` to remove QRC references:
  - Remove: `qrc_OSX.cpp`, `qrc_iOS.cpp`, `qrc_pe_dark.cpp`, `qrc_pe_light.cpp`, etc.
  - Keep only: `qrc_xoperr.cpp` and ONE icon theme QRC

### 3. Translation System Cleanup
**Location:** `launcher/translations/`

**Keep:**
- English (en_US) translation only
- `TranslationsModel.cpp/h` (core functionality)
- `POTranslator.cpp/h`

**Remove:**
- All .po/.ts translation files except English
- Translation download tasks from Application.cpp
- Lines in Application.cpp that download from "i18n.xoperrclient.org"

**Code changes:**
- In `launcher/Application.cpp`, find translation loading code
- Hardcode to English only, remove translation download logic
- Search for: "Downloading Translations Index" and remove that entire section

### 4. Icon Themes Cleanup
**Location:** `launcher/resources/`

**Keep ONE of:**
- `pe_colored/` (recommended - colorful)
- OR `flat/` (minimal)

**Remove all others:**
- `pe_light/`, `pe_dark/`, `pe_blue/`
- `breeze_light/`, `breeze_dark/`
- `OSX/`, `iOS/`
- `flat_white/`
- `multimc/`

**CMakeLists.txt:**
- Remove all icon theme QRC files except the one you keep
- Search in `launcher/CMakeLists.txt` for icon theme resources

### 5. Updater System (Optional Removal)
**Location:** `launcher/updater/`

If you're handling updates differently:
- Remove: `launcher/updater/prismupdater/`
- Remove: `launcher/updater/PrismExternalUpdater.cpp/h`
- Keep or remove based on your update strategy

### 6. Legacy/Compatibility Code
**Location:** Various

- Search for "MultiMC" references and remove migration code
- Search for "PolyMC" references and remove migration code
- In `Application.cpp`, remove lines about "No migration needed from PolyMC/MultiMC"

### 7. Unused Platform-Specific Code
If targeting Linux only:
- Remove Mac-specific code in `launcher/ui/themes/ThemeManager.mm`
- Remove Windows-specific manifests (keep only what's needed)
- Search for `#ifdef Q_OS_MAC` and `#ifdef Q_OS_WIN` blocks

## Step-by-Step Cleanup Process

### Phase 1: Remove Setup Wizard
```bash
rm -rf launcher/ui/setupwizard/
# Edit launcher/CMakeLists.txt - remove setupwizard references
# Edit launcher/Application.cpp - remove SetupWizard calls
```

### Phase 2: Remove Extra Themes
```bash
rm launcher/ui/themes/BrightTheme.*
rm launcher/ui/themes/DarkTheme.*
rm launcher/ui/themes/FusionTheme.*
rm launcher/ui/themes/CatPainter.*
rm launcher/ui/themes/CatPack.*
# Edit launcher/CMakeLists.txt - remove theme file references
```

### Phase 3: Remove Icon Themes
```bash
# Keep only pe_colored, remove rest:
rm -rf launcher/resources/pe_dark/
rm -rf launcher/resources/pe_light/
rm -rf launcher/resources/pe_blue/
rm -rf launcher/resources/breeze_dark/
rm -rf launcher/resources/breeze_light/
rm -rf launcher/resources/OSX/
rm -rf launcher/resources/iOS/
rm -rf launcher/resources/flat_white/
rm -rf launcher/resources/multimc/
# Edit launcher/CMakeLists.txt - remove QRC references
```

### Phase 4: Simplify Translations
```bash
# Edit launcher/Application.cpp
# Remove translation download code (search for "Downloading Translations Index")
# Hardcode language to "en_US"
```

### Phase 5: Remove Migration Code
```bash
# Edit launcher/Application.cpp
# Remove lines about PolyMC and MultiMC migration checks
```

## Files to Update After Cleanup

### launcher/CMakeLists.txt
- Remove all deleted .cpp/.h files from the build
- Remove deleted .qrc files
- Remove deleted .ui files

### launcher/Application.cpp
- Remove SetupWizard includes and initialization
- Remove translation download logic
- Simplify theme initialization to only load Xoperr theme
- Remove migration checks

### launcher/ui/themes/ThemeManager.cpp
- Remove initialization of deleted themes
- Keep only Xoperr theme loading

## Testing After Cleanup
1. Clean build directory: `rm -rf build/*`
2. Rebuild: `cd build && cmake .. && ninja`
3. Test launch: `./prismlauncher`
4. Verify:
   - No setup wizard appears
   - Only Xoperr theme available
   - Only one icon theme loads
   - English language only
   - Application still functions correctly

## Expected Size Reduction
- **Before:** ~609 build files
- **After:** ~400-450 build files (estimate)
- **Reduced:** ~150-200 files removed
- **Faster builds:** Less compilation time
- **Cleaner codebase:** Easier to maintain

## Notes
- Keep all Modern* widgets (ModernHomeView, ModernSidebar, etc.) - these are custom UI
- Keep all core launcher functionality (instances, accounts, launching, etc.)
- Keep resources/xoperr/ directory - custom branding
- Keep BuildConfig - needed for version info
- This is a DESTRUCTIVE operation - commit to git first!

## Priority Order
1. **HIGHEST:** Remove Setup Wizard (most code bloat)
2. **HIGH:** Remove extra themes (resource bloat)
3. **MEDIUM:** Remove extra icon themes (resource bloat)
4. **LOW:** Simplify translations
5. **OPTIONAL:** Remove migration code, updater (if not needed)

## Estimated Time
- Phase 1-3: ~30 minutes
- Phase 4-5: ~15 minutes
- Testing: ~10 minutes
- **Total:** ~1 hour for complete cleanup

---
**Created:** 2025-12-29
**Purpose:** Streamline XoperrClient to essential features only
**Status:** Ready to execute when context allows
