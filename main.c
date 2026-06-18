#include <stdio.h>
#include <windows.h>
#include <stdlib.h> 


#define SIZE_OF_TIMERS 20
#define BUFFER_SIZE 100



#define WINDOW_NAME "WINDOWS"
#define BTN_ONE_NAME "ATACK"
#define BTN_TWO_NAME "NEXT-TURN"


#define ID_MEUBOTAO 100
#define ID_OUTROBTN 200

#define ID_LABEL 100

#define ID_TIMER 101



int number=0;

HWND btn;
HWND btn2;
HWND label;

BOOL ativo=FALSE;

BOOL array_of_timers[SIZE_OF_TIMERS]={0};




void RenderWindowTextNumber(HWND self,const char* string_to_format,int n){
    char buff[BUFFER_SIZE];
    snprintf(buff,sizeof(buff),string_to_format,n);
    SetWindowText(self, buff);
}


 


LRESULT CALLBACK WindowProcedure(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE:

            btn = CreateWindow("BUTTON",BTN_ONE_NAME,WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON, 50, 50, 300, 40,hwnd,(HMENU)ID_MEUBOTAO,NULL, NULL);
            btn2 = CreateWindow("BUTTON",BTN_TWO_NAME,WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON, 50, 90, 300, 40,hwnd,(HMENU)ID_OUTROBTN,NULL, NULL);
            label = CreateWindow("STATIC","hp:[0]",WS_VISIBLE | WS_CHILD | SS_LEFT,  20, 20, 200,20,hwnd,(HMENU)ID_LABEL,NULL,NULL);
            break;
        case WM_COMMAND:
           
            // if (LOWORD(wParam) == ID_MEUBOTAO) {
                
            //     RenderWindowTextNumber(label,"hp:[%d]",number);
            //     number++;
                
            // }

            


            if (LOWORD(wParam) == ID_OUTROBTN) {
              if (!ativo){
                SetTimer(hwnd,ID_TIMER,500,NULL);
                ativo=TRUE;
              }
            }




            break;
            
        case WM_DESTROY:
            if(ativo){
                KillTimer(hwnd,ID_TIMER);
            }
            PostQuitMessage(0);
            break;
        
        case WM_TIMER:
            
            if(wParam==ID_TIMER){
        
                number++;
                KillTimer(hwnd,ID_TIMER);
                RenderWindowTextNumber(label,"hp:[%d]",number);
                
                ativo=FALSE;
            }

            break;
            
        default:
            return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}

// Ponto de entrada do programa Windows
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    const char CLASS_NAME[] = WINDOW_NAME;
    
    WNDCLASS wc = {0};
    wc.lpfnWndProc = WindowProcedure;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE+1);
    
    RegisterClass(&wc);
    
    HWND hwnd = CreateWindowEx(
        0, CLASS_NAME, WINDOW_NAME,
        WS_OVERLAPPEDWINDOW | WS_VISIBLE,
        CW_USEDEFAULT, CW_USEDEFAULT, 800, 200,
        NULL, NULL, hInstance, NULL
    );
    
    if (hwnd == NULL) return 0;
    
    MSG msg = {0};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    
    return 0;
}