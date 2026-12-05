#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <intrin.h>

#define NUM_EXPORTS 78

static HMODULE g_real_dll = NULL;
static INIT_ONCE g_init_once = INIT_ONCE_STATIC_INIT;
static FARPROC g_procs[NUM_EXPORTS] = {0};
static const char* g_names[NUM_EXPORTS] = {
    "EXPERIMENTAL_WTSCreateHeadlessSession",
    "EXPERIMENTAL_WTSStopHeadlessSession",
    "IsInteractiveUserSession",
    "QueryActiveSession",
    "QueryUserToken",
    "RegisterUsertokenForNoWinlogon",
    "WTSActiveSessionExists",
    "WTSCloseServer",
    "WTSCloudAuthClose",
    "WTSCloudAuthConvertAssertionToSerializedUserCredential",
    "WTSCloudAuthDuplicateSerializedUserCredential",
    "WTSCloudAuthGetServerNonce",
    "WTSCloudAuthNetworkLogonWithSerializedCredential",
    "WTSCloudAuthOpen",
    "WTSConnectSessionA",
    "WTSConnectSessionW",
    "WTSCreateListenerA",
    "WTSCreateListenerW",
    "WTSDisconnectSession",
    "WTSEnableChildSessions",
    "WTSEnumerateListenersA",
    "WTSEnumerateListenersW",
    "WTSEnumerateProcessesA",
    "WTSEnumerateProcessesExA",
    "WTSEnumerateProcessesExW",
    "WTSEnumerateProcessesW",
    "WTSEnumerateServersA",
    "WTSEnumerateServersW",
    "WTSEnumerateSessionsA",
    "WTSEnumerateSessionsExA",
    "WTSEnumerateSessionsExW",
    "WTSEnumerateSessionsW",
    "WTSFreeMemory",
    "WTSFreeMemoryExA",
    "WTSFreeMemoryExW",
    "WTSGetChildSessionId",
    "WTSGetListenerSecurityA",
    "WTSGetListenerSecurityW",
    "WTSIsChildSessionsEnabled",
    "WTSLogoffSession",
    "WTSOpenServerA",
    "WTSOpenServerExA",
    "WTSOpenServerExW",
    "WTSOpenServerW",
    "WTSQueryListenerConfigA",
    "WTSQueryListenerConfigW",
    "WTSQuerySessionInformationA",
    "WTSQuerySessionInformationW",
    "WTSQueryUserConfigA",
    "WTSQueryUserConfigW",
    "WTSQueryUserToken",
    "WTSRegisterSessionNotification",
    "WTSRegisterSessionNotificationEx",
    "WTSSendMessageA",
    "WTSSendMessageW",
    "WTSSetListenerSecurityA",
    "WTSSetListenerSecurityW",
    "WTSSetRenderHint",
    "WTSSetSessionInformationA",
    "WTSSetSessionInformationW",
    "WTSSetUserConfigA",
    "WTSSetUserConfigW",
    "WTSShutdownSystem",
    "WTSStartRemoteControlSessionA",
    "WTSStartRemoteControlSessionW",
    "WTSStopRemoteControlSession",
    "WTSTerminateProcess",
    "WTSUnRegisterSessionNotification",
    "WTSUnRegisterSessionNotificationEx",
    "WTSVirtualChannelClose",
    "WTSVirtualChannelOpen",
    "WTSVirtualChannelOpenEx",
    "WTSVirtualChannelPurgeInput",
    "WTSVirtualChannelPurgeOutput",
    "WTSVirtualChannelQuery",
    "WTSVirtualChannelRead",
    "WTSVirtualChannelWrite",
    "WTSWaitSystemEvent"
};

static BOOL CALLBACK init_real_dll_once(PINIT_ONCE once, PVOID param, PVOID* ctx) {
    (void)once; (void)param; (void)ctx;
    wchar_t path[MAX_PATH];
    UINT n = GetSystemDirectoryW(path, MAX_PATH - 16);
    if (n > 0 && n < MAX_PATH - 16) {
        lstrcpyW(path + n, L"\\wtsapi32.dll");
        HMODULE h = LoadLibraryW(path);
        if (h) {
            for (int i = 0; i < NUM_EXPORTS; ++i) {
                g_procs[i] = GetProcAddress(h, g_names[i]);
            }
            g_real_dll = h;
        }
    }
    return TRUE;
}

static FARPROC __stdcall get_proc(int idx) {
    InitOnceExecuteOnce(&g_init_once, init_real_dll_once, NULL, NULL);
    return g_procs[idx];
}

