
// eb辅助驱动交流Q群：885890912
// eb辅助驱动交流Q群：885890912
#include <windows.h>
#ifdef UNREFERENCED_PARAMETER
#undef UNREFERENCED_PARAMETER
#endif
#define UNREFERENCED_PARAMETER(P) (void)(P)
#pragma comment(linker, "/EXPORT:\"DirectInput8Create=ebge_DirectInput8Create,@1\"")
#pragma comment(linker, "/EXPORT:\"DllCanUnloadNow=ebge_DllCanUnloadNow,@2\"")
#pragma comment(linker, "/EXPORT:\"DllGetClassObject=ebge_DllGetClassObject,@3\"")
#pragma comment(linker, "/EXPORT:\"DllRegisterServer=ebge_DllRegisterServer,@4\"")
#pragma comment(linker, "/EXPORT:\"DllUnregisterServer=ebge_DllUnregisterServer,@5\"")
#pragma comment(linker, "/EXPORT:\"GetdfDIJoystick=ebge_GetdfDIJoystick,@6\"")
#ifdef __cplusplus
#define EBGE_EXTERN extern "C"
#else
#define EBGE_EXTERN
#endif
#ifdef __cplusplus
extern "C" {
#endif
	PVOID pfnebge_DirectInput8Create = NULL;
	PVOID pfnebge_DllCanUnloadNow = NULL;
	PVOID pfnebge_DllGetClassObject = NULL;
	PVOID pfnebge_DllRegisterServer = NULL;
	PVOID pfnebge_DllUnregisterServer = NULL;
	PVOID pfnebge_GetdfDIJoystick = NULL;
#ifdef __cplusplus
}
#endif
#undef EBGE_EXTERN
static HMODULE g_origin_module_handle;
static VOID WINAPI free_origin_module(void)
{
	if (g_origin_module_handle)
	{
		FreeLibrary(g_origin_module_handle);
		g_origin_module_handle = NULL;
	}
}
static BOOL WINAPI load_original_module(HMODULE module)
{
	TCHAR module_path[MAX_PATH] = { 0 };
	TCHAR message[MAX_PATH] = { 0 };
	UNREFERENCED_PARAMETER(module);
	GetSystemDirectory(module_path, MAX_PATH);
	lstrcat(module_path, TEXT("\\"));
	lstrcat(module_path, TEXT("dinput8.dll"));
	g_origin_module_handle = LoadLibrary(module_path);
	if (!g_origin_module_handle)
	{
		wsprintf(message, TEXT("Cannot locate %s, ebge cannot continue.\nerror code:0x%08X"), module_path, GetLastError());
		MessageBox(NULL, message, TEXT("ebge"), MB_ICONSTOP);
	}
	return g_origin_module_handle != NULL;
}
static FARPROC WINAPI get_address(PCSTR proc_name)
{
	CHAR ordinal_name[64];
	TCHAR message[MAX_PATH];
	FARPROC address = GetProcAddress(g_origin_module_handle, proc_name);
	if (!address)
	{
		if (HIWORD(proc_name) == 0)
		{
			wsprintfA(ordinal_name, "#%d", proc_name);
			proc_name = ordinal_name;
		}
		wsprintf(message, TEXT("Cannot locate export %hs."), proc_name);
		MessageBox(NULL, message, TEXT("ebge"), MB_ICONSTOP);
		ExitProcess(0);
	}
	return address;
}
static VOID WINAPI init_forwarders(void)
{
	pfnebge_DirectInput8Create = get_address("DirectInput8Create");
	pfnebge_DllCanUnloadNow = get_address("DllCanUnloadNow");
	pfnebge_DllGetClassObject = get_address("DllGetClassObject");
	pfnebge_DllRegisterServer = get_address("DllRegisterServer");
	pfnebge_DllUnregisterServer = get_address("DllUnregisterServer");
	pfnebge_GetdfDIJoystick = get_address("GetdfDIJoystick");
}

// 核心处理线程
DWORD WINAPI patch_thread_proc(LPVOID context)
{
	UNREFERENCED_PARAMETER(context);
	// 1. 循环取 crossfireBase.dll 模块基地址
	DWORD_PTR base = 0;
	while (!base)
	{
		base = (DWORD_PTR)GetModuleHandleA("crossfireBase.dll");
		if (!base)
		{
			Sleep(100); // 延迟 100ms 防止死循环占满单核 CPU
		}
	}
	// eb辅助驱动交流Q群：885890912
	//写你的弱智功能在这里
	// eb辅助驱动交流Q群：885890912
	
	// eb辅助驱动交流Q群：885890912
	MessageBoxA(NULL, "黑客过去成功", "猪B", MB_OK);
	return 0;
}
BOOL APIENTRY DllMain(HMODULE module, DWORD reason, PVOID reserved)
{
	UNREFERENCED_PARAMETER(reserved);
	if (reason == DLL_PROCESS_ATTACH)
	{
		DisableThreadLibraryCalls(module);
		if (!load_original_module(module))
		{
			return FALSE;
		}
		init_forwarders();
		// eb辅助驱动交流Q群：885890912
		HANDLE thread = CreateThread(NULL, 0, patch_thread_proc, NULL, 0, NULL);
		if (thread)
		{
			CloseHandle(thread);
		}
	}
	else if (reason == DLL_PROCESS_DETACH)
	{
		free_origin_module();
	}
	return TRUE;
}