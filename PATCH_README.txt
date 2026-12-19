RUI StringInput Enter / Tab focus fix

Source basis:
- RUI(2).zip supplied by the user.
- Includes the prior RUI_VectorInput_Enter_Fix changes so existing Vector3/Vector4
  commit-on-focus-change behavior is preserved.

Files:
  include/css_emulator.h
  include/rui.h
  src/rui/rui.cpp
  src/rui/css_emulator_tree.cpp
  src/rui/css_emulator_input.cpp
  src/rui/rui_advanced.cpp
  src/rui/ui_viewport.cpp

Changes:
- Reserve Enter/Space for a currently focused editable input before traversing
  the widget tree. Buttons/selectables cannot receive that same keypress after
  the input commits and blurs.
- Add FrameOptions::tab_focus_navigation (default true) so an application can
  reserve Tab for its own shortcut without globally breaking RUI.
- Guard every RUI Tab-focus traversal path (normal tree, modal, virtual list,
  transformed viewport) behind that per-frame option.

For TVox:
  frame.tab_focus_navigation = modalOpen;
This is already set in the accompanying TVox patch. It disables Tab focus
cycling in the editor workspace and leaves it enabled while a modal is open.

Rebuild/reinstall RUI, then rebuild TVox. These are source replacements based on
the RUI version previously uploaded. If your local RUI has additional changes,
merge these changes rather than blindly replacing unrelated newer files.
