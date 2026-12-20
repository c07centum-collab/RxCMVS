#include <windows.h>
#include <stdio.h>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("使い方: ゲームの実行ファイル(.exe)をこの Loader.exe にドラッグ＆ドロップしてください。\n");
        system("pause");
        return 1;
    }

    char dllPath[MAX_PATH];
    GetFullPathNameA("VFS_Extract.dll", MAX_PATH, dllPath, NULL);

    if (GetFileAttributesA(dllPath) == INVALID_FILE_ATTRIBUTES) {
        printf("エラー: 同じフォルダに VFS_Extract.dll が見つかりません。\n");
        system("pause");
        return 1;
    }

    STARTUPINFOA si = { sizeof(si) };
    PROCESS_INFORMATION pi = { 0 };

    // ゲームを一時停止状態（CREATE_SUSPENDED）で起動し、起動直後の読み込みを逃さないようにする
    if (!CreateProcessA(argv[1], NULL, NULL, NULL, FALSE, CREATE_SUSPENDED, NULL, NULL, &si, &pi)) {
        printf("ゲームの起動に失敗しました (エラーコード: %lu)\n", GetLastError());
        system("pause");
        return 1;
    }

    // DLLパスをゲームメモリに書き込み、LoadLibraryAで読み込ませる
    void* pRemoteBuf = VirtualAllocEx(pi.hProcess, NULL, strlen(dllPath) + 1, MEM_COMMIT, PAGE_READWRITE);
    WriteProcessMemory(pi.hProcess, pRemoteBuf, dllPath, strlen(dllPath) + 1, NULL);

    HANDLE hThread = CreateRemoteThread(pi.hProcess, NULL, 0,
        (LPTHREAD_START_ROUTINE)GetProcAddress(GetModuleHandleA("kernel32.dll"), "LoadLibraryA"),
        pRemoteBuf, 0, NULL);

    if (hThread) {
        WaitForSingleObject(hThread, INFINITE);
        CloseHandle(hThread);
    }

    VirtualFreeEx(pi.hProcess, pRemoteBuf, 0, MEM_RELEASE);

    // 一時停止を解除してゲーム本編をスタート
    ResumeThread(pi.hThread);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);

    printf("VFS_Extract.dll の注入に成功しました！\n");
    return 0;
}
