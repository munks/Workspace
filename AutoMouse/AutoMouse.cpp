#include <stdio.h>
#include <windows.h>
#include <conio.h>

bool g_enable = false;
bool g_end = false;
bool g_right = false;

INPUT g_input = {0};
CURSORINFO g_cursor;

LRESULT CALLBACK hotkey (int code, WPARAM wParam, LPARAM lParam) {
	DWORD vkCode = ((LPKBDLLHOOKSTRUCT)lParam)->vkCode;
	if (wParam == WM_KEYDOWN) {
		if (vkCode == VK_F1) {
			g_enable = !g_enable;
			g_enable ? SetConsoleTitle("AutoMouse (Activate)") : SetConsoleTitle("AutoMouse (Deactivate)");
			return 1;
		} else if (vkCode == VK_F2) {
			g_right = !g_right;
			return 1;
		} else if (vkCode == VK_F3) {
			g_enable = false;
			
			GetCursorInfo(&g_cursor);
			g_input.mi.dx = g_cursor.ptScreenPos.x;
			g_input.mi.dy = g_cursor.ptScreenPos.y;
			if (!g_right) {
				g_input.mi.dwFlags = MOUSEEVENTF_LEFTDOWN|MOUSEEVENTF_ABSOLUTE;
			} else {
				g_input.mi.dwFlags = MOUSEEVENTF_RIGHTDOWN|MOUSEEVENTF_ABSOLUTE;
			}
			SendInput(1, &g_input, sizeof(INPUT));
			SetConsoleTitle("AutoMouse (Deactivate)");
			return 1;
		} else if (vkCode == VK_F4) {
			g_end = !g_end;
			return 1;
		}
	}
	
	return CallNextHookEx(NULL, code, wParam, lParam);
}

DWORD WINAPI thread (LPVOID lpParameter) {
	while (!g_end) {
		if (g_enable) {
			GetCursorInfo(&g_cursor);
			g_input.mi.dx = g_cursor.ptScreenPos.x;
			g_input.mi.dy = g_cursor.ptScreenPos.y;
			if (!g_right) {
				g_input.mi.dwFlags = MOUSEEVENTF_LEFTDOWN|MOUSEEVENTF_ABSOLUTE;
			} else {
				g_input.mi.dwFlags = MOUSEEVENTF_RIGHTDOWN|MOUSEEVENTF_ABSOLUTE;
			}
			SendInput(1, &g_input, sizeof(INPUT));
			if (!g_right) {
				g_input.mi.dwFlags = MOUSEEVENTF_LEFTUP|MOUSEEVENTF_ABSOLUTE;
			} else {
				g_input.mi.dwFlags = MOUSEEVENTF_RIGHTUP|MOUSEEVENTF_ABSOLUTE;
			}
			SendInput(1, &g_input, sizeof(INPUT));
		}
		Sleep(1);
	}
	ExitProcess(0);
	return 0;
}
int WINAPI WinMain (HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lp_CmdLine, int nShowCmd) {
	SetConsoleTitle("AutoMouse (Deactivate)");
	printf(	"F1: AutoMouse Start/Stop (Click)\n"
			"F2: AutoMouse Key Change (Left/Right)\n"
			"F3: AutoMouse Start/Stop (Keep Press)\n"
			"F4: Program Exit");
	
	g_input.type = INPUT_MOUSE;
	g_cursor.cbSize = sizeof(CURSORINFO);
	
	SetWindowsHookEx(WH_KEYBOARD_LL, hotkey, hInstance, 0);
	
	CreateThread(NULL, 0, thread, NULL, 0, NULL);
	
	MSG lv_msg = {};
	while (GetMessage(&lv_msg, NULL, 0, 0) > 0) {
		TranslateMessage(&lv_msg);
		DispatchMessage(&lv_msg);
	}
	return 0;
}