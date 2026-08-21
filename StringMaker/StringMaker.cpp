#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>

#define ID_STATIC_TEMPLATE 	1
#define ID_EDIT_STRING 		2
#define ID_EDIT_START 		3
#define ID_EDIT_END 		4
#define ID_EDIT_COUNT 		5
#define ID_BUTTON_MAKE		6
#define ID_STATIC_RESULT	7

HWND g_template;
HWND g_start;
HWND g_end;
HWND g_count;
HWND g_digit;

bool g_lock;

HGLOBAL g_mem = NULL;

void ValidateSettingAndMake (HWND main) {
	wchar_t text[2][MAX_PATH] = {};
	wchar_t start[4] = {};
	wchar_t end[4] = {};
	wchar_t count[4] = {};
	wchar_t *result;
	wchar_t *temp;

	int count_i;
	int start_i;
	int end_i;
	int ptr = -1;
	int temp_i;
	
	bool existEnd = false;

	if (g_lock) { MessageBox(main, L"이전 작업이 실행중입니다.", L"오류", MB_OK | MB_ICONERROR); return; }

	g_lock = true;

	GetWindowText(g_template, text[0], MAX_PATH);
	GetWindowText(g_start, start, 4);
	GetWindowText(g_end, end, 4);
	GetWindowText(g_count, count, 4);

	count_i = _wtoi(count);
	if (count_i < 1) {
		MessageBox(main, L"유효하지 않은 갯수입니다.", L"오류", MB_OK | MB_ICONERROR);
		g_lock = false;
		return;
	}

	start_i = _wtoi(start);

	if (wcslen(end) != 0) {
		existEnd = true;
		end_i = _wtoi(end);
	}

	result = (wchar_t*)calloc((wcslen(text[0]) + 4) * sizeof(wchar_t), count_i);

	temp = text[0];
	while (wcschr(temp, L'%')) {
		ptr = (int)(wcschr(text[0], L'%') - text[0]);
		if (ptr + 1 != L'%') { break; }
		temp = text[0] + ptr + 1;
		ptr = -1;
	}
	if (ptr != -1) {
		wcscpy(text[1], text[0] + ptr + 1);
		text[0][ptr] = L'\0';
	}

	temp_i = start_i;
	for (int loop = 0; loop < count_i; loop++) {
		wcscat(result, text[0]);
		if (ptr != -1) {
			wsprintf(start, L"%d", temp_i);
			wcscat(result, start);
		}
		if (text[1]) {
			wcscat(result, text[1]);
		}
		wcscat(result, L"\r\n");
		temp_i++;
		if (existEnd && (temp_i == end_i + 1)) { temp_i = start_i; }
	}
    if (OpenClipboard(NULL)) {
        EmptyClipboard();

		if (g_mem) { GlobalFree(g_mem); }
        g_mem = GlobalAlloc(GMEM_MOVEABLE, (wcslen(result) + 1) * sizeof(wchar_t));
        if (g_mem != NULL) {
            wchar_t* pMem = (wchar_t*)GlobalLock(g_mem);
            if (pMem != NULL) {
                memcpy(pMem, result, (wcslen(result)  + 1) * sizeof(wchar_t));
                GlobalUnlock(g_mem);
                SetClipboardData(CF_UNICODETEXT, g_mem);
            }
        }
        CloseClipboard();
    }
	free(result);
	g_lock = false;
}

