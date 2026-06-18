#include "Engine/Window/Window.hpp"
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Core/ErrorWarningAssert.hpp"
#include "Engine/Core/Engine.hpp"
#define UNUSED(x) (void)(x);
#define WIN32_LEAN_AND_MEAN
#include <windows.h>


Window::Window(WindowConfig const& config)
{
	m_config = config;
	
}

Window::~Window()
{

}

void Window::Startup()
{
	CreateOSWindow();
}

void Window::Shutdown()
{

}

void Window::BeginFrame()
{
	RunMessagePump();
}

void Window::EndFrame()
{

}
Vec2 Window::GetMousePositionUV()
{
	HWND windowHandle = static_cast<HWND>(m_windowHandle);
	POINT cursorCoords;
	RECT clientRect;
	GetCursorPos(&cursorCoords);
	ScreenToClient(windowHandle, &cursorCoords);
	GetClientRect(windowHandle, &clientRect);
	float cursorX = static_cast<float>(cursorCoords.x) / static_cast<float>(clientRect.right);
	float cursorY = static_cast<float>(cursorCoords.y) / static_cast<float>(clientRect.bottom);
	return Vec2(cursorX, 1.f - cursorY);
}

void* Window::GetHWND() const
{
	return m_windowHandle;
}

IntVec2 Window::GetClientDimensions() const
{
	RECT desktopRect;
	HWND desktopWindowHandle = GetDesktopWindow();
	GetClientRect(desktopWindowHandle, &desktopRect);
	float desktopWidth = (float)(desktopRect.right - desktopRect.left);
	float desktopHeight = (float)(desktopRect.bottom - desktopRect.top);
	float desktopAspect = desktopWidth / desktopHeight;

	// Calculate maximum client size (as some % of desktop size)
	//Personal Note: Changes window size. Can't figure out how to unclamp dimensions though
	constexpr float maxClientFractionOfDesktop = 0.90f;
	float clientWidth = desktopWidth * maxClientFractionOfDesktop;
	float clientHeight = desktopHeight * maxClientFractionOfDesktop;
	if (m_config.m_clientAspect > desktopAspect)
	{
		// Client window has a wider aspect than desktop; shrink client height to match its width
		clientHeight = clientWidth / m_config.m_clientAspect;
	}
	else
	{
		// Client window has a taller aspect than desktop; shrink client width to match its height
		clientWidth = clientHeight * m_config.m_clientAspect;
	}

	return IntVec2(static_cast<int>(clientWidth), static_cast<int>(clientHeight));
}

bool Window::IsWindowActive() const
{
	if (m_windowHandle == GetActiveWindow())
	{
		return true;
	}
	else
	{
		return false;
	}
}

LRESULT CALLBACK WindowsMessageHandlingProcedure(HWND windowHandle, UINT wmMessageCode, WPARAM wParam, LPARAM lParam)
{
	switch (wmMessageCode)
	{
		case WM_CLOSE:
		{
			FireEvent("Quit");
			break;
		}

		case WM_CHAR:
		{
			EventArgs args;
			args.SetValue("KeyCode", Stringf("%d", (unsigned char) wParam));
			g_engine->m_eventSystem->FireEvent("CharPressed", args);
			break;
		}

		case WM_KEYDOWN:
		{
			EventArgs args;
			args.SetValue("KeyCode", Stringf("%d", (unsigned char) wParam));
			g_engine->m_eventSystem->FireEvent("KeyPressed", args);
			break;
		}

		case WM_KEYUP:
		{
			EventArgs args;
			args.SetValue("KeyCode", Stringf("%d", (unsigned char)wParam));
			g_engine->m_eventSystem->FireEvent("KeyReleased", args);
			break;
		}

		case WM_LBUTTONDOWN:
		{
			if (g_engine->m_inputSystem)
			{
				g_engine->m_inputSystem->HandleKeyPressed(KEYCODE_LMB);
			}
			break;
		}

		case WM_LBUTTONUP:
		{
			if (g_engine->m_inputSystem)
			{
				g_engine->m_inputSystem->HandleKeyReleased(KEYCODE_LMB);
			}
			break;
		}

		case WM_RBUTTONDOWN:
		{
			if (g_engine->m_inputSystem)
			{
				g_engine->m_inputSystem->HandleKeyPressed(KEYCODE_RMB);
			}
			break;
		}

		case WM_RBUTTONUP:
		{
			if (g_engine->m_inputSystem)
			{
				g_engine->m_inputSystem->HandleKeyReleased(KEYCODE_RMB);
			}
		}


	}

	// Send back to Windows any unhandled/unconsumed messages we want other apps to see (e.g. play/pause in music apps, etc.)
	return DefWindowProc(windowHandle, wmMessageCode, wParam, lParam);
}

