/*
  project : cam_code_24_bit_color
  describtion : show the 24 bit color in the hex , binary and rgb system 

*/


# include <iostream>
# include <array>
# include <windows.h>
# include <windowsx.h>
# include <tchar.h>

# include "constant_rgb_value.hpp"
# include "additinal_function.hpp"


// Defince the RGB , Binary and Hex static class windows title proc {

LRESULT CALLBACK const_static_class_windows_proc(HWND windows_handle , UINT msg_type , WPARAM word_parameter , LPARAM long_parameter) {
    WNDPROC old_static_proc { (WNDPROC)GetProp(windows_handle , _T("static_prop")) };

    switch (msg_type) {
     
    case WM_PAINT : {
        auto windows_text_ptr { output_windows_text_based_on_the_ctrls_id(GetDlgCtrlID(windows_handle)) };
        paint_the_static_windows(&windows_handle , &constant_rgb_values::black_40 , windows_text_ptr , &constant_rgb_values::dodger_blue);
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

// Defince the base window handle proc {

LRESULT CALLBACK main_window_proc(HWND main_window_handle , UINT event_type , WPARAM word_parameter , LPARAM long_parameter) {
    static std::array<HWND , 3> array_of_static_class_titles {};

    switch (event_type) {

    case WM_CREATE : {
        LONG_PTR main_windows_style { GetWindowLongPtr(main_window_handle , GWL_STYLE) };
        main_windows_style &= ~(WS_MAXIMIZEBOX | WS_MINIMIZEBOX);
        SetWindowLongPtr(main_window_handle , GWL_STYLE , main_windows_style);
        
        // Defince the RGB , Binary and Hex static class windows handle {

        windows_info static_class_title_windows {_T("Static") , WS_CHILD | WS_VISIBLE | WS_BORDER | SS_NOTIFY , 0 , 230 , 25 , 10 , 730 , 27 , &main_window_handle , 0 , ((LPCREATESTRUCT)long_parameter)->hInstance , NULL};
        init_the_array_of_windows(&array_of_static_class_titles , static_class_title_windows);
        subclassed_array_of_windows_to_the_proc(&array_of_static_class_titles , _T("static_prop") , (LONG_PTR)const_static_class_windows_proc);

        // }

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
   window_class_setting.lpszClassName = TEXT("Main");
   window_class_setting.hbrBackground = CreateSolidBrush(constant_rgb_values::black_40);
   window_class_setting.hCursor = LoadCursor(NULL , IDC_ARROW);
   RegisterClass(&window_class_setting);
   HWND main_window_handle { CreateWindowEx( 0 , window_class_setting.lpszClassName , TEXT("cam_code_24_bit_color") , WS_OVERLAPPEDWINDOW | WS_VISIBLE , 0 , 0 , 800 , 650 , NULL , NULL , window_class_setting.hInstance, NULL) };

   RECT rect {};
   GetClientRect(main_window_handle , &rect);

   std::cout << "Rect : " << rect.right - rect.left << '\n';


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