LRESULT CALLBACK MainProc (HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
	switch (uMsg) {
		case WM_CLOSE: {
			PostQuitMessage(0);
			break;
		}
		case WM_COMMAND: {
			if (LOWORD(wParam) == ID_BUTTON_MAKE) {
				if (HIWORD(wParam) == BN_CLICKED) {
					ValidateSettingAndMake(hwnd);
				}
			}
			break;
		}
	}
	return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

HWND MakeMain (HINSTANCE hInst) {
	WNDCLASSEX wc = {};
	
	wc.cbSize = sizeof(wc);
	wc.lpfnWndProc = MainProc;
	wc.hInstance = hInst;
	wc.lpszClassName = L"StringMaker";
	wc.hbrBackground = (HBRUSH)COLOR_WINDOW;
	
	RegisterClassEx(&wc);
	
	return CreateWindow(L"StringMaker", L"StringMaker",
						WS_VISIBLE | WS_OVERLAPPED | WS_CAPTION | WS_POPUPWINDOW,
						CW_USEDEFAULT, CW_USEDEFAULT, 300, 140,
						NULL, NULL, hInst, NULL);
}

HWND MakeText (HINSTANCE hInst, HWND main, int idtf, LPCWSTR text, int x, int y, int w, int h) {
	HWND temp;

	temp = CreateWindow(L"STATIC", NULL,
						WS_CHILD | WS_VISIBLE | SS_LEFT,
						x, y, w, h,
						main, (HMENU)idtf, hInst, NULL);
	Static_SetText(temp, text);

	return temp;
}
HWND MakeEdit (HINSTANCE hInst, HWND main, int idtf, LPWSTR text, LPWSTR tooltip, int x, int y, int w, int h, int style, int limit) {
	HWND temp;
	HWND toolhwnd;

	temp = CreateWindow(L"EDIT", NULL,
						WS_BORDER | WS_CHILD | WS_VISIBLE | style,
						x, y, w, h,
						main, (HMENU)ID_EDIT_STRING, hInst, NULL);
	Edit_SetText(temp, text);

	if (wcslen(tooltip) != 0) {
		toolhwnd = CreateWindow(TOOLTIPS_CLASS, NULL,
							   WS_POPUP | TTS_ALWAYSTIP,
							   CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
							   main, NULL, hInst, NULL);
		TOOLINFO ti = {};
		
		ti.cbSize = sizeof(ti) - sizeof(void*);
		ti.hwnd = main;
		ti.uFlags = TTF_IDISHWND | TTF_SUBCLASS;
		ti.uId = (UINT_PTR)temp;
		ti.lpszText = tooltip;
		
		SendMessage(toolhwnd, TTM_ADDTOOL, 0, (LPARAM)&ti);
	}

	if (limit > 0) {
		Edit_LimitText(temp, limit);
	}

	return temp;
}
HWND MakeButton (HINSTANCE hInst, HWND main, int idtf, LPWSTR text, LPWSTR tooltip, int x, int y, int w, int h, int style) {
	HWND temp;
	HWND toolhwnd;
	
	temp = CreateWindow(L"BUTTON", text,
						WS_BORDER | WS_CHILD | WS_VISIBLE | WS_TABSTOP |
						BS_CENTER | BS_VCENTER | style,
						x, y, w, h,
						main, (HMENU)idtf, hInst, NULL);
	
	if (wcslen(tooltip) != 0) {
		toolhwnd = CreateWindow(TOOLTIPS_CLASS, NULL,
							   WS_POPUP | TTS_ALWAYSTIP,
							   CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
							   main, NULL, hInst, NULL);
		TOOLINFO ti = {};
		
		ti.cbSize = sizeof(ti) - sizeof(void*);
		ti.hwnd = main;
		ti.uFlags = TTF_IDISHWND | TTF_SUBCLASS;
		ti.uId = (UINT_PTR)temp;
		ti.lpszText = tooltip;
		
		SendMessage(toolhwnd, TTM_ADDTOOL, 0, (LPARAM)&ti);
	}

	return temp;
}
int WINAPI wWinMain (HINSTANCE hInstance, HINSTANCE hPrevInstance, LPWSTR lp_CmdLine, int nShowCmd) {
	HWND main;

	main 		= MakeMain(hInstance);
	g_template 	= MakeEdit(hInstance, main, ID_EDIT_STRING, L"Template", L"생성할 문자열의 템플릿입니다.", 10, 10, 270, 60, ES_MULTILINE | ES_AUTOVSCROLL, 0);
	g_start 	= MakeEdit(hInstance, main, ID_EDIT_START, L"1", L"생성할 문자열의 시작 문자입니다. 숫자만 가능합니다.", 10, 75, 30, 20, ES_NUMBER, 3);
	g_end 		= MakeEdit(hInstance, main, ID_EDIT_END, NULL, L"생성할 문자열의 끝 문자입니다. 비워둘 수 있습니다.", 45, 75, 30, 20, ES_NUMBER, 3);
	g_count 	= MakeEdit(hInstance, main, ID_EDIT_COUNT, L"10", L"생성할 문자열의 갯수입니다. 끝 문자에 도달해도 갯수가 부족할 경우 시작 문자부터 다시 생성합니다.", 80, 75, 30, 20, ES_NUMBER, 3);
	MakeButton(hInstance, main, ID_BUTTON_MAKE, L"만들기", L"설정된 문자로 문자열을 생성합니다.", 150, 75, 60, 25, 0);

	MSG lv_msg = {};
	while (GetMessage(&lv_msg, NULL, 0, 0) > 0) {
		TranslateMessage(&lv_msg);
		DispatchMessage(&lv_msg);
	}
	return 0;
}