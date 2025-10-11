# include <array>
# include <cstdint>
# include <unordered_map>
# include <Windows.h>
# include <tchar.h>

# include "constant_rgb_value.hpp"
# include "additinal_function.hpp"


// Define the bitwise buttons text based on its ctrls id {

std::wstring* buttons_text_based_on_its_ctrl_color(int input_ctrls_id) {
    static std::wstring output_wide_string { TEXT("Error!") };

    std::unordered_map<int , std::wstring> ctrl_to_text_map {
        { 24 , TEXT("Set") } , { 25 , TEXT("Reset") } , { 26 , TEXT("Flip") }
    };

    auto text_iterator { ctrl_to_text_map.find(input_ctrls_id) };

    if (text_iterator != ctrl_to_text_map.end() ) {
       output_wide_string = text_iterator->second;
       return &output_wide_string; 
    }

    return &output_wide_string;
}

// }

// Defince the RGB , Binary and Hex static class windows title proc for chaning the appearance {

LRESULT CALLBACK const_static_class_windows_proc(HWND windows_handle , UINT msg_type , WPARAM word_parameter , LPARAM long_parameter) {
    WNDPROC old_static_proc { (WNDPROC)GetProp(windows_handle , _T("static_prop")) };
    static COLORREF* static_24_bit_color_ptr { nullptr };
    
    
    switch (msg_type) {

        case WM_USER : {
            static_24_bit_color_ptr = (COLORREF*)word_parameter;
            std::cout << *static_24_bit_color_ptr << '\n';
            break;
        }

        case WM_PAINT : {

            auto windows_text_ptr { output_windows_text_based_on_the_ctrls_id(GetDlgCtrlID(windows_handle)) };
        
            paint_the_static_windows(&windows_handle , output_windows_backctround_color_based_on_the_ctrls_id(GetDlgCtrlID(windows_handle) , *static_24_bit_color_ptr) , ((GetDlgCtrlID(windows_handle) <= 2)? 20 : 25 )  , EDGE_RAISED ,  windows_text_ptr 
            , (( GetDlgCtrlID(windows_handle) > 2) ? &constant_rgb_values::black_40: &constant_rgb_values::dodger_blue) );

            if (windows_text_ptr) {
                windows_text_ptr->clear();
            }
        
        break;
    }
    
    default: {
        break;
    }
    
}

return CallWindowProc(old_static_proc , windows_handle , msg_type , word_parameter , long_parameter);
}

// }


// # Define 24 static class windows proc for the binary selection  {

