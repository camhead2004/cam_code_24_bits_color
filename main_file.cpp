/*
  project : cam_code_24_bit_color
  describtion : show the 24 bit color in the hex , binary and rgb system 

*/

# include <iostream>
# include <string>
# include <array>
# include <cstdint>
# include <windows.h>
# include <windowsx.h>
# include <commctrl.h>
# include <tchar.h>

# pragma comment (lib , "comctl32.lib")

# include "constant_rgb_value.hpp"
# include "additinal_function.hpp"

// Defince the RGB , Binary and Hex static class windows title proc for chaning the appearance {

LRESULT CALLBACK const_static_class_windows_proc(HWND windows_handle , UINT msg_type , WPARAM word_parameter , LPARAM long_parameter) {
    WNDPROC old_static_proc { (WNDPROC)GetProp(windows_handle , _T("static_prop")) };
    
    switch (msg_type) {
        
        case WM_PAINT : {
            auto windows_text_ptr { output_windows_text_based_on_the_ctrls_id(GetDlgCtrlID(windows_handle)) };
            
        paint_the_static_windows(&windows_handle , output_windows_backctround_color_based_on_the_ctrls_id(GetDlgCtrlID(windows_handle)) , windows_text_ptr 
        , (( GetDlgCtrlID(windows_handle) > 2) ? &constant_rgb_values::black_40: &constant_rgb_values::dodger_blue));
        
        windows_text_ptr->clear();
        break;
    }
    
    default: {
        break;
    }
    
}

return CallWindowProc(old_static_proc , windows_handle , msg_type , word_parameter , long_parameter);
}

// }

