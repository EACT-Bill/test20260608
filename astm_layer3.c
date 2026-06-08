#include <assert.h>
#include "scene.h"

// ================================= Assist Menu ======================================================================
ITULayer *Astm_Layer3;

ITUSprite *FC_Sprite;
ITUSprite *GB_Sprite;
ITUSprite *WB_Sprite;
ITUSprite *WT_Sprite;
ITUSprite *GT_Sprite;

ITUBackground *Astm_Background;
ITUContainer  *Astm_Container;

ITUText *Astm_Text1;

static uint8_t start_up = 0;

void AstMenu_ui_init() {
    if (!Astm_Layer3) {
        Astm_Layer3 = ituSceneFindWidget(&theScene, "Astm_Layer3");
        assert("Astm_Layer3");
        ituWidgetSetVisible(Astm_Layer3, false);
    }

    if (!Astm_Background) {
        Astm_Background = ituSceneFindWidget(&theScene, "Astm_Background");
        assert("Astm_Background");
        Astm_Background->icon.widget.effects[2]  = ITU_EFFECT_FADE;
        Astm_Background->icon.widget.color.alpha = 0;  // 將背景設成100%透明
        ituWidgetSetVisible(Astm_Background, false);
    }

    if (!Astm_Container) {
        Astm_Container = ituSceneFindWidget(&theScene, "Astm_Container");
        assert("Astm_Container");
    }

    if (!FC_Sprite) {
        FC_Sprite = ituSceneFindWidget(&theScene, "FC_Sprite");
        assert("FC_Sprite");
    }

    if (!GB_Sprite) {
        GB_Sprite = ituSceneFindWidget(&theScene, "GB_Sprite");
        assert("GB_Sprite");
    }

    if (!WB_Sprite) {
        WB_Sprite = ituSceneFindWidget(&theScene, "WB_Sprite");
        assert("WB_Sprite");
    }

    if (!WT_Sprite) {
        WT_Sprite = ituSceneFindWidget(&theScene, "WT_Sprite");
        assert("WT_Sprite");
    }

    if (!GT_Sprite) {
        GT_Sprite = ituSceneFindWidget(&theScene, "GT_Sprite");
        assert("GT_Sprite");
    }

    if (!Astm_Text1) {
        Astm_Text1 = ituSceneFindWidget(&theScene, "Astm_Text1");
        assert("Astm_Text1");
        Astm_Text1->widget.color = *color_assist[0];

        ituTextSetFontSize(Astm_Text1, 25);
        Astm_Text1->widget.rect.y      = 273;
        Astm_Text1->widget.rect.height = 100;
    }
}

uint8_t Is_AstMenu_ui_show() {  // 確認 Assist Menu是否顯示中

    AstMenu_ui_init();

    return ituWidgetIsVisible(Astm_Layer3);
}

void set_AstMenu_ui_level(uint8_t value) {
    AstMenu_ui_init();

    ituSpriteGoto(FC_Sprite, value);
    ituSpriteGoto(GB_Sprite, value);
    ituSpriteGoto(WB_Sprite, value);
    ituSpriteGoto(WT_Sprite, value);
    ituSpriteGoto(GT_Sprite, value);

    // 修改剩餘里程 文字顏色
    Astm_Text1->widget.color = *color_assist[value];
}

// 輸入 1. 單位 (metric = 0, imperial = 1)   2.剩餘里程 km
void set_AstMenu_remain_range(uint8_t sys_unit, uint16_t dist_km) {
    AstMenu_ui_init();

    if (Astm_Text1) {
        uint8_t remain_range_ui_str[20] = {0};

        if (sys_unit == 0) {  // 公制 顯示公里 km
            if (dist_km == 0xFFFF) {
                sprintf(remain_range_ui_str, "--km");
            }
            else {
                sprintf(remain_range_ui_str, "%dkm", dist_km);
            }
        }
        else if (sys_unit == 1) {  // 英制  顯示英里 mi

            if (dist_km == 0xFFFF) {
                sprintf(remain_range_ui_str, "--mi");
            }
            else {
                uint16_t dist_mi;

                dist_mi = (dist_km * 6214) / 10000;
                sprintf(remain_range_ui_str, "%dmi", dist_mi);
            }
        }

        ituTextSetString(Astm_Text1, remain_range_ui_str);
    }
}

void AstMenu_ui_hide() {
    AstMenu_ui_init();

    ituWidgetSetVisible(Astm_Background, false);
    ituWidgetSetVisible(Astm_Layer3, false);
}
static uint8_t assist_level_chk = 0xFF;

void AstMenu_ui_process(uint8_t assist_level_now) {
    static int8_t   assist_change;
    static int16_t  mov_pos_y;
    static uint8_t  assist_level_old;
    static uint8_t  assist_level_new;
    static uint16_t assist_menu_show;
    // static uint8_t  assist_level_chk;

    AstMenu_ui_init();

    // 確認助力等級是否改變
    if (assist_level_chk != assist_level_now) {
        if (start_up == 1) {
            assist_change = assist_level_now - assist_level_chk;

            assist_level_old = assist_level_chk;
            assist_level_new = assist_level_now;

            mov_pos_y        = 0;
            assist_menu_show = 117;  // 設定顯示2秒

            ituWidgetSetVisible(Astm_Layer3, true);
            ituWidgetSetVisible(Astm_Background, true);

            printf("assist change: %d\n", assist_change);
        }
        else if (start_up == 0) {
            start_up = 1;
        }

        assist_level_chk = assist_level_now;
    }

    if (assist_menu_show > 0) {
        Astm_Background->icon.widget.alpha = 254;
        if (assist_menu_show == 1) {  // 顯示2秒後 隱藏 Assist Menu

            ituWidgetSetVisible(Astm_Background, false);
        }
        assist_menu_show--;
    }

    static uint8_t Astm_Background_IsVisible;

    // 確認 Astm_Background Fade 特效是否結束
    if (Astm_Background_IsVisible != ituWidgetIsVisible(Astm_Background)) {
        Astm_Background_IsVisible = ituWidgetIsVisible(Astm_Background);

        if (Astm_Background_IsVisible == 0) {
            ituWidgetSetVisible(Astm_Layer3, false);
        }
    }

    // Assist Menu 往上滑動
    if (assist_change >= 1) {
        if (mov_pos_y <= 50) {
            if (mov_pos_y < 50) {
                Astm_Container->widget.rect.y = mov_pos_y;
            }

            if (mov_pos_y == 50) {
                set_AstMenu_ui_level(assist_level_new);
                Astm_Container->widget.rect.y = 0;

                assist_change = 0;
            }

            if (mov_pos_y < 30) {
                mov_pos_y += 10;
            }
            else {
                mov_pos_y += 5;
            }
        }
    }

    // Assist Menu 往下滑動
    if (assist_change <= -1) {
        if (mov_pos_y >= -50) {
            if (mov_pos_y > -50) {
                Astm_Container->widget.rect.y = mov_pos_y;
            }

            if (mov_pos_y == -50) {
                set_AstMenu_ui_level(assist_level_new);
                Astm_Container->widget.rect.y = 0;

                assist_change = 0;
            }

            if (mov_pos_y > -30) {
                mov_pos_y -= 10;
            }
            else {
                mov_pos_y -= 5;
            }
        }
    }
}

void AstMenu_skip_start_up() {
    start_up = 1;
}
// ================================= Assist Menu ======================================================================
