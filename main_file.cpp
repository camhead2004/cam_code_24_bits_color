/*
  project : cam_code_24_bit_color
  describtion : show the 24 bit color in the hex , binary and rgb system 

*/

# include <iostream>
# include <string>
# include <array>
# include <cstdint>
# include <algorithm>
# include <sstream>
# include <windows.h>
# include <windowsx.h>
# include <commctrl.h>
# include <tchar.h>

# pragma comment (lib , "comctl32.lib")

# include "constant_rgb_value.hpp"
# include "additinal_function.hpp"
# include "static_binary_windows.hpp"
# include "resource.hpp"

// Define hexs edits proc for getting users value in run time and avoid the possiable invalid value {

LRESULT CALLBACK hex_edits_proc(HWND window_handle , UINT msg_type , WPARAM word_parameter , LPARAM long_parameter) {
    WNDPROC old_edits_hex_proc { (WNDPROC)GetProp(window_handle , _T("hex_prop")) };

    switch(msg_type) {

        case WM_KEYUP : {
            static std::uint32_t hex_value_from_hexs_edits {};
            int sels_start {};
            int sels_end {};
            HWND parent_window_handle { GetParent(window_handle) };
            auto hexs_edits_lenght { GetWindowTextLength(window_handle) + 1 };
            WCHAR* edits_content { new WCHAR[hexs_edits_lenght] };
            GetWindowText(window_handle , edits_content , hexs_edits_lenght);
            auto windows_text_in_wide_string_type { get_wide_string_from_wchars(edits_content) };

            windows_text_in_wide_string_type->erase(std::remove_if(windows_text_in_wide_string_type->begin() , windows_text_in_wide_string_type->end() , [](wchar_t input_wide_char){ return !is_hex_digit(input_wide_char);}) 
            , windows_text_in_wide_string_type->end());
            
            while(windows_text_in_wide_string_type->size() > 6) {
                windows_text_in_wide_string_type->pop_back();
            }
            
            SendMessage(window_handle , EM_GETSEL , (WPARAM)&sels_start , (LPARAM)&sels_end);
            SetWindowText(window_handle , windows_text_in_wide_string_type->c_str());
            SendMessage(window_handle , EM_SETSEL , sels_start , sels_end);
            
            while (windows_text_in_wide_string_type->size() < 6) {
                windows_text_in_wide_string_type->push_back(TEXT('0'));
            }

            hex_value_from_hexs_edits = std::stoul(*windows_text_in_wide_string_type , nullptr , 16);
            SendMessage(parent_window_handle , WM_USER + 1 , NULL , (LPARAM)&hex_value_from_hexs_edits);
            windows_text_in_wide_string_type->clear();
            delete[]edits_content;
            break;
        }
    }


    return CallWindowProc(old_edits_hex_proc , window_handle , msg_type , word_parameter , long_parameter);
}

// }

// Defince the base window handle proc {
    
