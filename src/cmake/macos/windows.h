#pragma once

#include <stddef.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>

typedef uint32_t DWORD;
typedef uint16_t *LPWSTR;
typedef char* LPSTR;
typedef void *LPVOID;
typedef struct _GUID {
    unsigned long  Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char  Data4[8];
} GUID;
typedef DWORD *LPDWORD;
typedef uint32_t ULONG;
typedef int32_t LONG;
typedef int32_t *LPLONG;
typedef uint32_t HRESULT;
typedef GUID IID;
typedef void *HANDLE;
typedef uint64_t LARGE_INTEGER;
typedef uint16_t WORD;
typedef char CHAR;
typedef uint16_t WCHAR;
typedef char BYTE;
typedef int32_t BOOL;
typedef uint32_t UINT;
typedef uint32_t WPARAM;
typedef uint32_t LPARAM;
typedef uint16_t USHORT;

typedef char *LPCSTR;
typedef char *PSTR;

#define MAX_PATH 2048
#define __stdcall

typedef void *LPRECT;
typedef void *LPRGNDATA;
typedef void *HWND;
typedef void *LPPALETTEENTRY;
typedef void *HDC;
typedef void *IUnknown;

typedef void *LPUNKNOWN;
typedef void *HKEY;
typedef void *POINT;
typedef int LRESULT;
// typedef void *IA3dSource;
typedef void *HINSTANCE;