#define MAKE_PROXY(idx, name) \
    __declspec(naked) void __cdecl proxy_##name(void) { \
        __asm { mov eax, g_procs[idx*4] } \
        __asm { test eax, eax } \
        __asm { jnz ready_##idx } \
        __asm { push idx } \
        __asm { call get_proc } \
        __asm { ready_##idx: } \
        __asm { jmp eax } \
    }

MAKE_PROXY(0, EXPERIMENTAL_WTSCreateHeadlessSession)
MAKE_PROXY(1, EXPERIMENTAL_WTSStopHeadlessSession)
MAKE_PROXY(2, IsInteractiveUserSession)
MAKE_PROXY(3, QueryActiveSession)
MAKE_PROXY(4, QueryUserToken)
MAKE_PROXY(5, RegisterUsertokenForNoWinlogon)
MAKE_PROXY(6, WTSActiveSessionExists)
MAKE_PROXY(7, WTSCloseServer)
MAKE_PROXY(8, WTSCloudAuthClose)
MAKE_PROXY(9, WTSCloudAuthConvertAssertionToSerializedUserCredential)
MAKE_PROXY(10, WTSCloudAuthDuplicateSerializedUserCredential)
MAKE_PROXY(11, WTSCloudAuthGetServerNonce)
MAKE_PROXY(12, WTSCloudAuthNetworkLogonWithSerializedCredential)
MAKE_PROXY(13, WTSCloudAuthOpen)
MAKE_PROXY(14, WTSConnectSessionA)
MAKE_PROXY(15, WTSConnectSessionW)
MAKE_PROXY(16, WTSCreateListenerA)
MAKE_PROXY(17, WTSCreateListenerW)
MAKE_PROXY(18, WTSDisconnectSession)
MAKE_PROXY(19, WTSEnableChildSessions)
MAKE_PROXY(20, WTSEnumerateListenersA)
MAKE_PROXY(21, WTSEnumerateListenersW)
MAKE_PROXY(22, WTSEnumerateProcessesA)
MAKE_PROXY(23, WTSEnumerateProcessesExA)
MAKE_PROXY(24, WTSEnumerateProcessesExW)
MAKE_PROXY(25, WTSEnumerateProcessesW)
MAKE_PROXY(26, WTSEnumerateServersA)
MAKE_PROXY(27, WTSEnumerateServersW)
MAKE_PROXY(28, WTSEnumerateSessionsA)
MAKE_PROXY(29, WTSEnumerateSessionsExA)
MAKE_PROXY(30, WTSEnumerateSessionsExW)
MAKE_PROXY(31, WTSEnumerateSessionsW)
MAKE_PROXY(32, WTSFreeMemory)
MAKE_PROXY(33, WTSFreeMemoryExA)
MAKE_PROXY(34, WTSFreeMemoryExW)
MAKE_PROXY(35, WTSGetChildSessionId)
MAKE_PROXY(36, WTSGetListenerSecurityA)
MAKE_PROXY(37, WTSGetListenerSecurityW)
MAKE_PROXY(38, WTSIsChildSessionsEnabled)
MAKE_PROXY(39, WTSLogoffSession)
MAKE_PROXY(40, WTSOpenServerA)
MAKE_PROXY(41, WTSOpenServerExA)
MAKE_PROXY(42, WTSOpenServerExW)
MAKE_PROXY(43, WTSOpenServerW)
MAKE_PROXY(44, WTSQueryListenerConfigA)
MAKE_PROXY(45, WTSQueryListenerConfigW)
MAKE_PROXY(46, WTSQuerySessionInformationA)
MAKE_PROXY(47, WTSQuerySessionInformationW)
MAKE_PROXY(48, WTSQueryUserConfigA)
MAKE_PROXY(49, WTSQueryUserConfigW)
MAKE_PROXY(50, WTSQueryUserToken)
MAKE_PROXY(51, WTSRegisterSessionNotification)
MAKE_PROXY(52, WTSRegisterSessionNotificationEx)
MAKE_PROXY(53, WTSSendMessageA)
MAKE_PROXY(54, WTSSendMessageW)
MAKE_PROXY(55, WTSSetListenerSecurityA)
MAKE_PROXY(56, WTSSetListenerSecurityW)
MAKE_PROXY(57, WTSSetRenderHint)
MAKE_PROXY(58, WTSSetSessionInformationA)
MAKE_PROXY(59, WTSSetSessionInformationW)
MAKE_PROXY(60, WTSSetUserConfigA)
MAKE_PROXY(61, WTSSetUserConfigW)
MAKE_PROXY(62, WTSShutdownSystem)
MAKE_PROXY(63, WTSStartRemoteControlSessionA)
MAKE_PROXY(64, WTSStartRemoteControlSessionW)
MAKE_PROXY(65, WTSStopRemoteControlSession)
MAKE_PROXY(66, WTSTerminateProcess)
MAKE_PROXY(67, WTSUnRegisterSessionNotification)
MAKE_PROXY(68, WTSUnRegisterSessionNotificationEx)
MAKE_PROXY(69, WTSVirtualChannelClose)
MAKE_PROXY(70, WTSVirtualChannelOpen)
MAKE_PROXY(71, WTSVirtualChannelOpenEx)
MAKE_PROXY(72, WTSVirtualChannelPurgeInput)
MAKE_PROXY(73, WTSVirtualChannelPurgeOutput)
MAKE_PROXY(74, WTSVirtualChannelQuery)
MAKE_PROXY(75, WTSVirtualChannelRead)
MAKE_PROXY(76, WTSVirtualChannelWrite)
MAKE_PROXY(77, WTSWaitSystemEvent)

/*
 * AsteriosGame.exe (Lineage 2 Asterios) anti-VM false positive fix
 * under Windows 10/11 Hyper-V / Virtualization-Based Security (VBS).
 *
 * AsteriosGame.exe performs two VMProtect CPUID checks at startup:
 *   1) base + 0x01565A4B (VM_CPUID handler)
 *   2) base + 0x01570BFC (popfd(TF=1); cpuid; nop -- Hyper-V trap check)
 *
 * Flow:
 *   - DllMain places one-shot PAGE_GUARD on both the EntryPoint page and the
 *     CPUID #1 page (zero code bytes modified; survives LdrInitializeThunk's
 *     NtContinue DR wipe even if an AV/overlay reads EntryPoint early).
 *   - On first execution of either guarded page, VEH arms DR0 = CPUID #1.
 *   - At CPUID #1 (leaf 1): emulates cpuid with ECX[31]=0, advances EIP+=2,
 *     and moves DR0 -> CPUID #2.
 *   - At CPUID #2 (leaf 1): emulates cpuid with ECX[31]=0, advances EIP+=2,
 *     and clears DR0/DR6/DR7 cleanly.
 */
#define ASTERIOS_CPUID1_RVA 0x01565A4Bu
#define ASTERIOS_CPUID2_RVA 0x01570BFCu

static DWORD g_cpuid1_va = 0;
static DWORD g_cpuid2_va = 0;
static DWORD g_ep_page = 0;
static DWORD g_cpuid1_page = 0;
static volatile LONG g_cpuid1_done = 0;
static volatile LONG g_done = 0;
static PVOID g_veh_handle = NULL;

static BOOL is_asterios_game_exe(void) {
    wchar_t exePath[MAX_PATH];
    DWORD len = GetModuleFileNameW(NULL, exePath, MAX_PATH);
    if (len == 0 || len >= MAX_PATH) return FALSE;
    const wchar_t* name = exePath;
    for (DWORD i = 0; i < len; ++i) {
        if (exePath[i] == L'\\' || exePath[i] == L'/') name = exePath + i + 1;
    }
    return lstrcmpiW(name, L"AsteriosGame.exe") == 0;
}

static DWORD get_exe_entry_va(DWORD base) {
    const IMAGE_DOS_HEADER* dos = (const IMAGE_DOS_HEADER*)base;
    if (dos->e_magic != IMAGE_DOS_SIGNATURE) return 0;
    const IMAGE_NT_HEADERS32* nt = (const IMAGE_NT_HEADERS32*)(base + dos->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE) return 0;
    return base + nt->OptionalHeader.AddressOfEntryPoint;
}

static BOOL set_guard_page(DWORD va, DWORD* out_page) {
    MEMORY_BASIC_INFORMATION mbi;
    if (VirtualQuery((LPCVOID)va, &mbi, sizeof(mbi)) != sizeof(mbi)) return FALSE;
    if (mbi.State != MEM_COMMIT) return FALSE;
    if (mbi.Protect & (PAGE_NOACCESS | PAGE_GUARD)) return FALSE;
    DWORD page = va & ~0xFFFu;
    DWORD oldProt = 0;
    if (!VirtualProtect((LPVOID)page, 0x1000, mbi.Protect | PAGE_GUARD, &oldProt)) return FALSE;
    *out_page = page;
    return TRUE;
}

static BOOL verify_cpuid_opcode(DWORD va) {
    MEMORY_BASIC_INFORMATION mbi;
    if (VirtualQuery((LPCVOID)va, &mbi, sizeof(mbi)) != sizeof(mbi)) return FALSE;
    if (mbi.State != MEM_COMMIT) return FALSE;
    if (mbi.Protect & (PAGE_NOACCESS | PAGE_GUARD)) return FALSE;
    const BYTE* p = (const BYTE*)va;
    return p[0] == 0x0F && p[1] == 0xA2;
}

static void emulate_cpuid(PCONTEXT ctx, DWORD next_dr0) {
    int leaf = (int)ctx->Eax;
    int subleaf = (int)ctx->Ecx;
    int regs[4];
    __cpuidex(regs, leaf, subleaf);

    if (leaf == 1) {
        regs[2] &= ~(1 << 31);
        if (next_dr0) {
            InterlockedExchange(&g_cpuid1_done, 1);
            ctx->Dr0 = next_dr0;
            ctx->Dr7 = (ctx->Dr7 & ~0x000F0003u) | 0x00000001u;
        } else {
            ctx->Dr0 = 0;
            ctx->Dr7 = 0;
            InterlockedExchange(&g_cpuid1_done, 1);
            InterlockedExchange(&g_done, 1);
        }
    } else if ((unsigned int)leaf >= 0x40000000u && (unsigned int)leaf <= 0x4000FFFFu) {
        regs[0] = 0;
        regs[1] = 0;
        regs[2] = 0;
        regs[3] = 0;
    }

    ctx->Eax = (DWORD)regs[0];
    ctx->Ebx = (DWORD)regs[1];
    ctx->Ecx = (DWORD)regs[2];
    ctx->Edx = (DWORD)regs[3];
    ctx->Eip += 2;
    ctx->Dr6 = 0;
}

static LONG WINAPI veh_handler(PEXCEPTION_POINTERS ep) {
    if (g_done) {
        return EXCEPTION_CONTINUE_SEARCH;
    }
    DWORD code = ep->ExceptionRecord->ExceptionCode;
    PCONTEXT ctx = ep->ContextRecord;

    if (code == STATUS_GUARD_PAGE_VIOLATION && !g_cpuid1_done) {
        DWORD faultPage = 0;
        if (ep->ExceptionRecord->NumberParameters >= 2) {
            faultPage = (DWORD)ep->ExceptionRecord->ExceptionInformation[1] & ~0xFFFu;
        }
        DWORD eipPage = ctx->Eip & ~0xFFFu;
        if ((g_ep_page && (faultPage == g_ep_page || eipPage == g_ep_page)) ||
            (g_cpuid1_page && (faultPage == g_cpuid1_page || eipPage == g_cpuid1_page))) {
            if (ctx->Eip == g_cpuid1_va) {
                emulate_cpuid(ctx, g_cpuid2_va);
            } else {
                ctx->Dr0 = g_cpuid1_va;
                ctx->Dr6 = 0;
                ctx->Dr7 = (ctx->Dr7 & ~0x000F0003u) | 0x00000001u;
            }
            return EXCEPTION_CONTINUE_EXECUTION;
        }
    }

    if (code == EXCEPTION_SINGLE_STEP) {
        if (g_cpuid1_va && ctx->Eip == g_cpuid1_va) {
            emulate_cpuid(ctx, g_cpuid2_va);
            return EXCEPTION_CONTINUE_EXECUTION;
        }
        if (g_cpuid2_va && ctx->Eip == g_cpuid2_va) {
            emulate_cpuid(ctx, 0);
            return EXCEPTION_CONTINUE_EXECUTION;
        }
    }

    return EXCEPTION_CONTINUE_SEARCH;
}

BOOL WINAPI DllMain(HINSTANCE hinst, DWORD reason, LPVOID reserved) {
    (void)reserved;
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(hinst);
        if (is_asterios_game_exe()) {
            DWORD base = (DWORD)GetModuleHandleW(NULL);
            DWORD ep_va = get_exe_entry_va(base);
            DWORD c1 = base + ASTERIOS_CPUID1_RVA;
            DWORD c2 = base + ASTERIOS_CPUID2_RVA;
            if (ep_va && verify_cpuid_opcode(c1)) {
                g_cpuid1_va = c1;
                g_cpuid2_va = verify_cpuid_opcode(c2) ? c2 : 0;
                g_veh_handle = AddVectoredExceptionHandler(1, veh_handler);
                set_guard_page(ep_va, &g_ep_page);
                if ((c1 & ~0xFFFu) != (ep_va & ~0xFFFu)) {
                    set_guard_page(c1, &g_cpuid1_page);
                }
            }
        }
    } else if (reason == DLL_PROCESS_DETACH) {
        if (g_veh_handle) {
            RemoveVectoredExceptionHandler(g_veh_handle);
            g_veh_handle = NULL;
        }
    }
    return TRUE;
}
