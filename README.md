# QtCategorizer

A Qt5-based desktop application for editing and managing a `Categorization.csv` file. The application provides a tree view interface for categorizing financial transactions based on beneficiary, payment purpose, and booking text.

## Prerequisites

- **Qt 5.x** with MSVC toolchain
- **CMake** 3.16 or higher
- **Visual Studio 2022** (or 2019) with the "Desktop development with C++" workload
- **C++14** standard

## Building

### Option 1: Using the build script

```bash
build_vs2022.bat
```

### Option 2: Manual CMake commands

Set the `CMAKE_PREFIX_PATH` environment variable to your Qt installation directory, e.g.:

```bash
set CMAKE_PREFIX_PATH=C:\Qt\5.15.2\msvc2019_64
```

Then configure and build:

```bash
cmake -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Debug
```

Qt DLLs are automatically deployed to the build directory via `windeployqt`.

## Running Tests

```bash
build\tests\Debug\QtTestCategorizer.exe
```

Or via CTest:

```bash
cd build
ctest -C Debug
```

## Architecture

### Core Components

| Component | Description |
|---|---|
| **QtClassifierSSKA** | Main window with tree view display of categorized data |
| **QtAddEditCategory** | Dialog for adding/editing categories |
| **QtDataSource** | Singleton data manager backed by `std::multimap<QString, QList<QString>>` |
| **QtCsvFileReader** | Reads and parses `Categorization.csv` into the data source |
| **KeyEnterReceiver** | Event filter for Enter key handling in the tree view |

### Data Flow

1. `QtCsvFileReader` reads `Categorization.csv` from the application directory
2. Data is stored in `QtDataSource`'s multimap (category -> [Beneficiary, Reason4Payment, BookingText])
3. Main window displays the data in a `QTreeView` via `QStandardItemModel`
4. User edits categories through the `QtAddEditCategory` dialog
5. Updated data is exported to `CategorizationUpdated.csv`

### CSV Format

Semicolon-delimited with headers:

```
Category;Beneficiary;Reason4Payment;BookingText
```

## Project Structure

```
Categorizer/
  CMakeLists.txt
  main.cpp
  QtClassifierSSKA.cpp/.h/.ui    # Main window
  QtAddEditCategory.cpp/.h/.ui   # Edit dialog
  QtDataSource.cpp/.h             # Data manager (singleton)
  QtCsvFileReader.cpp/.h          # CSV parser
  KeyEnterReceiver.cpp/.h         # Keyboard event filter
  QtClassifierSSKA.qrc            # Resources
  tests/
    tst_categorizer.cpp           # Qt Test unit tests
```
