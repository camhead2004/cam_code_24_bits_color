# ifndef ADDITINAL_FUNCTION_HPP
# define ADDITINAL_FUNCTION_HPP

# include <Windows.h>
# include <iostream>

template<typename array_of_windows>
void subclassed_array_of_windows_to_the_proc(array_of_windows windows_handle_ptr, LPCWSTR prop_id  , LONG_PTR windows_proc) {
   
    for(int windows_index { 0 }; windows_index < windows_handle_ptr->size(); ++ windows_index) {
        WNDPROC old_windows_proc { (WNDPROC)SetWindowLongPtr((*windows_handle_ptr)[windows_index] , GWLP_WNDPROC , windows_proc) };
        SetProp((*windows_handle_ptr)[windows_index] , prop_id , (HANDLE)old_windows_proc);
    }
}

struct windows_info {
    LPCWSTR windows_class_name;
    DWORD windows_style;
    int windwos_distance_by_x;
    int windwos_distance_by_y;
    int windows_top_x_position;
    int windows_top_y_position;
    int windows_width;
    int windows_height;
    const HWND* const windows_parent;
    int first_windows_windows_ctrl_id;
    HINSTANCE windows_exe_handle;
    LPVOID additinal_data;
};


// # template function for creating the array of windows in the same class type in a desire dictance {  

template<typename windows>
void init_the_array_of_windows (windows input_of_the_windows , windows_info input_windows_info) {
    
    for(int windows_index { 0 }; windows_index < input_of_the_windows->size(); ++ windows_index ) {
        
        (*input_of_the_windows)[windows_index] = CreateWindowEx(0 ,  input_windows_info.windows_class_name , NULL , input_windows_info.windows_style 
            ,input_windows_info.windows_top_x_position + (input_windows_info.windwos_distance_by_x * windows_index ) , 
            input_windows_info.windows_top_y_position + (input_windows_info.windwos_distance_by_y * windows_index) ,
            input_windows_info.windows_width , input_windows_info.windows_height , *input_windows_info.windows_parent, 
            (HMENU)(input_windows_info.first_windows_windows_ctrl_id + windows_index) , input_windows_info.windows_exe_handle , input_windows_info.additinal_data); 
    }
}

// }

void paint_the_static_windows(const HWND* const static_handle_ptr , const COLORREF* const statics_background_color , int fonts_height , int edge_style , 
    const std::wstring* const windoes_text = nullptr , const COLORREF* const statics_text_color = nullptr);

std::wstring* output_windows_text_based_on_the_ctrls_id(int input_ctrls_id);
COLORREF* output_windows_backctround_color_based_on_the_ctrls_id(int input_ctrls_id , COLORREF static_24_color_brushs_handle);
std::wstring* get_wide_string_from_wchars (WCHAR wide_chars []);
void init_mouse_tracker(const HWND* const input_window_handle_ptr , TRACKMOUSEEVENT* const cursor_tracker_ptr);
bool is_hex_digit(wchar_t input_wide_char);

# endif