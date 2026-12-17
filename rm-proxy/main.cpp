#include "common.h"

void LoadOriginalDllFunctions()
{
#define LOAD_FORWARDER_TARGET(name) Original_##name = GetProcAddress(win_sparkle.dll, #name);
	WIN_SPARKLE_FORWARDER_EXPORTS(LOAD_FORWARDER_TARGET)
#undef LOAD_FORWARDER_TARGET
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved)
{
	switch (ul_reason_for_call)
	{
		case DLL_PROCESS_ATTACH:
		{
			DisableThreadLibraryCalls(hModule);

			win_sparkle.dll = LoadLibrary("WinSparkle_orig.dll");
			if (win_sparkle.dll == NULL)
			{
				MessageBox(0, "Cannot load original WinSparkle.dll library", "Proxy", MB_ICONERROR);
				ExitProcess(0);
			}

			LoadOriginalDllFunctions();
			InstallHooks();

			break;
		}

		case DLL_PROCESS_DETACH:
		{
			FreeLibrary(win_sparkle.dll);
			break;
		}
	}

	return TRUE;
}
