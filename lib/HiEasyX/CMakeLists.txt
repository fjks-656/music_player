cmake_minimum_required(VERSION 3.29)
project(HiEasyX)

include_directories(./)
enable_testing()

set(CMAKE_CXX_STANDARD 20)

# Force Unicode build to ensure correct CJK/wide-character rendering
add_compile_definitions(UNICODE _UNICODE)

set(HiEasyXSrc include/impl/hex_impl.h
        include/hex_geo.h
        include/font/hex_font.h
        include/impl/EasyX/hex_impl_easyx.h
        source/impl/EasyX/hex_impl_easyx.cpp
        include/impl/Direct2D/hex_impl_direct2d.h
        source/impl/Direct2D/hex_impl_direct2d.cpp
        include/hex_string.h
        include/hex.h
        source/hex.cpp
        source/hex_window.cpp
        include/hex_window.h
        include/hex_button.h
        source/hex_button.cpp
        include/hex_text.h
        source/hex_text.cpp
        include/hex_canvas.h
        source/hex_canvas.cpp
        include/hex_slider.h
        source/hex_slider.cpp
        include/hex_checkbox.h
        source/hex_checkbox.cpp
        include/hex_checkbox_group.h
        source/hex_checkbox_group.cpp
        include/hex_scroller.h
        source/hex_scroller.cpp
        include/hex_image.h
        source/hex_image.cpp
        include/hex_state.h
        source/hex_state.cpp
        include/hex_container.h
        source/hex_container.cpp
        include/hex_tooltip.h
        source/hex_tooltip.cpp
        include/hex_progress.h
        source/hex_progress.cpp
        include/hex_menu.h
        source/hex_menu.cpp
        include/hex_tab.h
        source/hex_tab.cpp
        include/hex_dropdown.h
        source/hex_dropdown.cpp
        include/hex_text_input.h
        source/hex_text_input.cpp
        include/hex_inline_editor.h
        source/hex_inline_editor.cpp
        include/hex_animation.h
        source/hex_animation.cpp
        include/hex_popup.h
        source/hex_popup.cpp
        include/hex_modal.h
        source/hex_modal.cpp
        include/hex_dockspace.h
        source/hex_dockspace.cpp
        include/hex_viewport.h
        source/hex_viewport.cpp
        include/hex_focus.h
        source/hex_focus.cpp
        include/hex_event.h
        source/hex_event.cpp
        include/hex_pool.h
        source/hex_pool.cpp
        include/hex_blueprint.h
        source/hex_blueprint.cpp
        include/hex_dragdrop.h
        source/hex_dragdrop.cpp
        include/hex_shortcut.h
        source/hex_shortcut.cpp
        include/hex_treeview.h
        source/hex_treeview.cpp
        include/hex_table.h
        source/hex_table.cpp
        include/hex_propertygrid.h
        source/hex_propertygrid.cpp
        include/hex_debug.h
        source/hex_debug.cpp
        include/hex_editor.h
        source/hex_editor.cpp
        include/hex_colorpicker.h
        source/hex_colorpicker.cpp
        include/hex_plugin.h
        source/hex_plugin.cpp
        include/hex_filewatcher.h
        source/hex_filewatcher.cpp
        include/hex_splitter.h
        source/hex_splitter.cpp
        include/hex_drawlist.h
        source/hex_drawlist.cpp
        include/impl/EasyX/hex_easyx.h
        source/impl/EasyX/hex_easyx.cpp
)

add_library(HiEasyXLib ${HiEasyXSrc})

add_executable(example_hello_world example/EasyX/HelloWorld.cpp)
target_link_libraries(example_hello_world HiEasyXLib)

add_executable(example_dashboard example/EasyX/Dashboard.cpp)
target_link_libraries(example_dashboard HiEasyXLib)

add_executable(example_showoff example/EasyX/ShowOff.cpp)
target_link_libraries(example_showoff HiEasyXLib)

add_executable(example_animation example/EasyX/Animation.cpp)
target_link_libraries(example_animation HiEasyXLib)