LRESULT CALLBACK binary_static_class_windows_proc(HWND windows_handle , UINT msg_type , WPARAM word_parameter , LPARAM long_parameter) {
    HWND parent_window_handle { GetParent(windows_handle) };
    WNDPROC old_binary_static_proc { (WNDPROC)GetProp(windows_handle , _T("Binary")) };
    static std::array<COLORREF , 24> static_background_colors {};
    static std::array<COLORREF , 24> static_text_colors {};
    static std::uint32_t* color_in_24_bit_ptr { nullptr };
    static std::uint32_t users_selected_bit_masks { 0b0000'0000'0000'0000'0000'0000 }; 
    static std::array<std::uint32_t , 24> single_mask {}; 
    static COLORREF static_text_color { constant_rgb_values::dodger_blue };
    static bool is_on_the_rect { false };
    static bool is_right_clicked_hold { false };
    static bool is_mouse_wheel_hold { false };
    TRACKMOUSEEVENT cursor_tracker {};
    init_mouse_tracker(&windows_handle , &cursor_tracker);
    
    switch (msg_type) {
        
        case WM_USER : {
            std::fill(static_background_colors.begin() , static_background_colors.end() , constant_rgb_values::black_40);
            std::fill(static_text_colors.begin() , static_text_colors.end() , constant_rgb_values::dodger_blue);
            color_in_24_bit_ptr = (std::uint32_t*)long_parameter;
            
            for(int mask_index { 0 }; mask_index < 24; ++ mask_index) {
                single_mask[mask_index] = (0b0000'0000'0000'0000'0000'0001 << mask_index);
            }
            
            break;
        }
        
        case WM_USER + 1 : {
            SetWindowLongPtr(parent_window_handle , GWLP_USERDATA , (LONG_PTR)users_selected_bit_masks);
            break;
        }
          
        case WM_PAINT : {
            std::wstring windows_text { ((*color_in_24_bit_ptr & single_mask[ 23 - GetDlgCtrlID(windows_handle)] )? TEXT("1") : TEXT("0") ) };
            
            paint_the_static_windows(&windows_handle , &static_background_colors[GetDlgCtrlID(windows_handle)] , 
            23 , ((users_selected_bit_masks & single_mask[ 23 - GetDlgCtrlID(windows_handle)])? EDGE_SUNKEN : EDGE_RAISED) , &windows_text , &static_text_colors[GetDlgCtrlID(windows_handle)]);
            break;
        }
        
        case WM_MOUSEMOVE : {
            is_on_the_rect = true;
            TrackMouseEvent(&cursor_tracker);
            
            if ((MK_RBUTTON & word_parameter) && (users_selected_bit_masks & single_mask[23 - GetDlgCtrlID(windows_handle)]) ) {
                is_right_clicked_hold  = true;
                users_selected_bit_masks &= ~single_mask[23 - GetDlgCtrlID(windows_handle)]; 
                static_background_colors[GetDlgCtrlID(windows_handle)] = constant_rgb_values::black_40;
            }
            
            else if ((MK_MBUTTON & word_parameter) && !(users_selected_bit_masks & single_mask[23 - GetDlgCtrlID(windows_handle)]))  {
                users_selected_bit_masks |= single_mask[23 - GetDlgCtrlID(windows_handle)]; 
                static_background_colors[GetDlgCtrlID(windows_handle)] = constant_rgb_values::spring_green;
                is_mouse_wheel_hold = true;
            }
            
            else if (MK_LBUTTON & word_parameter) {
                static_background_colors[GetDlgCtrlID(windows_handle)] = constant_rgb_values::steel_blue;
            }
            
            else {
                
                if (static_background_colors[GetDlgCtrlID(windows_handle)] != constant_rgb_values::light_sky_blue) {
                    static_background_colors[GetDlgCtrlID(windows_handle)] = constant_rgb_values::light_sky_blue;
                    static_text_colors[GetDlgCtrlID(windows_handle)] =  constant_rgb_values::black_40;
                }
            }
            
            InvalidateRect(windows_handle , NULL , TRUE);
            
            break;
        }
        
        case WM_MOUSELEAVE : {
            is_on_the_rect = false;
            static_background_colors[GetDlgCtrlID(windows_handle)] = (((users_selected_bit_masks & single_mask[23 - GetDlgCtrlID(windows_handle)]))? constant_rgb_values::spring_green : constant_rgb_values::black_40);
            static_text_colors[GetDlgCtrlID(windows_handle)] = (((users_selected_bit_masks & single_mask[23 - GetDlgCtrlID(windows_handle)]))? constant_rgb_values::black_40 : constant_rgb_values::dodger_blue);
            InvalidateRect(windows_handle , NULL , TRUE);
            break;
        }
        
        case WM_LBUTTONDOWN : {
            static_background_colors[GetDlgCtrlID(windows_handle)] = ((is_on_the_rect) ? constant_rgb_values::steel_blue : constant_rgb_values::black_40);
            static_text_colors[GetDlgCtrlID(windows_handle)] =  constant_rgb_values::black_40;
            InvalidateRect(windows_handle , NULL , TRUE);
            break;
        }
        
        case WM_LBUTTONDBLCLK : {
            static_text_colors[GetDlgCtrlID(windows_handle)] =  constant_rgb_values::black_40;
            static_background_colors[GetDlgCtrlID(windows_handle)] = ((is_on_the_rect) ? constant_rgb_values::steel_blue : constant_rgb_values::black_40);
            InvalidateRect(windows_handle , NULL , TRUE);
            break;
        }
        
        case WM_LBUTTONUP : {
            users_selected_bit_masks ^= single_mask[23 - GetDlgCtrlID(windows_handle)]; 
            static_background_colors[GetDlgCtrlID(windows_handle)] = ((is_on_the_rect) ? constant_rgb_values::light_sky_blue : constant_rgb_values::black_40);
            static_text_colors[GetDlgCtrlID(windows_handle)] =  ((is_on_the_rect) ? constant_rgb_values::black_40 : constant_rgb_values::dodger_blue);
            InvalidateRect(windows_handle , NULL , TRUE);
            break;
        }
        
        
        default : {
            break;
        }
    }
    
    return CallWindowProc(old_binary_static_proc , windows_handle , msg_type , word_parameter , long_parameter);
}

// }


// # Define bitwise buttons pro to  change its color based on users interaction {

LRESULT CALLBACK bitwise_operators_button_proc (HWND windows_handle , UINT msg_type , WPARAM word_parameter , LPARAM long_parameter) {
    WNDPROC old_bitwise_buttons_proc { (WNDPROC)GetProp(windows_handle , _T("bitwise_button")) };
    static COLORREF buttons_background_color { constant_rgb_values::black_40 };
    static COLORREF buttons_text_color { constant_rgb_values::dodger_blue };
    static int font_size { 20 };
    static int buttons_rects_edge_stryle { EDGE_RAISED };
    static bool is_left_clicked { false };
    static int clicked_ctrls_id { -1 };
    TRACKMOUSEEVENT mouse_tracker {};
    init_mouse_tracker(&windows_handle , &mouse_tracker);

    switch (msg_type) {

        case WM_PAINT : {

            if (is_left_clicked) {

                if (GetDlgCtrlID(windows_handle) == clicked_ctrls_id) {
                   buttons_background_color = constant_rgb_values::dodger_blue;
                   buttons_text_color = constant_rgb_values::black_40;
                   font_size = 18;
                   buttons_rects_edge_stryle = EDGE_SUNKEN;
                }
                
                else {
                    buttons_background_color = constant_rgb_values::black_40;
                    buttons_text_color = constant_rgb_values::dodger_blue;
                    font_size = 20;
                    buttons_rects_edge_stryle = EDGE_RAISED;
                }
            }
            
            paint_the_static_windows(&windows_handle , &buttons_background_color , font_size , buttons_rects_edge_stryle , buttons_text_based_on_its_ctrl_color(GetDlgCtrlID(windows_handle)) , &buttons_text_color);
            break;
        }
        
        case WM_MOUSEMOVE : {
            
            if (buttons_background_color != constant_rgb_values::light_sky_blue) {
                buttons_background_color = constant_rgb_values::light_sky_blue;
                buttons_text_color = constant_rgb_values::black_40;
                InvalidateRect(windows_handle , NULL , TRUE);
            }
            
            TrackMouseEvent(&mouse_tracker);
            break;
        }
        
        case WM_MOUSELEAVE : {
            buttons_background_color = constant_rgb_values::black_40;
            buttons_text_color = constant_rgb_values::dodger_blue;
            InvalidateRect(windows_handle , NULL , TRUE);
            break;
        }
        
        case WM_LBUTTONDOWN : {
            font_size = 18;
            buttons_rects_edge_stryle = EDGE_SUNKEN;
            clicked_ctrls_id = GetDlgCtrlID(windows_handle);
            buttons_background_color = constant_rgb_values::dodger_blue;
            buttons_text_color = constant_rgb_values::black_40;
            is_left_clicked = true;
            InvalidateRect(windows_handle , NULL , TRUE);
            break;
        }
        
        case WM_LBUTTONDBLCLK : {
            font_size = 18;
            buttons_rects_edge_stryle = EDGE_SUNKEN;
            clicked_ctrls_id = GetDlgCtrlID(windows_handle);
            buttons_background_color = constant_rgb_values::dodger_blue;
            buttons_text_color = constant_rgb_values::black_40;
            is_left_clicked = true;
            InvalidateRect(windows_handle , NULL , TRUE);
            break;
        }
        
        case WM_LBUTTONUP : {
            font_size = 19;
            buttons_rects_edge_stryle = EDGE_RAISED;
            buttons_background_color = constant_rgb_values::black_40;
            buttons_text_color = constant_rgb_values::dodger_blue;
            is_left_clicked = false;
            InvalidateRect(windows_handle , NULL , TRUE);
            break;
        }
        
        default : {
            break;
        }
    
    }
    
    return CallWindowProc(old_bitwise_buttons_proc , windows_handle , msg_type , word_parameter , long_parameter);
}

// }
