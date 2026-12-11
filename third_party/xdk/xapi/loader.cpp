#include "xapi/loader.h"
#include "xapi/xerror.h"
#include "xbox/xboxkrnl.h"

BOOL XGetModuleSection(HANDLE hModule, LPCSTR szSectionName, PVOID *pSectionData, ULONG *pSectionSize)
{
    NTSTATUS Status;

    Status = XexGetModuleSection(hModule, szSectionName, pSectionData, pSectionSize);

    if (Status < 0)
    {
        XapiSetLastNTError(Status);
        return 0;
    }

    return 1;
}
