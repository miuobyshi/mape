#include <Windows.h>
#include <winternl.h>
#include <string>
#include <cstdint>
#include <cstdio>
#include <base.h>

bool Base::Hooks::MultiClient()
{
#define STATUS_SUCCESS                ((NTSTATUS)0x00000000)
#define STATUS_INFO_LENGTH_MISMATCH  ((NTSTATUS)0xC0000004)
#define SystemHandleInformation      ((SYSTEM_INFORMATION_CLASS)16)
#define ObjectNameInformation        ((OBJECT_INFORMATION_CLASS)1)

    typedef struct _SYSTEM_HANDLE_TABLE_ENTRY_INFO {
        USHORT UniqueProcessId;
        USHORT CreatorBackTraceIndex;
        UCHAR ObjectTypeIndex;
        UCHAR HandleAttributes;
        USHORT HandleValue;
        PVOID Object;
        ULONG GrantedAccess;
    } SYSTEM_HANDLE_TABLE_ENTRY_INFO, * PSYSTEM_HANDLE_TABLE_ENTRY_INFO;

    typedef struct _SYSTEM_HANDLE_INFORMATION {
        ULONG NumberOfHandles;
        SYSTEM_HANDLE_TABLE_ENTRY_INFO Handles[1];
    } SYSTEM_HANDLE_INFORMATION, * PSYSTEM_HANDLE_INFORMATION;

    typedef struct _OBJECT_NAME_INFORMATION {
        UNICODE_STRING Name;
    } OBJECT_NAME_INFORMATION, * POBJECT_NAME_INFORMATION;

    typedef NTSTATUS(NTAPI* NtQuerySystemInformation_t)(
        SYSTEM_INFORMATION_CLASS, PVOID, ULONG, PULONG);

    typedef NTSTATUS(NTAPI* NtQueryObject_t)(
        HANDLE, OBJECT_INFORMATION_CLASS, PVOID, ULONG, PULONG);

    static NtQuerySystemInformation_t _NtQuerySystemInformation =
        reinterpret_cast<NtQuerySystemInformation_t>(
            GetProcAddress(GetModuleHandleA("ntdll.dll"), "NtQuerySystemInformation"));

    static NtQueryObject_t _NtQueryObject =
        reinterpret_cast<NtQueryObject_t>(
            GetProcAddress(GetModuleHandleA("ntdll.dll"), "NtQueryObject"));

    if (!_NtQuerySystemInformation || !_NtQueryObject)
        return false;

    DWORD handleCount = 1024;
    DWORD dwLength = 0;
    PSYSTEM_HANDLE_INFORMATION infoSet = nullptr;

    do {
        free(infoSet);
        infoSet = (PSYSTEM_HANDLE_INFORMATION)malloc(4 + sizeof(SYSTEM_HANDLE_TABLE_ENTRY_INFO) * handleCount);
        if (!infoSet)
            return false;

        NTSTATUS status = _NtQuerySystemInformation(SystemHandleInformation, infoSet,
            4 + sizeof(SYSTEM_HANDLE_TABLE_ENTRY_INFO) * handleCount, &dwLength);

        if (status == STATUS_SUCCESS)
            break;

        if (status != STATUS_INFO_LENGTH_MISMATCH) {
            free(infoSet);
            return false;
        }

        handleCount *= 2;
    } while (true);

    for (ULONG i = 0; i < infoSet->NumberOfHandles; ++i)
    {
        const auto& handleInfo = infoSet->Handles[i];

        if (handleInfo.UniqueProcessId != GetCurrentProcessId())
            continue;

        HANDLE hTarget = (HANDLE)(ULONG_PTR)handleInfo.HandleValue;

        BYTE buffer[0x1000] = { 0 };
        POBJECT_NAME_INFORMATION pObjNameInfo = (POBJECT_NAME_INFORMATION)buffer;
        DWORD retLen = 0;

        NTSTATUS status = _NtQueryObject(
            hTarget,
            ObjectNameInformation,
            pObjNameInfo,
            sizeof(buffer),
            &retLen
        );

        if (status != STATUS_SUCCESS || !pObjNameInfo->Name.Buffer)
            continue;

        std::wstring objName(pObjNameInfo->Name.Buffer, pObjNameInfo->Name.Length / sizeof(WCHAR));

        if (objName.find(L"WvsClientMtx") != std::wstring::npos)
        {
            HANDLE dupHandle = nullptr;
            if (DuplicateHandle(GetCurrentProcess(), hTarget, GetCurrentProcess(), &dupHandle, 0, FALSE, DUPLICATE_CLOSE_SOURCE))
            {
                CloseHandle(dupHandle);
            }
            break;
        }
    }

    free(infoSet);
    return true;
}
