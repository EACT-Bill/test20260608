#include <assert.h>
#include "scene.h"

// ============ Shutdown Screen Layer6 ==========================================
ITULayer *Shud_Layer6;

ITUBackground *Shud_Background1;

ITUIcon *Shud_Ellipsis_tmpl_dot_Icon_0;

ITUContainer *Shud_Ellipsis_Container;
ITUContainer *Shud_Ellipsis_Template_Container;

ITUIcon *Shud_Ellipsis_dot_Icon_1;
ITUIcon *Shud_Ellipsis_dot_Icon_2;
ITUIcon *Shud_Ellipsis_dot_Icon_3;

ITUText *Shud_Main_Text1;

static const uint8_t fade_out_alpha_table[] = {0, 25, 51, 76, 102, 127, 153, 178, 204, 255};

void Shud_Layer_init() {
    if (!Shud_Layer6) {
        Shud_Layer6 = ituSceneFindWidget(&theScene, "Shud_Layer6");
        assert(Shud_Layer6);
    }

    if (!Shud_Background1) {
        Shud_Background1 = ituSceneFindWidget(&theScene, "Shud_Background1");
        assert(Shud_Background1);
        Shud_Background1->icon.widget.color.alpha = 0;  // 將背景設成100%透明
    }

    if (!Shud_Main_Text1) {
        Shud_Main_Text1 = ituSceneFindWidget(&theScene, "Shud_Main_Text1");
        assert(Shud_Main_Text1);

        ituTextSetString_SemiBold(Shud_Main_Text1, "See you");
    }

    // 透明度重置 (淡出效果)
    Shud_Background1->icon.widget.alpha = 255;
}

void release_Shud_Ellipsis() {
    // 釋放掉3個dot
    if (Shud_Ellipsis_dot_Icon_3) {
        if (Shud_Ellipsis_dot_Icon_3->surf != NULL) {
            ituDestroySurface(Shud_Ellipsis_dot_Icon_3->surf);
            Shud_Ellipsis_dot_Icon_3->surf = NULL;
        }

        Shud_Ellipsis_Container->widget.tree.child->sibling->sibling = NULL;
        free(Shud_Ellipsis_dot_Icon_3);
        Shud_Ellipsis_dot_Icon_3 = NULL;
    }

    if (Shud_Ellipsis_dot_Icon_2) {
        if (Shud_Ellipsis_dot_Icon_2->surf != NULL) {
            ituDestroySurface(Shud_Ellipsis_dot_Icon_2->surf);
            Shud_Ellipsis_dot_Icon_2->surf = NULL;
        }

        Shud_Ellipsis_Container->widget.tree.child->sibling = NULL;
        free(Shud_Ellipsis_dot_Icon_2);
        Shud_Ellipsis_dot_Icon_2 = NULL;
    }

    if (Shud_Ellipsis_dot_Icon_1) {
        if (Shud_Ellipsis_dot_Icon_1->surf != NULL) {
            ituDestroySurface(Shud_Ellipsis_dot_Icon_1->surf);
            Shud_Ellipsis_dot_Icon_1->surf = NULL;
        }

        Shud_Ellipsis_Container->widget.tree.child = NULL;
        free(Shud_Ellipsis_dot_Icon_1);
        Shud_Ellipsis_dot_Icon_1 = NULL;
    }
}

