.DATA
EXTERN pfnebge_DirectInput8Create:dq;
EXTERN pfnebge_DllCanUnloadNow:dq;
EXTERN pfnebge_DllGetClassObject:dq;
EXTERN pfnebge_DllRegisterServer:dq;
EXTERN pfnebge_DllUnregisterServer:dq;
EXTERN pfnebge_GetdfDIJoystick:dq;

.CODE
ebge_DirectInput8Create PROC
    jmp pfnebge_DirectInput8Create
ebge_DirectInput8Create ENDP

ebge_DllCanUnloadNow PROC
    jmp pfnebge_DllCanUnloadNow
ebge_DllCanUnloadNow ENDP

ebge_DllGetClassObject PROC
    jmp pfnebge_DllGetClassObject
ebge_DllGetClassObject ENDP

ebge_DllRegisterServer PROC
    jmp pfnebge_DllRegisterServer
ebge_DllRegisterServer ENDP

ebge_DllUnregisterServer PROC
    jmp pfnebge_DllUnregisterServer
ebge_DllUnregisterServer ENDP

ebge_GetdfDIJoystick PROC
    jmp pfnebge_GetdfDIJoystick
ebge_GetdfDIJoystick ENDP

END