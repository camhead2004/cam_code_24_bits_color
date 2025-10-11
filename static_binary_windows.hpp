# ifndef STATIC_BINARY_WINDOWS_HPP
# define STATIC_BINARY_WINDOWS_HPP

# include <Windows.h>



LRESULT CALLBACK const_static_class_windows_proc(HWND windows_handle , UINT msg_type , WPARAM word_parameter , LPARAM long_parameter);
LRESULT CALLBACK binary_static_class_windows_proc(HWND windows_handle , UINT msg_type , WPARAM word_parameter , LPARAM long_parameter);
LRESULT CALLBACK bitwise_operators_button_proc (HWND windows_handle , UINT msg_type , WPARAM word_parameter , LPARAM long_parameter);
# endif