void Shud_Ellipsis_init() {
    // 初始化放3個dot的容器
    if (!Shud_Ellipsis_Container) {
        Shud_Ellipsis_Container = ituSceneFindWidget(&theScene, "Shud_Ellipsis_Container");
        assert(Shud_Ellipsis_Container);

        if (!Shud_Ellipsis_Template_Container) {
            Shud_Ellipsis_Template_Container = ituSceneFindWidget(&theScene, "Shud_Ellipsis_Template_Container");
            assert(Shud_Ellipsis_Template_Container);
        }

        if (!Shud_Ellipsis_tmpl_dot_Icon_0) {
            Shud_Ellipsis_tmpl_dot_Icon_0 = ituSceneFindWidget(&theScene, "Shud_Ellipsis_tmpl_dot_Icon_0");
            assert(Shud_Ellipsis_tmpl_dot_Icon_0);

            Shud_Ellipsis_tmpl_dot_Icon_0->widget.color.alpha = 0x4D;  // 透明度調整成30%
        }

        // 釋放掉原本助力等級顏色的3個dot
        release_Shud_Ellipsis();

        // 先複製3個 灰色 dot, 修改名稱後, 放入容器 (Shud_Ellipsis_Container)
        ituIconClone((ITUWidget *)Shud_Ellipsis_tmpl_dot_Icon_0, (ITUWidget **)&Shud_Ellipsis_dot_Icon_1);
        ituWidgetSetName(Shud_Ellipsis_dot_Icon_1, "Shud_Ellipsis_dot_Icon_1");
        ituWidgetAdd(Shud_Ellipsis_Container, Shud_Ellipsis_dot_Icon_1);

        ituIconClone((ITUWidget *)Shud_Ellipsis_tmpl_dot_Icon_0, (ITUWidget **)&Shud_Ellipsis_dot_Icon_2);
        ituWidgetSetName(Shud_Ellipsis_dot_Icon_2, "Shud_Ellipsis_dot_Icon_2");
        ituWidgetAdd(Shud_Ellipsis_Container, Shud_Ellipsis_dot_Icon_2);

        ituIconClone((ITUWidget *)Shud_Ellipsis_tmpl_dot_Icon_0, (ITUWidget **)&Shud_Ellipsis_dot_Icon_3);
        ituWidgetSetName(Shud_Ellipsis_dot_Icon_3, "Shud_Ellipsis_dot_Icon_3");
        ituWidgetAdd(Shud_Ellipsis_Container, Shud_Ellipsis_dot_Icon_3);

        // 確認 Shud_Ellipsis_dot_Icon_1 的 surf 目前是 NULL(已釋放Heap空間) 才去讀取PNG圖檔
        if (Shud_Ellipsis_dot_Icon_1->surf == NULL) {
            ituIconLoadPngFile(Shud_Ellipsis_dot_Icon_1, "B:/image/pageIndexPoint_01.png");
        }

        // 確認 Shud_Ellipsis_dot_Icon_2 的 surf 目前是 NULL(已釋放Heap空間) 才去讀取PNG圖檔
        if (Shud_Ellipsis_dot_Icon_2->surf == NULL) {
            ituIconLoadPngFile(Shud_Ellipsis_dot_Icon_2, "B:/image/pageIndexPoint_01.png");
        }

        // 確認 Shud_Ellipsis_dot_Icon_3 的 surf 目前是 NULL(已釋放Heap空間) 才去讀取PNG圖檔
        if (Shud_Ellipsis_dot_Icon_3->surf == NULL) {
            ituIconLoadPngFile(Shud_Ellipsis_dot_Icon_3, "B:/image/pageIndexPoint_01.png");
        }

        // 3個dot 調整到 正確位置
        Shud_Ellipsis_dot_Icon_1->widget.rect.x = 0;
        Shud_Ellipsis_dot_Icon_2->widget.rect.x = 20;
        Shud_Ellipsis_dot_Icon_3->widget.rect.x = 40;
    }
}

