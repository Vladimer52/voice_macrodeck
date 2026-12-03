idf_component_register(
    SRCS
    "app_main.cpp"
    "ui/status_led.cpp"
    "hid/usb_macro.cpp"
    INCLUDE_DIRS
    "."
)

target_compile_features(${COMPONENT_LIB} PUBLIC cxx_std_20)