add_executable(example_button example/EasyX/Button.cpp)
target_link_libraries(example_button HiEasyXLib)

add_executable(example_canvas example/EasyX/Canvas.cpp)
target_link_libraries(example_canvas HiEasyXLib)

add_executable(example_checkbox example/EasyX/Checkbox.cpp)
target_link_libraries(example_checkbox HiEasyXLib)

add_executable(example_checkbox_group example/EasyX/CheckboxGroup.cpp)
target_link_libraries(example_checkbox_group HiEasyXLib)

add_executable(example_dockspace example/EasyX/DockSpace.cpp)
target_link_libraries(example_dockspace HiEasyXLib)

add_executable(example_dropdown example/EasyX/Dropdown.cpp)
target_link_libraries(example_dropdown HiEasyXLib)

add_executable(example_image example/EasyX/Image.cpp)
target_link_libraries(example_image HiEasyXLib)

add_executable(example_scroller example/EasyX/Scroller.cpp)
target_link_libraries(example_scroller HiEasyXLib)

add_executable(example_slider example/EasyX/Slider.cpp)
target_link_libraries(example_slider HiEasyXLib)

add_executable(example_text example/EasyX/Text.cpp)
target_link_libraries(example_text HiEasyXLib)

add_executable(example_viewport example/EasyX/Viewport.cpp)
target_link_libraries(example_viewport HiEasyXLib)

add_executable(example_text_input example/EasyX/TextInput.cpp)
target_link_libraries(example_text_input HiEasyXLib)

add_executable(example_comprehensive example/EasyX/ComprehensiveDemo.cpp)
target_link_libraries(example_comprehensive HiEasyXLib)

add_executable(example_containers example/EasyX/Containers.cpp)
target_link_libraries(example_containers HiEasyXLib)

add_executable(example_panel example/EasyX/Panel.cpp)
target_link_libraries(example_panel HiEasyXLib)

add_executable(example_group example/EasyX/Group.cpp)
target_link_libraries(example_group HiEasyXLib)

add_executable(example_horizontal example/EasyX/Horizontal.cpp)
target_link_libraries(example_horizontal HiEasyXLib)

add_executable(example_tooltip example/EasyX/Tooltip.cpp)
target_link_libraries(example_tooltip HiEasyXLib)

add_executable(example_progress example/EasyX/Progress.cpp)
target_link_libraries(example_progress HiEasyXLib)

add_executable(example_menu example/EasyX/Menu.cpp)
target_link_libraries(example_menu HiEasyXLib)

add_executable(example_modal example/EasyX/ModalDialog.cpp)
target_link_libraries(example_modal HiEasyXLib)

add_executable(example_popup example/EasyX/PopupMenu.cpp)
target_link_libraries(example_popup HiEasyXLib)

add_executable(example_tab example/EasyX/Tab.cpp)
target_link_libraries(example_tab HiEasyXLib)

add_executable(example_blueprint example/EasyX/BlueprintDemo.cpp)
target_link_libraries(example_blueprint HiEasyXLib)

add_executable(example_blueprint_full example/EasyX/BlueprintFullDemo.cpp)
target_link_libraries(example_blueprint_full HiEasyXLib)

add_executable(example_engine_editor example/EasyX/EngineEditorDemo.cpp)
target_link_libraries(example_engine_editor HiEasyXLib)

add_executable(example_modern_ide example/EasyX/ModernIDEPrototype.cpp)
target_link_libraries(example_modern_ide HiEasyXLib)

add_executable(example_modern_engine example/EasyX/ModernEnginePrototype.cpp)
target_link_libraries(example_modern_engine HiEasyXLib)

add_executable(example_modern_ui example/EasyX/ModernUI.cpp)
target_link_libraries(example_modern_ui HiEasyXLib)

add_executable(example_autotest example/EasyX/AutoTest.cpp)
target_link_libraries(example_autotest HiEasyXLib)
add_test(NAME HiEasyX_AutoTest COMMAND example_autotest)
set_tests_properties(HiEasyX_AutoTest PROPERTIES
        WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
        TIMEOUT 30
)
