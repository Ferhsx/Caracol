#include <windows.h>
#include <stdio.h>
#include <math.h>
#include <stdbool.h>
#include <shellapi.h>
#define IDI_ICON1 102

HWND hwndPainel;
HWND hwndCaracol;
HWND hwndBotao;
float velo = 2.0f;
int periodoImor = 180;
bool olhandoDireita = true;

// Variável para a Imagem
HBITMAP hSnail = NULL;

// --- TAMANHO certinho ---
int caracolWidth = 108;
int caracolHeight = 100;

void Autodestruicao() {
    char caminhoExe[MAX_PATH];
    GetModuleFileName(NULL, caminhoExe, MAX_PATH);

    FILE *bat = fopen("adeus.bat", "w");
    if (bat != NULL) {
        fprintf(bat, "@echo off\n");
        fprintf(bat, "ping 127.0.0.1 -n 3 > nul\n");
        fprintf(bat, "del /f /q \"%s\"\n", caminhoExe);
        fprintf(bat, "del \"%%~f0\"\n");
        fclose(bat);
    }
    ShellExecute(NULL, "open", "adeus.bat", NULL, NULL, SW_HIDE);
}

LRESULT CALLBACK PainelProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_CLOSE:
            MessageBox(hwnd, "O Painel esta trancado. Lide com o caracol.", "Erro", MB_OK | MB_ICONWARNING);
            return 0;

        case WM_COMMAND:
            if ((HWND)lParam == hwndBotao) {
                velo += 5.0f;
                SetWindowText(hwnd, "PAINEL DE CONTROLE - CARACOL FURIOSO!");
                MessageBox(hwnd, "Voce o irritou. Corra.", "Pessima Ideia", MB_OK);
            }
            break;

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

LRESULT CALLBACK CaracolProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_CLOSE: {
            MessageBox(hwnd, "Quem disse que você tem permissao para isso?", "Erro", MB_OK | MB_ICONWARNING);
            return 0;
        }

        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);

            if (hSnail) {
                HDC hdcMem = CreateCompatibleDC(hdc);
                SelectObject(hdcMem, hSnail);

                if (olhandoDireita) {
                    // Desenha normal (Direita)
                    BitBlt(hdc, 0, 0, caracolWidth, caracolHeight, hdcMem, 0, 0, SRCCOPY);
                } else {
                    // Desenha invertido (Esquerda) usando StretchBlt
                    StretchBlt(
                        hdc,
                        caracolWidth - 1, 0,  // Começa do canto direito da janela destino
                        -caracolWidth, caracolHeight, // Largura negativa faz o "flip" horizontal
                        hdcMem,
                        0, 0,
                        caracolWidth, caracolHeight,
                        SRCCOPY
                    );
                }
                DeleteDC(hdcMem);
            } else {
                HBRUSH brush = CreateSolidBrush(RGB(255, 0, 0));
                FillRect(hdc, &ps.rcPaint, brush);
                DeleteObject(brush);
            }

            EndPaint(hwnd, &ps);
            return 0;
        }
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {

    // Carrega a imagem
    hSnail = LoadImage(GetModuleHandle(NULL), MAKEINTRESOURCE(101), IMAGE_BITMAP, 0, 0, LR_DEFAULTCOLOR);

    HICON hIcone = LoadIcon(hInstance, "IDI_ICON1");
    WNDCLASS wcPainel = {0};
    wcPainel.lpfnWndProc = PainelProc;
    wcPainel.hInstance = hInstance;
    wcPainel.lpszClassName = "ClassePainel";
    wcPainel.hbrBackground = (HBRUSH)(COLOR_WINDOW+1);
    wcPainel.hIcon = hIcone;
    wcPainel.hCursor = LoadCursor(NULL, IDC_ARROW);
    RegisterClass(&wcPainel);

    WNDCLASS wcCaracol = {0};
    wcCaracol.lpfnWndProc = CaracolProc;
    wcCaracol.hInstance = hInstance;
    wcCaracol.lpszClassName = "ClasseCaracol";
    wcCaracol.hCursor = LoadCursor(NULL, IDC_ARROW);
    wcCaracol.hIcon = hIcone;
    RegisterClass(&wcCaracol);

    hwndPainel = CreateWindowEx(
        WS_EX_TOPMOST, "ClassePainel", "Painel de Controle",
        WS_OVERLAPPEDWINDOW | WS_CAPTION | WS_SYSMENU,
        100, 100, 300, 150, NULL, NULL, hInstance, NULL
    );

    hwndBotao = CreateWindow(
        "BUTTON", "Desativar Caracol",
        WS_TABSTOP | WS_CHILD | WS_VISIBLE | BS_DEFPUSHBUTTON,
        40, 40, 200, 30, hwndPainel, NULL, hInstance, NULL
    );

    hwndCaracol = CreateWindowEx(
        WS_EX_TOPMOST | WS_EX_LAYERED | WS_EX_TRANSPARENT,
        "ClasseCaracol", "",
        WS_POPUP,
        500, 500, caracolWidth, caracolHeight,
        NULL, NULL, hInstance, NULL
    );

    SetLayeredWindowAttributes(hwndCaracol, RGB(255, 255, 255), 0, LWA_COLORKEY);

    ShowWindow(hwndPainel, nCmdShow);
    ShowWindow(hwndCaracol, nCmdShow);

    MessageBox(NULL, "O Caracol acordou. O Painel de Controle apareceu. Boa sorte.", "Alerta", MB_OK | MB_ICONEXCLAMATION);

    MSG msg = {0};
    bool rodando = true;

    while (rodando) {
        while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
            if (msg.message == WM_QUIT) rodando = false;
        }

        if (!rodando) break;

        POINT mouse;
        GetCursorPos(&mouse);

        RECT rectCaracol;
        GetWindowRect(hwndCaracol, &rectCaracol);

        if (periodoImor > 0) {
            periodoImor--;
        }

        if (periodoImor == 0) {

            if (PtInRect(&rectCaracol, mouse)) {
                SetWindowText(hwndPainel, "SISTEMA COMPROMETIDO");
                MessageBox(hwndPainel, "O caracol encostou em voce. tchau... seu bobao", "MORTE", MB_ICONERROR | MB_OK);

                for (int i = 1; i <= 5; i++) {
                    char mensagem[100];
                    sprintf(mensagem, "Desinstalando pacotes cruciais %d/5...", i);
                    SetWindowText(hwndPainel, mensagem);
                    Sleep(1000);
                }

                SetWindowText(hwndPainel, "Adeus.");
                Sleep(1000);

                Autodestruicao();
                rodando = false;
                break;
            }

            int centroX = rectCaracol.left + (rectCaracol.right - rectCaracol.left) / 2;
            int centroY = rectCaracol.top + (rectCaracol.bottom - rectCaracol.top) / 2;

            float dx = (float)(mouse.x - centroX);
            float dy = (float)(mouse.y - centroY);
            float distancia = sqrt(dx * dx + dy * dy);

            if (distancia > 1.0f) {
                int novoX = rectCaracol.left + (int)((dx / distancia) * velo);
                int novoY = rectCaracol.top + (int)((dy / distancia) * velo);

                bool novaDirecao = (mouse.x > centroX);
                if (novaDirecao != olhandoDireita) {
                    olhandoDireita = novaDirecao;
                    InvalidateRect(hwndCaracol, NULL, TRUE); // Força o WM_PAINT a redesenhar
                }

                SetWindowPos(hwndCaracol, NULL, novoX, novoY, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
            }
        }

        Sleep(16);
    }

    return 0;
}