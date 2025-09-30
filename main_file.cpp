# include <iostream>
# include <windows.h>
# include <windowsx.h>
# include <tchar.h>

# include "constant_rgb_value.hpp"

// Defince the base window handle proc {

LRESULT CALLBACK main_window_proc(HWND main_window_handle , UINT event_type , WPARAM word_parameter , LPARAM long_parameter) {

    switch (event_type) {

    case WM_CREATE : {
        LONG_PTR main_windows_style { GetWindowLongPtr(main_window_handle , GWL_STYLE) };
        main_windows_style &= ~(WS_MAXIMIZEBOX | WS_MINIMIZEBOX);
        SetWindowLongPtr(main_window_handle , GWL_STYLE , main_windows_style);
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
   HWND main_window_handle { CreateWindowEx( 0 , window_class_setting.lpszClassName , TEXT("cam_code_24_bit_color") , WS_OVERLAPPEDWINDOW | WS_VISIBLE , 0 , 0 , 800 , 500 , NULL , NULL , window_class_setting.hInstance, NULL) };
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