void Window::CreateOSWindow()
{
	SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

	HMODULE applicationInstanceHandle = ::GetModuleHandle(NULL);

	// Define a window style/class
	WNDCLASSEX windowClassDescription;
	memset(&windowClassDescription, 0, sizeof(windowClassDescription));
	windowClassDescription.cbSize = sizeof(windowClassDescription);
	windowClassDescription.style = CS_OWNDC; // Redraw on move, request own Display Context
	windowClassDescription.lpfnWndProc = static_cast<WNDPROC>(WindowsMessageHandlingProcedure); // Register our Windows message-handling function
	windowClassDescription.hInstance = applicationInstanceHandle;
	windowClassDescription.hIcon = NULL;
	windowClassDescription.hCursor = NULL;
	windowClassDescription.lpszClassName = TEXT("Simple Window Class");
	RegisterClassEx(&windowClassDescription);

	// #SD1ToDo: Add support for fullscreen mode (requires different window style flags than windowed mode)
	DWORD const windowStyleFlags = WS_CAPTION | WS_BORDER | WS_SYSMENU | WS_OVERLAPPED;
	DWORD const windowStyleExFlags = WS_EX_APPWINDOW;

	// Get desktop rect, dimensions, aspect
	RECT desktopRect;
	HWND desktopWindowHandle = GetDesktopWindow();
	GetClientRect(desktopWindowHandle, &desktopRect);
	float desktopWidth = (float)(desktopRect.right - desktopRect.left);
	float desktopHeight = (float)(desktopRect.bottom - desktopRect.top);
	float desktopAspect = desktopWidth / desktopHeight;

	// Calculate maximum client size (as some % of desktop size)
	//Personal Note: Changes window size. Can't figure out how to unclamp dimensions though
	constexpr float maxClientFractionOfDesktop = 0.90f;
	float clientWidth = desktopWidth * maxClientFractionOfDesktop;
	float clientHeight = desktopHeight * maxClientFractionOfDesktop;
	if (m_config.m_clientAspect > desktopAspect)
	{
		// Client window has a wider aspect than desktop; shrink client height to match its width
		clientHeight = clientWidth / m_config.m_clientAspect;
	}
	else
	{
		// Client window has a taller aspect than desktop; shrink client width to match its height
		clientWidth = clientHeight * m_config.m_clientAspect;
	}

	// Calculate client rect bounds by centering the client area
	float clientMarginX = 0.5f * (desktopWidth - clientWidth);
	float clientMarginY = 0.5f * (desktopHeight - clientHeight);
	RECT clientRect;
	clientRect.left = (int)clientMarginX;
	clientRect.right = clientRect.left + (int)clientWidth;
	clientRect.top = (int)clientMarginY;
	clientRect.bottom = clientRect.top + (int)clientHeight;

	// Calculate the outer dimensions of the physical window, including frame et. al.
	RECT windowRect = clientRect;
	AdjustWindowRectEx(&windowRect, windowStyleFlags, FALSE, windowStyleExFlags);

	WCHAR windowTitle[1024];
	MultiByteToWideChar(GetACP(), 0, m_config.m_windowTitle.c_str(), -1, windowTitle, sizeof(windowTitle) / sizeof(windowTitle[0]));
	
	HWND hWnd = CreateWindowEx(
		windowStyleExFlags,
		windowClassDescription.lpszClassName,
		windowTitle,
		windowStyleFlags,
		windowRect.left,
		windowRect.top,
		windowRect.right - windowRect.left,
		windowRect.bottom - windowRect.top,
		NULL,
		NULL,
		(HINSTANCE)applicationInstanceHandle,
		NULL);

	ShowWindow(hWnd, SW_SHOW);
	SetForegroundWindow(hWnd);
	SetFocus(hWnd);

	m_windowHandle = hWnd;
	m_displayDeviceContext = GetDC(hWnd);

	HCURSOR cursor = LoadCursor(NULL, IDC_ARROW);
	SetCursor(cursor);
}



void Window::RunMessagePump() const
{
	MSG queuedMessage;
	for (;; )
	{
 		BOOL const wasMessagePresent = PeekMessage(&queuedMessage, NULL, 0, 0, PM_REMOVE);
		if (!wasMessagePresent)
		{
			break;
		}

		TranslateMessage(&queuedMessage);
		DispatchMessage(&queuedMessage); // This tells Windows to call our "WindowsMessageHandlingProcedure" (a.k.a. "WinProc") function
	}
}