LRESULT CALLBACK main_window_proc(HWND main_window_handle , UINT event_type , WPARAM word_parameter , LPARAM long_parameter) {
    static std::array<HWND , 2> array_of_static_class_titles {};
    static std::array<HWND , 3> array_of_trackbars_static_class_rgb_titel_windows {};
    static std::array<HWND , 3> array_of_trackbar_windows {};
    static std::array<HWND , 3> array_of_trackbars_edits_windows {};
    static std::array<HWND , 3> array_of_static_class_rgb_titles_for_binary {};
    static std::array<HWND , 24> array_of_binary_static_class {};
    static std::uint32_t color_in_24_bit_value {};
    static std::uint32_t* users_selected_bitmasks_ptr {};
    static std::array<std::uint32_t , 24> single_bit_masks {};
    static std::array<HWND , 3> array_of_bitwise_operators_button {};
    static std::array<HWND , 1> static_class_hex_titel_window_handle {};
    static std::array<HWND , 1> static_class_hex_logo_window_handle {};
    static std::array<HWND , 1> edit_class_hexs_window_handle {};
    static std::uint32_t* hex_edits_value_ptr {};
    static std::array<std::uint8_t , 3> array_of_rgb_values {0 , 0 , 0};
    static bool is_hex_edit_change { false };
    static std::array<HWND , 1> static_24_bit_color_window_handle {};
    static COLORREF static_24_bit_rgb_value { RGB(0 , 0 , 0) };
    
    switch (event_type) {
        
            case WM_CREATE : {
                // # change the mains windows style { 

                LONG_PTR main_windows_style { GetWindowLongPtr(main_window_handle , GWL_STYLE) };
                main_windows_style |= WS_SYSMENU | WS_CAPTION;
                SetWindowLongPtr(main_window_handle , GWL_STYLE , main_windows_style);

                // }

                for (int bit_masks { 0 }; bit_masks < 24; ++ bit_masks) {
                    single_bit_masks[bit_masks] = (0b0000'0000'0000'0000'0000'0001 << bit_masks); 
                }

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
                
                // # Defince the 24 static class windows for the 24 bit color representation {
                    
                windows_info binary_static_class_windows_style {_T("Static") , WS_CHILD | WS_VISIBLE | WS_BORDER | SS_NOTIFY , 30 , 0 , 32 , 320 , 30 , 30 , &main_window_handle , 0 , ((LPCREATESTRUCT)long_parameter)->hInstance , NULL};
                init_the_array_of_windows(&array_of_binary_static_class, binary_static_class_windows_style);
                subclassed_array_of_windows_to_the_proc(&array_of_binary_static_class , _T("binary") , (LONG_PTR)binary_static_class_windows_proc);
                SendMessage(array_of_binary_static_class[0] , WM_USER , 0 , (LPARAM)&color_in_24_bit_value);
                SendMessage(array_of_binary_static_class[0] , WM_USER + 1 , 0 , 0);
                
                // }
                
                // # Defince bitwise buttons handle {
                    
                windows_info button_class_bitwise_windows_style {_T("Button") , WS_CHILD | WS_VISIBLE | WS_BORDER | BS_PUSHBOX  , 130 , 0 , 212 , 390  , 100 , 30 , &main_window_handle , 24 , ((LPCREATESTRUCT)long_parameter)->hInstance , NULL};
                init_the_array_of_windows(&array_of_bitwise_operators_button, button_class_bitwise_windows_style);
                subclassed_array_of_windows_to_the_proc(&array_of_bitwise_operators_button , _T("bitwise_button") , (LONG_PTR)bitwise_operators_button_proc);
                
                // }
                
                // # Define the hex title , hex logo and hexs edits handle {

                windows_info static_class_hex_style {_T("Static") , WS_CHILD | WS_VISIBLE | WS_BORDER , 0 , 0 , 27 , 470 , 155 , 30 , &main_window_handle , 2 , ((LPCREATESTRUCT)long_parameter)->hInstance , NULL};
                init_the_array_of_windows(&static_class_hex_titel_window_handle, static_class_hex_style);
                subclassed_array_of_windows_to_the_proc(&static_class_hex_titel_window_handle , _T("static_prop") , (LONG_PTR)const_static_class_windows_proc);
                static_class_hex_style.windows_top_y_position = 530;
                static_class_hex_style.windows_width = 35;
                static_class_hex_style.windows_height = 35;
                static_class_hex_style.first_windows_windows_ctrl_id = -1;
                init_the_array_of_windows(&static_class_hex_logo_window_handle, static_class_hex_style);
                subclassed_array_of_windows_to_the_proc(&static_class_hex_logo_window_handle , _T("static_prop") , (LONG_PTR)const_static_class_windows_proc);
                windows_info hexs_edits_class_style {_T("Edit") , WS_CHILD | WS_VISIBLE | WS_BORDER | ES_LEFT | ES_UPPERCASE , 0 , 0 , 70 , 530 , 110 , 35 , &main_window_handle , 3 , ((LPCREATESTRUCT)long_parameter)->hInstance , NULL};
                init_the_array_of_windows(&edit_class_hexs_window_handle, hexs_edits_class_style);
                HFONT hexs_edit_font_style { CreateFont( 27 , 10 , 0 , 0 , 1200 , FALSE , FALSE , FALSE , DEFAULT_CHARSET , OUT_DEFAULT_PRECIS , CLIP_DEFAULT_PRECIS , CLEARTYPE_QUALITY , DEFAULT_PITCH , _T("Arial")) };
                SendMessage(edit_class_hexs_window_handle[0] , WM_SETFONT , (WPARAM)hexs_edit_font_style , TRUE);
                subclassed_array_of_windows_to_the_proc(&edit_class_hexs_window_handle , _T("hex_prop") , (LONG_PTR)hex_edits_proc);
                
                //}

                // # Define a static window to show users selected rgb value { 
                
                static_class_hex_style.windows_top_y_position = 470;
                static_class_hex_style.windows_top_x_position = 240;
                static_class_hex_style.windows_width = 512;
                static_class_hex_style.windows_height = 97;
                static_class_hex_style.first_windows_windows_ctrl_id = -2;
                init_the_array_of_windows(&static_24_bit_color_window_handle , static_class_hex_style);
                subclassed_array_of_windows_to_the_proc(&static_24_bit_color_window_handle  , _T("static_prop") , (LONG_PTR)const_static_class_windows_proc);
                SendMessage(static_24_bit_color_window_handle[0] , WM_USER , (WPARAM)&static_24_bit_rgb_value , 0);

                // }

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
                auto current_trackbar_pos { SendMessage(scrolled_trackbar_handle , TBM_GETPOS , 0 , 0) };
                array_of_rgb_values[GetDlgCtrlID(scrolled_trackbar_handle)] = static_cast<std::uint8_t>(current_trackbar_pos);
                std::wstring current_trackbar_pos_in_wide_string { std::to_wstring(current_trackbar_pos) };
                SetWindowText(array_of_trackbars_edits_windows[GetDlgCtrlID(scrolled_trackbar_handle)] , current_trackbar_pos_in_wide_string.c_str());
                SendMessage(scrolled_trackbar_handle , TBM_SETSEL , TRUE , MAKELPARAM(0 , current_trackbar_pos));
                SendMessage(main_window_handle , WM_USER , (WPARAM)1 , 0);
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


            // # Change all edit class windows to apps color theme
            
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


            // Change the the hex , trackbars thum , trackbars edit and the hex based on users interaction at the run time {


            case WM_USER + 1 : {
                hex_edits_value_ptr = (std::uint32_t*)long_parameter;
                color_in_24_bit_value = *hex_edits_value_ptr; 
                
                for(int rgb_index { 0 }; rgb_index < array_of_rgb_values.size(); ++ rgb_index) {
                    is_hex_edit_change = true;
                    std::uint8_t new_rgb_value { static_cast<std::uint8_t>(((*hex_edits_value_ptr & (0b1111'1111'0000'0000'0000'0000 >> (8 * rgb_index) )) >> (16 - (8 * rgb_index)))) };
                    array_of_rgb_values[ rgb_index ] = new_rgb_value; 
                    std::wstring new_trackbar_edits_value_in_wide_string { std::to_wstring(new_rgb_value) };
                    SetWindowText(array_of_trackbars_edits_windows[rgb_index] , new_trackbar_edits_value_in_wide_string.c_str());
                }

                for(int static_binary_index { 0 }; static_binary_index < 24; ++static_binary_index) {
                    InvalidateRect(array_of_binary_static_class[static_binary_index] , NULL , FALSE);
                }

                static_24_bit_rgb_value = RGB(array_of_rgb_values[ 0 ] , array_of_rgb_values[ 1 ] , array_of_rgb_values[ 2 ]);
                InvalidateRect(static_24_bit_color_window_handle[ 0 ] , NULL , TRUE);
                
                break;
            }
            
            case WM_USER : {
                
               std::wstring new_hex_value_in_wide_string {};

                for(int rgb_index { 0 }; rgb_index < array_of_rgb_values.size(); ++ rgb_index) {
                    
                    if ((int)word_parameter != 1) {
                       SendMessage(array_of_trackbar_windows[rgb_index] , TBM_SETPOS , TRUE , (LPARAM)array_of_rgb_values[rgb_index]);                         
                       SendMessage(array_of_trackbar_windows[rgb_index] , TBM_SETSEL , TRUE , MAKELPARAM(0  , array_of_rgb_values[rgb_index]));
                       std::wstring new_trackbars_edit_value { std::to_wstring( static_cast<int>(array_of_rgb_values[rgb_index])) };
                       SetWindowText(array_of_trackbars_edits_windows[ rgb_index ] , new_trackbars_edit_value.c_str());
                    }

                    else if ((int)word_parameter != 2) {
                       color_in_24_bit_value = RGB(static_cast<int>(array_of_rgb_values[2] ) , static_cast<int>( array_of_rgb_values[1] ) , static_cast<int>( array_of_rgb_values[0]));
                       static int new_red_value { 0 };
                       static int new_green_value { 0 };
                       static int new_blue_value { 0 };
                        
                       if (static_cast<int>(array_of_rgb_values[ 0 ]) != new_red_value) {
                        
                           for(int bit_index { 0 }; bit_index < 8; ++ bit_index) {
                              InvalidateRect(array_of_binary_static_class[bit_index] , NULL , TRUE);
                           }

                           new_red_value = array_of_rgb_values[ 0 ];
                       }
                       
                       else if (static_cast<int>(array_of_rgb_values[ 1 ]) != new_green_value) {
                        
                           for(int bit_index { 8 }; bit_index < 16; ++ bit_index) {
                              InvalidateRect(array_of_binary_static_class[bit_index] , NULL , TRUE);
                           }

                           new_green_value = array_of_rgb_values[ 1 ];
                       }
                       
                       else if (static_cast<int>(array_of_rgb_values[ 2 ]) != new_blue_value) {
    
                           for(int bit_index { 16 }; bit_index < 24; ++ bit_index) {
                              InvalidateRect(array_of_binary_static_class[bit_index] , NULL , TRUE);
                           }

                           new_blue_value = array_of_rgb_values[ 2 ];
                       }

                    }


                    std::wstringstream wide_string_stream;
                    wide_string_stream << std::hex << array_of_rgb_values[rgb_index]; 
                    std::wstring rgb_value_in_wide_string { wide_string_stream.str() };
                    
                    if (rgb_value_in_wide_string.size() == 1) {
                        rgb_value_in_wide_string.insert(rgb_value_in_wide_string.begin() , TEXT('0'));
                    }
                    
                    for(int char_index { 0 }; char_index < rgb_value_in_wide_string.size(); ++ char_index) {
                        new_hex_value_in_wide_string.push_back(rgb_value_in_wide_string[char_index]);
                    }

                    SetWindowText(edit_class_hexs_window_handle[0] , new_hex_value_in_wide_string.c_str());

                    static_24_bit_rgb_value = RGB(array_of_rgb_values[ 0 ] , array_of_rgb_values[ 1 ] , array_of_rgb_values[ 2 ]);
                    InvalidateRect(static_24_bit_color_window_handle[ 0 ] , NULL , TRUE);
                }

                break;
            }

            // }

            case WM_COMMAND : {
                
                // # Change trackbars thum position based on its edits content {

                if (HIWORD(word_parameter) == EN_CHANGE) {

                    if (LOWORD(word_parameter) < 3) {
                        auto windows_lenght { GetWindowTextLength(array_of_trackbars_edits_windows[LOWORD(word_parameter)]) + 1 };
                        WCHAR* edits_text_content { new WCHAR[windows_lenght] };
                        GetWindowText(array_of_trackbars_edits_windows[LOWORD(word_parameter)] , edits_text_content , windows_lenght);
                        std::wstring new_value_in_wide_string {};
                        
                        for(int wchar_index { 0 }; edits_text_content[wchar_index] != 0; ++ wchar_index) {
                           new_value_in_wide_string.push_back(edits_text_content[wchar_index]); 
                        }

                        int new_trackbars_thum_position { ((!new_value_in_wide_string.empty()) ? std::stoi(new_value_in_wide_string) : 0) };
                        
                        if (new_trackbars_thum_position <= 255 && new_trackbars_thum_position >= 0) {
                            SendMessage(array_of_trackbar_windows[LOWORD(word_parameter)] , TBM_SETPOS , TRUE , new_trackbars_thum_position);
                            SendMessage(array_of_trackbar_windows[LOWORD(word_parameter)] , TBM_SETSEL , TRUE , MAKELPARAM(0 , new_trackbars_thum_position));
                            InvalidateRect(array_of_trackbar_windows[LOWORD(word_parameter)] , NULL , TRUE);
                            
                            if (!is_hex_edit_change) {
                                array_of_rgb_values[LOWORD(word_parameter)] = static_cast<std::uint8_t>(new_trackbars_thum_position);
                                SendMessage(main_window_handle , WM_USER , (WPARAM)1 , 0);
                            }

                            is_hex_edit_change = false;
                        }
                        
                        delete[]edits_text_content;
                    }

                    // }
                }


                
                if (HIWORD(word_parameter) == BN_CLICKED && LOWORD(word_parameter) <= 26 && LOWORD(word_parameter) >= 24) {
                    SendMessage(array_of_binary_static_class[0] , WM_USER + 1 , 0 , 0);
                    auto users_selected_bit_masks { GetWindowLong(main_window_handle , GWLP_USERDATA) };

                    switch (LOWORD(word_parameter)) {
                        case 24 : {
                            color_in_24_bit_value |= users_selected_bit_masks;
                            break;
                        }
                        
                        case 25 : {
                            color_in_24_bit_value &= ~users_selected_bit_masks;
                            break;
                        }
                        
                        case 26 : {
                            color_in_24_bit_value ^= users_selected_bit_masks;
                            break;
                        }                        
                    }   
                    
                    for(int single_bit_masks_index { 0 }; single_bit_masks_index < 24; ++single_bit_masks_index) {
                        
                        if (users_selected_bit_masks & single_bit_masks[single_bit_masks_index]) {
                            InvalidateRect(array_of_binary_static_class[23 - single_bit_masks_index] , NULL , TRUE);
                        }
                    }

                    for(int rgb_index { 0 }; rgb_index < array_of_rgb_values.size(); ++ rgb_index) {
                        is_hex_edit_change = true;
                        std::uint8_t new_rgb_value { static_cast<std::uint8_t>(((color_in_24_bit_value & (0b1111'1111'0000'0000'0000'0000 >> (8 * rgb_index) )) >> (16 - (8 * rgb_index)))) };
                        std::wstring new_trackbar_edits_value_in_wide_string { std::to_wstring(new_rgb_value) };
                        array_of_rgb_values[ rgb_index ] = new_rgb_value; 
                    }

                    SendMessage(main_window_handle , WM_USER , (WPARAM)2 , 0);
                }
                
                break;
            }
                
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
   window_class_setting.hIcon = LoadIcon(window_class_setting.hInstance , MAKEINTRESOURCE(IDI_MYICON) );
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