# SSB.UI

SSB.UI is the editor UI library in the engine's `Librairies` tree. CMake exports
the `SSB::UI` target and the public API under `SSB/UI`.

The library contains a retained `S` widget tree (`SWindow`, `SButton`,
`STextBlock`, `SEditableTextBox`, `SCheckBox`, `SSlider`, `SComboBox`,
`SProgressBar`, `SBorder`, `SVerticalBox`, and `SHorizontalBox`) and an immediate
API for the editor's menus, panels, forms, drag and drop, images, and viewport
overlays. The editor routes SDL events through `SSB::UI::Context`; the OpenGL
renderer batches UI geometry and supports textured images and a bundled Roboto
font.

Include `<SSB/UI/SSBUI.h>` for the complete public API. The current renderer
backend is OpenGL 3.3. Platform-specific window creation is handled by
`SSB.Window`: Win32 owns the Windows window, with SDL3 providing event handling;
other platforms create windows through SDL3.