LRESULT CALLBACK binary_static_class_windows_proc(HWND windows_handle , UINT msg_type , WPARAM word_parameter , LPARAM long_parameter) {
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
    ZeroMemory(&cursor_tracker , sizeof(cursor_tracker));
    cursor_tracker.cbSize = sizeof(TRACKMOUSEEVENT);
    cursor_tracker.dwFlags = TME_LEAVE;
    cursor_tracker.dwHoverTime = 0;
    cursor_tracker.hwndTrack = windows_handle;
    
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
        
        case WM_PAINT : {
            std::wstring windows_text { ((*color_in_24_bit_ptr & single_mask[ 23 - GetDlgCtrlID(windows_handle)] )? TEXT("1") : TEXT("0") ) };
            paint_the_static_windows(&windows_handle , &static_background_colors[GetDlgCtrlID(windows_handle)] , &windows_text , &static_text_colors[GetDlgCtrlID(windows_handle)]);
            break;
        }
        
        case WM_MOUSEMOVE : {
            is_on_the_rect = true;
            TrackMouseEvent(&cursor_tracker);
            
            if ((MK_RBUTTON & word_parameter) && (static_background_colors[GetDlgCtrlID(windows_handle)] != constant_rgb_values::black_40) ) {
                is_right_clicked_hold  = true;
                users_selected_bit_masks &= ~single_mask[23 - GetDlgCtrlID(windows_handle)]; 
                static_background_colors[GetDlgCtrlID(windows_handle)] = constant_rgb_values::black_40;
            }
            
            else if ((MK_MBUTTON & word_parameter) && (static_background_colors[GetDlgCtrlID(windows_handle)] != constant_rgb_values::spring_green))  {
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


// Defince the base window handle proc {
    
LRESULT CALLBACK main_window_proc(HWND main_window_handle , UINT event_type , WPARAM word_parameter , LPARAM long_parameter) {
    static std::array<HWND , 3> array_of_static_class_titles {};
    static std::array<HWND , 3> array_of_trackbars_static_class_rgb_titel_windows {};
    static std::array<HWND , 3> array_of_trackbar_windows {};
    static std::array<HWND , 3> array_of_trackbars_edits_windows {};
    static std::array<HWND , 3> array_of_static_class_rgb_titles_for_binary {};
    static std::array<HWND , 24> array_of_binary_static_class {};
    static std::uint32_t color_in_24_bit_value {};

    
    switch (event_type) {
        
        case WM_CREATE : {
            LONG_PTR main_windows_style { GetWindowLongPtr(main_window_handle , GWL_STYLE) };
            main_windows_style |= WS_SYSMENU | WS_CAPTION;
            SetWindowLongPtr(main_window_handle , GWL_STYLE , main_windows_style);
            
            // Defince the RGB , Binary and Hex static class windows handle {
                
            windows_info static_class_title_windows {_T("Static") , WS_CHILD | WS_VISIBLE | WS_BORDER | SS_NOTIFY , 0 , 230 , 32 , 10 , 720 , 27 , &main_window_handle , 0 , ((LPCREATESTRUCT)long_parameter)->hInstance , NULL};
            init_the_array_of_windows(&array_of_static_class_titles , static_class_title_windows);
            subclassed_array_of_windows_to_the_proc(&array_of_static_class_titles , _T("static_prop") , (LONG_PTR)const_static_class_windows_proc);
            
            // }
            
            
            // Defince trackbars Red Green Blue static class windows {
                
            static_class_title_windows.first_windows_windows_ctrl_id = 3;
            static_class_title_windows.windwos_distance_by_x = 0;
            static_class_title_windows.windwos_distance_by_y = 55;
            static_class_title_windows.windows_top_y_position = 60;
            static_class_title_windows.windows_width = 100;
            static_class_title_windows.windows_height = 45;
            init_the_array_of_windows(&array_of_trackbars_static_class_rgb_titel_windows , static_class_title_windows);
            subclassed_array_of_windows_to_the_proc(&array_of_trackbars_static_class_rgb_titel_windows, _T("static_prop") , (LONG_PTR)const_static_class_windows_proc);
            
            // }
            
            
            // # Define the rgb trackbars  
            
            windows_info rgb_trackbars {_T("msctls_trackbar32") ,  WS_CHILD | WS_VISIBLE | WS_BORDER | TBS_HORZ | TBS_BOTH | TBS_AUTOTICKS | TBS_ENABLESELRANGE, 0 , 55 , 135 , 60 , 545 , 45 , &main_window_handle , 0 , 
            ((LPCREATESTRUCT)long_parameter)->hInstance , NULL};
            
            init_the_array_of_windows(&array_of_trackbar_windows , rgb_trackbars );
            
            for(int trackbar_handle_index { 0 }; trackbar_handle_index < 3; ++ trackbar_handle_index) {
                SendMessage(array_of_trackbar_windows[trackbar_handle_index] , TBM_SETRANGE , TRUE , MAKEWPARAM(0 , 255));
                SendMessage(array_of_trackbar_windows[trackbar_handle_index] , TBM_SETTICFREQ , 51 , TRUE);
            }
                
            // }
            
            // # Define trackbars edits handle and change it font styles {  
              
                
            windows_info trackbars_edits_handle {_T("Edit") , WS_CHILD | WS_VISIBLE | WS_BORDER | ES_NUMBER , 0 , 55 , 680 , 60 , 70 , 45 , &main_window_handle , 0 , 
            ((LPCREATESTRUCT)long_parameter)->hInstance , NULL};
            
            init_the_array_of_windows(&array_of_trackbars_edits_windows , trackbars_edits_handle);
            HFONT track_bars_edits_font_style { CreateFont( 33 , 0 , 0 , 0 , 1000 , FALSE , FALSE , FALSE , DEFAULT_CHARSET , OUT_DEFAULT_PRECIS , CLIP_DEFAULT_PRECIS , CLEARTYPE_QUALITY , DEFAULT_PITCH , _T("Arial")) };
            
            for(int edits_index { 0 }; edits_index < 3; ++ edits_index) {
                SendMessage(array_of_trackbars_edits_windows[edits_index] , WM_SETFONT , (WPARAM)track_bars_edits_font_style , TRUE);
                SetWindowText(array_of_trackbars_edits_windows[edits_index] , _T("0") );
            }
            
            // }

            // # Define rgb title handle for the binary a {
            
            windows_info static_class_rgb_title_windows_style_for_binary {_T("Static") , WS_CHILD | WS_VISIBLE | WS_BORDER | SS_NOTIFY , 240 , 0 , 32 , 290 , 240 , 30 , &main_window_handle , 3 , ((LPCREATESTRUCT)long_parameter)->hInstance , NULL};
            init_the_array_of_windows(&array_of_static_class_rgb_titles_for_binary, static_class_rgb_title_windows_style_for_binary);
            subclassed_array_of_windows_to_the_proc(&array_of_static_class_rgb_titles_for_binary, _T("static_prop") , (LONG_PTR)const_static_class_windows_proc);
            
            // }
            
            
            windows_info binary_static_class_windows_style {_T("Static") , WS_CHILD | WS_VISIBLE | WS_BORDER | SS_NOTIFY , 30 , 0 , 32 , 320 , 30 , 30 , &main_window_handle , 0 , ((LPCREATESTRUCT)long_parameter)->hInstance , NULL};
            init_the_array_of_windows(&array_of_binary_static_class, binary_static_class_windows_style);
            subclassed_array_of_windows_to_the_proc(&array_of_binary_static_class , _T("binary") , (LONG_PTR)binary_static_class_windows_proc);
            SendMessage(array_of_binary_static_class[0] , WM_USER , NULL , (LPARAM)&color_in_24_bit_value);
             
            
              break;
            }

            
            // # Change the thums rects background color {
                
            case WM_NOTIFY : {
                LPNMHDR commen_ctrl_massage_struct { (LPNMHDR)long_parameter };
                
                if (commen_ctrl_massage_struct->code == NM_CUSTOMDRAW) {
                    LPNMCUSTOMDRAW commen_ctrl_draw_struct { (LPNMCUSTOMDRAW)long_parameter };
                    
                    switch (commen_ctrl_draw_struct->dwDrawStage) {
                        
                        case CDDS_PREPAINT : {
                            return CDRF_NOTIFYITEMDRAW;
                        }
                        
                        case CDDS_ITEMPREPAINT : {
                            
                            switch (commen_ctrl_draw_struct->dwItemSpec) {
                                
                                case TBCD_THUMB : {
                                    HDC thums_device_context { commen_ctrl_draw_struct->hdc };
                                    RECT thums_rect { commen_ctrl_draw_struct->rc };
                                    HBRUSH trackbars_thums_brush { CreateSolidBrush(constant_rgb_values::black_40) };
                                    HBRUSH trackbars_thums_rect_brush { CreateSolidBrush(constant_rgb_values::light_sky_blue) };
                                    FillRect(thums_device_context , &thums_rect , trackbars_thums_brush);
                                    DrawEdge(thums_device_context , &thums_rect , EDGE_RAISED , BF_RECT);
                                    FrameRect(thums_device_context , &thums_rect , trackbars_thums_rect_brush); 
                                    DeleteObject(trackbars_thums_brush);
                                    DeleteObject(trackbars_thums_rect_brush);
                                    return CDRF_SKIPDEFAULT;
                                }
                            }
                            
                            break;
                        }
                    }
                }
                
                break;
            }
            
            // }

            // # Change the trackbars thum and its edit content based on the thums position {
            
            case WM_HSCROLL : {
                HWND scrolled_trackbar_handle { (HWND)long_parameter };
                auto current_trackbar_pos { SendMessage(scrolled_trackbar_handle , TBM_GETPOS , NULL , NULL) };
                std::wstring current_trackbar_pos_in_wide_string { std::to_wstring(current_trackbar_pos) };
                SetWindowText(array_of_trackbars_edits_windows[GetDlgCtrlID(scrolled_trackbar_handle)] , current_trackbar_pos_in_wide_string.c_str());
                SendMessage(scrolled_trackbar_handle , TBM_SETSEL , TRUE , MAKELPARAM(0 , current_trackbar_pos));
              //  InvalidateRect(array_of_trackbar_windows[GetDlgCtrlID(scrolled_trackbar_handle)] , NULL , FALSE);
                SendMessage(main_window_handle , WM_USER , NULL , NULL);
                break;
            }

            // }
            
            // # Change the trackbars static class background color {
                
            case WM_CTLCOLORSTATIC : {
                HWND static_handle { (HWND)long_parameter };
                WCHAR static_class_type [256];
                GetClassName(static_handle , static_class_type , 256);
                auto class_name_in_wide_string { get_wide_string_from_wchars(static_class_type) };
                
                if (*class_name_in_wide_string == TEXT("msctls_trackbar32")) {
                    static HBRUSH trackbar_background_bursh_handle {};
                    HDC trackbar_background_device_context_handle { (HDC)word_parameter };

                    if (trackbar_background_bursh_handle) {
                        DeleteObject(trackbar_background_bursh_handle);
                    }

                    trackbar_background_bursh_handle = CreateSolidBrush(constant_rgb_values::dodger_blue);
                    SetBkMode(trackbar_background_device_context_handle , OPAQUE);
                    SetBkColor(trackbar_background_device_context_handle , constant_rgb_values::dodger_blue);
                    class_name_in_wide_string->clear();
                    return (LRESULT)trackbar_background_bursh_handle;
                } 
                
                class_name_in_wide_string->clear();
                break;
            }
            
            // }

            
            case WM_CTLCOLOREDIT : {
                HWND edits_handle { (HWND)long_parameter };
                HDC edits_device_context_handle { (HDC)word_parameter };
                static HBRUSH edits_background_brush_handle {};
                static HBRUSH edits_rects_brush_handle {};
                RECT edits_rect {};
                
                if (!GetClientRect(edits_handle , &edits_rect)) {
                   std::cout << "Error at getting the edits rect " << '\n';
                }

                if (edits_background_brush_handle || edits_rects_brush_handle) {
                    DeleteObject(edits_background_brush_handle);
                    DeleteObject(edits_rects_brush_handle);
                }

                edits_background_brush_handle = CreateSolidBrush(constant_rgb_values::black_40);
                edits_rects_brush_handle = CreateSolidBrush(constant_rgb_values::dodger_blue);
                DrawEdge(edits_device_context_handle , &edits_rect , EDGE_RAISED , BF_RECT);
                FrameRect(edits_device_context_handle , &edits_rect , edits_rects_brush_handle);
                SetBkMode(edits_device_context_handle , TRANSPARENT);    
                SetBkColor(edits_device_context_handle , constant_rgb_values::black_40);
                SetTextColor(edits_device_context_handle , constant_rgb_values::dodger_blue);    
                return(LRESULT)edits_background_brush_handle;
            }
            
            // }
            
            case WM_MOVE : {
                InvalidateRect(main_window_handle , NULL , TRUE);
                break;
            }
            
            case WM_USER : {
                std::cout << "WM_USER " << '\n'; 
                break;
            }

            case WM_COMMAND : {
                
                // # Change trackbars thum position based on its edits content {

                if (HIWORD(word_parameter) == EN_CHANGE) {
                    auto windows_lenght { GetWindowTextLength(array_of_trackbars_edits_windows[LOWORD(word_parameter)]) + 1 };
                    WCHAR* edits_text_content { new WCHAR[windows_lenght] };
                    GetWindowText(array_of_trackbars_edits_windows[LOWORD(word_parameter)] , edits_text_content , windows_lenght);
                    auto new_value_in_wide_string_ptr { get_wide_string_from_wchars(edits_text_content) };
                    int new_trackbars_thum_position { ((!new_value_in_wide_string_ptr->empty()) ? std::stoi(*new_value_in_wide_string_ptr ) : 0) };
                    
                    if (new_trackbars_thum_position <= 255 && new_trackbars_thum_position >=0) {
                        SendMessage(array_of_trackbar_windows[LOWORD(word_parameter)] , TBM_SETPOS , TRUE , new_trackbars_thum_position);
                        SendMessage(array_of_trackbar_windows[LOWORD(word_parameter)] , TBM_SETSEL , TRUE , MAKELPARAM(0 , new_trackbars_thum_position));
                        InvalidateRect(array_of_trackbar_windows[LOWORD(word_parameter)] , NULL , TRUE);
                    }
                    
                    new_value_in_wide_string_ptr->clear();
                    SendMessage(main_window_handle , WM_USER , NULL , NULL);
                    delete[]edits_text_content;
                }

                break;
            }

            // }

            case WM_DESTROY : {
                ExitProcess(0);
                break;
            }

            default : {
                // return to default window in the unhandle massage {
                return DefWindowProc(main_window_handle , event_type , word_parameter , long_parameter);
                // }
            }
    }

    return 0;
}

// }

// define and register the main window class in the system operation and get its massages {
void define_class_and_the_show_the_main_window () {
   WNDCLASS window_class_setting {};
   window_class_setting.lpfnWndProc = main_window_proc;
   window_class_setting.hInstance = GetModuleHandle(NULL);
   window_class_setting.lpszClassName = TEXT("Main");
   window_class_setting.hbrBackground = CreateSolidBrush(constant_rgb_values::black_40);
   window_class_setting.hCursor = LoadCursor(NULL , IDC_ARROW);
   RegisterClass(&window_class_setting);
   HWND main_window_handle { CreateWindowEx( 0 , window_class_setting.lpszClassName , TEXT("cam_code_24_bit_color") , WS_OVERLAPPED| WS_VISIBLE | WS_BORDER , 0 , 0 , 800 , 650 , NULL , NULL , window_class_setting.hInstance, NULL) };
   MSG windows_massage {};
   ShowWindow(main_window_handle , SW_SHOW);

   while(true) {
      
      while(GetMessage(&windows_massage , main_window_handle , 0 , 0)) {
            TranslateMessage(&windows_massage);
            DispatchMessage(&windows_massage);
      }
   }


}

// }

int main() {
    define_class_and_the_show_the_main_window();

    return 0;
}