void Shud_Ellipsis_play(uint8_t play) {
    static uint32_t tcnt;
    static uint8_t  step;

    if (play) {                // 播放 Ellipsis 跑馬燈 動畫
        if (tcnt % 17 == 0) {  // 300 ms

            if (step == 0) {
                Shud_Ellipsis_dot_Icon_1->widget.color.alpha = 0xFF;
                Shud_Ellipsis_dot_Icon_2->widget.color.alpha = 0x4D;
                Shud_Ellipsis_dot_Icon_3->widget.color.alpha = 0x4D;
            }
            if (step == 1) {
                Shud_Ellipsis_dot_Icon_1->widget.color.alpha = 0xFF;
                Shud_Ellipsis_dot_Icon_2->widget.color.alpha = 0xFF;
                Shud_Ellipsis_dot_Icon_3->widget.color.alpha = 0x4D;
            }
            if (step == 2) {
                Shud_Ellipsis_dot_Icon_1->widget.color.alpha = 0x4D;
                Shud_Ellipsis_dot_Icon_2->widget.color.alpha = 0xFF;
                Shud_Ellipsis_dot_Icon_3->widget.color.alpha = 0xFF;
            }
            if (step == 3) {
                Shud_Ellipsis_dot_Icon_1->widget.color.alpha = 0x4D;
                Shud_Ellipsis_dot_Icon_2->widget.color.alpha = 0x4D;
                Shud_Ellipsis_dot_Icon_3->widget.color.alpha = 0xFF;
            }
            if (step == 4) {
                Shud_Ellipsis_dot_Icon_1->widget.color.alpha = 0x4D;
                Shud_Ellipsis_dot_Icon_2->widget.color.alpha = 0x4D;
                Shud_Ellipsis_dot_Icon_3->widget.color.alpha = 0x4D;
            }
            step++;
            step = step % 5;
        }
    }
    else {  // 停止 Ellipsis 跑馬燈
        Shud_Ellipsis_dot_Icon_1->widget.color.alpha = 0x4D;
        Shud_Ellipsis_dot_Icon_2->widget.color.alpha = 0x4D;
        Shud_Ellipsis_dot_Icon_3->widget.color.alpha = 0x4D;
        step                                         = 0;
    }

    tcnt++;
}

static uint16_t shutdown_show_time;  // *17ms

void Shutdown_ui_show_timeout_reset() {
    shutdown_show_time = 589;        // 10秒
}

void Shutdown_ui_process() {
    static uint8_t Shud_Background1_Visible_chk;
    static uint8_t fade_out_cnt;

    Shud_Layer_init();

    // 判斷助推 UI 頁面要顯示還是隱藏
    if (shutdown_show_time > 0) {
        Shud_Ellipsis_play(1);

        if (shutdown_show_time == 1) {
            // ituWidgetSetVisible(Shud_Background1, false);
            fade_out_cnt = sizeof(fade_out_alpha_table);  // 設置淡出效果 cnt
        }
        shutdown_show_time--;
    }

    if (fade_out_cnt > 0) {
        fade_out_cnt--;

        Shud_Background1->icon.widget.alpha = fade_out_alpha_table[fade_out_cnt];  // 設定alpha->淡出效果

        // 確認 Shud_Background1 的 fade out 效果結束了
        if (fade_out_cnt == 0) {  // 淡出結束

            // 釋放3個dot
            release_Shud_Ellipsis();

            Shud_Ellipsis_Container = NULL;

            ituWidgetSetVisible(Shud_Layer6, false);
        }
    }
}

void Shutdown_ui_show() {
    // 關機顯示時間重置 10秒
    Shutdown_ui_show_timeout_reset();

    Shud_Ellipsis_init();

    ituWidgetSetVisible(Shud_Background1, true);
    ituWidgetSetVisible(Shud_Layer6, true);
}

uint8_t Is_Shutdown_ui_show() {  // 確認 助推畫面是否顯示中

    Shud_Layer_init();

    return ituWidgetIsVisible(Shud_Layer6);
}

void Shutdown_ui_hide() {
    Shud_Layer_init();

    // 釋放3個dot
    release_Shud_Ellipsis();
    Shud_Ellipsis_Container = NULL;

    if (ituWidgetIsVisible(Shud_Layer6)) {
        ituWidgetSetVisible(Shud_Layer6, false);
    }
}
// ============ Shutdown Screen Layer6 ==========================================
