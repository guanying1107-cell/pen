#include <iostream>
#include <windows.h>
#include <string>
#include "rlutil.h"

using namespace std;

int main() {
    // 1. 環境初始化
    SetConsoleOutputCP(65001);   // 解決中文亂碼
    rlutil::saveDefaultColor();
    rlutil::hidecursor();
    rlutil::cls();

    int x = 20, y = 10;          // 起始座標
    int curColor = rlutil::BLUE; // 預設藍色
    bool isDrawing = true;       // 預設為落筆狀態

    while (true) {
        // 2. 顯示即時資訊 (座標與狀態)
        rlutil::locate(1, 1);
        rlutil::setColor(rlutil::WHITE);
        rlutil::setBackgroundColor(rlutil::BLACK);
        cout << "【終端機繪圖板】座標: (" << x << ", " << y << ")  状态: " 
             << (isDrawing ? "● 落筆中" : "○ 起筆中 (移動不留痕跡)") << "      ";
        
        rlutil::locate(1, 2);
        cout << "移動: 方向鍵 | 切換起/落筆: 空白鍵 | 顏色: 1-4 | 清除: C | 離開: ESC";
        rlutil::locate(1, 3);
        cout << string(75, '-');

        // 3. 處理繪圖邏輯
        rlutil::locate(x, y);
        if (isDrawing) {
            rlutil::setBackgroundColor(curColor);
            cout << " " << flush; // 落筆時畫出顏色
        } else {
            // 起筆時只顯示一個短暫的提示符號，代表目前位置
            rlutil::setColor(rlutil::GREY);
            rlutil::setBackgroundColor(rlutil::BLACK);
            cout << "+" << flush; 
            rlutil::msleep(50); // 稍微延遲讓提示符號閃爍
            rlutil::locate(x, y);
            cout << " " << flush; // 移開後清掉提示
        }

        // 4. 偵測按鍵
        if (kbhit()) {
            int k = rlutil::getkey();

            if (k == rlutil::KEY_ESCAPE) break;
            
            // 移動 (限制範圍避免蓋掉說明欄)
            if (k == rlutil::KEY_UP && y > 4) y--;
            if (k == rlutil::KEY_DOWN && y < rlutil::trows()) y++;
            if (k == rlutil::KEY_LEFT && x > 1) x--;
            if (k == rlutil::KEY_RIGHT && x < rlutil::tcols()) x++;

            // 空白鍵切換起落筆 (Space 的 ASCII 碼是 32)
            if (k == 32) {
                isDrawing = !isDrawing;
            }

            // 切換顏色
            if (k == '1') curColor = rlutil::RED;
            if (k == '2') curColor = rlutil::GREEN;
            if (k == '3') curColor = rlutil::YELLOW;
            if (k == '4') curColor = rlutil::BLUE;
            
            // 清除
            if (k == 'c' || k == 'C') {
                rlutil::setBackgroundColor(rlutil::BLACK);
                rlutil::cls();
            }
        }
        rlutil::msleep(10);
    }

    rlutil::showcursor();
    rlutil::resetColor();
    return 0;
}