# include <iostream>
# include <unordered_map> 
# include <windows.h>
# include <windowsx.h>
# include <tchar.h>

# include "constant_rgb_value.hpp"

// # function to detect the cursors leaving in the specific rect value {

void init_mouse_tracker(const HWND* const input_window_handle_ptr , TRACKMOUSEEVENT* const cursor_tracker_ptr) {
   ZeroMemory(cursor_tracker_ptr , sizeof(*cursor_tracker_ptr));
   cursor_tracker_ptr->cbSize = sizeof(TRACKMOUSEEVENT);
   cursor_tracker_ptr->dwFlags = TME_LEAVE;
   cursor_tracker_ptr->dwHoverTime = 0;
   cursor_tracker_ptr->hwndTrack = *input_window_handle_ptr;
}

// }

// # funtion for subclassing a window handle to a custom proc {

void subclassed_array_of_windows_to_proc_window(const HWND* const windows_handle_ptr , LPCWSTR prop_id  , LONG_PTR windows_proc) {
   WNDPROC old_windows_proc { (WNDPROC)SetWindowLongPtr(*windows_handle_ptr , GWLP_WNDPROC , windows_proc) };
   SetProp(*windows_handle_ptr , prop_id , (HANDLE)windows_proc);
}


// }

// # Change all the static class windows to the apps color theme {

void paint_the_static_windows(const HWND* const static_handle_ptr , const COLORREF* const statics_background_color , int fonts_height , int edge_style , 
    const std::wstring* const windoes_text = nullptr , const COLORREF* const statics_text_color = nullptr) {
        
   PAINTSTRUCT paint_info {}; 
   HDC statics_device_context_handle { BeginPaint(*static_handle_ptr , &paint_info) };
   HBRUSH static_window_backgrounds_brush { CreateSolidBrush(*statics_background_color) };
   HBRUSH static_window_rects_brush { CreateSolidBrush(constant_rgb_values::light_sky_blue) };
   FillRect(statics_device_context_handle , &paint_info.rcPaint , static_window_backgrounds_brush);
   DrawEdge(statics_device_context_handle , &paint_info.rcPaint , edge_style , BF_RECT);
   FrameRect(statics_device_context_handle , &paint_info.rcPaint , static_window_rects_brush);

   if (windoes_text) {
       HFONT static_windwos_font_style { CreateFont(fonts_height , 0 , 0 , 0 , 1000 , FALSE , FALSE , FALSE , DEFAULT_CHARSET , OUT_DEFAULT_PRECIS , CLIP_DEFAULT_PRECIS , CLEARTYPE_QUALITY , DEFAULT_PITCH , _T("Arial")) };
       SelectObject(statics_device_context_handle , static_windwos_font_style);
       SetBkMode(statics_device_context_handle , TRANSPARENT);
       SetTextColor(statics_device_context_handle , *statics_text_color);
       DrawText(statics_device_context_handle , windoes_text->c_str() , -1 , &paint_info.rcPaint , DT_SINGLELINE | DT_CENTER | DT_VCENTER);
       DeleteObject(static_windwos_font_style);
   }

   DeleteObject(static_window_backgrounds_brush);
   DeleteObject(static_window_rects_brush);
   EndPaint(*static_handle_ptr , &paint_info);
}

// }


std::wstring* output_windows_text_based_on_the_ctrls_id(int input_ctrls_id) {
    static std::wstring outputs_text {};

    std::unordered_map<int , std::wstring> ctrl_to_text_map {
        { 0 , TEXT("RGB") } , { 1 , TEXT("Binary") } , { 2 , TEXT("Hexadcimal") } , 
        { 3 , TEXT("Red") } , { 4 , TEXT("Green") } , { 5 , TEXT("Blue") } , { -1 , TEXT("#") }
    };

    auto text_iterator { ctrl_to_text_map.find(input_ctrls_id) };

    if (text_iterator != ctrl_to_text_map.end()) {
        outputs_text = text_iterator->second; 
        return &outputs_text;
    }
    
    return nullptr;
}


COLORREF* output_windows_backctround_color_based_on_the_ctrls_id(int input_ctrls_id , COLORREF static_24_color_brushs_handle) {
    static COLORREF outputs_rgb_values {};

    std::unordered_map<int , COLORREF> ctrl_to_rgb_map {
        { 0 , constant_rgb_values::black_40 } , { 1 ,  constant_rgb_values::black_40 } , { 2 ,  constant_rgb_values::black_40 } , 
        { 3 ,  constant_rgb_values::red } , { 4 ,  constant_rgb_values::green } , { 5 ,  constant_rgb_values::blue } , { -1 , constant_rgb_values::black_40 } , {-2 , static_24_color_brushs_handle}
    };

    auto rgb_iterator { ctrl_to_rgb_map.find(input_ctrls_id) };

    if (rgb_iterator != ctrl_to_rgb_map.end()) {
        outputs_rgb_values = rgb_iterator->second;
        return &outputs_rgb_values;
    }
    
    return nullptr;
}

// # function for getting the wide string type from array of chars { 

std::wstring* get_wide_string_from_wchars (WCHAR wide_chars []) {
    static std::wstring output_wide_string {};

    for(int w_char_index { 0 }; wide_chars[w_char_index] != '\0'; ++ w_char_index) {
      output_wide_string.push_back(wide_chars[w_char_index]);
    }

    return &output_wide_string;
}

// }



bool is_hex_digit(wchar_t input_wide_char) {

    switch(input_wide_char) {

        case TEXT('0') :
        case TEXT('1') :
        case TEXT('2') :
        case TEXT('3') :
        case TEXT('4') :
        case TEXT('5') :
        case TEXT('6') :
        case TEXT('7') :
        case TEXT('8') :
        case TEXT('9') :
        case TEXT('A') :
        case TEXT('B') :
        case TEXT('C') :
        case TEXT('D') :
        case TEXT('E') :
        case TEXT('F') :
          return true;


        default :
          return false;

    }

    return false;
}
