#include <assert.h>
#include "scene.h"
#pragma execution_character_set("utf-8")

// ============ Walk Assist Layer4 ====================================
ITULayer *Wast_Layer4;

ITUBackground *Wast_Background1;

ITUIcon *Wast_Ellipsis_tmpl_dot_Icon[7];

ITUContainer *Wast_Ellipsis_Container;

ITUIcon *Wast_Ellipsis_dot_Icon_1;
ITUIcon *Wast_Ellipsis_dot_Icon_2;
ITUIcon *Wast_Ellipsis_dot_Icon_3;

ITUText *Wast_Mode_Text1;
ITUText *Wast_Status_Text2;

ITUScrollText *Wast_ScrollText1;

void release_Wast_Ellipsis(){

    // 釋放掉原本助力等級顏色的3個dot
    if (Wast_Ellipsis_dot_Icon_3) {
        Wast_Ellipsis_Container->widget.tree.child->sibling->sibling = NULL;
        free(Wast_Ellipsis_dot_Icon_3);
        Wast_Ellipsis_dot_Icon_3 = NULL;
    }

    if (Wast_Ellipsis_dot_Icon_2) {
        Wast_Ellipsis_Container->widget.tree.child->sibling = NULL;
        free(Wast_Ellipsis_dot_Icon_2);
        Wast_Ellipsis_dot_Icon_2 = NULL;
    }

    if (Wast_Ellipsis_dot_Icon_1) {
        Wast_Ellipsis_Container->widget.tree.child = NULL;
        free(Wast_Ellipsis_dot_Icon_1);
        Wast_Ellipsis_dot_Icon_1 = NULL;
    }
}

void Wast_Layer_init(){

    if (!Wast_Layer4) {
        Wast_Layer4 = ituSceneFindWidget(&theScene, "Wast_Layer4");
        assert(Wast_Layer4); 
    }

    if (!Wast_Background1) {
        Wast_Background1 = ituSceneFindWidget(&theScene, "Wast_Background1");
        assert(Wast_Background1);
        Wast_Background1->icon.widget.color.alpha = 0;              // 將背景設成100%透明
        //Wast_Background1->icon.widget.effects[2] = ITU_EFFECT_FADE; // 設定淡出隱藏動畫
    }

    if (!Wast_Mode_Text1) {
        Wast_Mode_Text1 = ituSceneFindWidget(&theScene, "Wast_Mode_Text1");
        assert(Wast_Mode_Text1);

        ituTextSetString_SemiBold(Wast_Mode_Text1,"Walk assist"); 
    }

    if (!Wast_Status_Text2) {
        Wast_Status_Text2 = ituSceneFindWidget(&theScene, "Wast_Status_Text2");
        assert(Wast_Status_Text2);
        ituTextSetBriefLongWord(Wast_Status_Text2, true);
    }

    if (!Wast_ScrollText1) {
        Wast_ScrollText1 = ituSceneFindWidget(&theScene, "Wast_ScrollText1");
        assert(Wast_ScrollText1);
        Wast_ScrollText1->scrollDelay = 2;
        Wast_ScrollText1->stopDelay   = 30;
    }

}

void Wast_Ellipsis_init(uint8_t assist_level){

    // 初始化放3個dot的容器
    if (!Wast_Ellipsis_Container) {
        Wast_Ellipsis_Container = ituSceneFindWidget(&theScene, "Wast_Ellipsis_Container");
        assert(Wast_Ellipsis_Container);

        // 初始化7個助力等級dot Icon樣版
        for (int i = 0; i < 7; i++) {
            if (!Wast_Ellipsis_tmpl_dot_Icon[i]) {
                uint8_t icon_name[30];
                sprintf(icon_name, "Wast_Ellipsis_tmpl_dot_Icon_%d", i);
                Wast_Ellipsis_tmpl_dot_Icon[i] = ituSceneFindWidget(&theScene, icon_name);
                assert(Wast_Ellipsis_tmpl_dot_Icon[i]);
                Wast_Ellipsis_tmpl_dot_Icon[i]->widget.color.alpha = 0x4D; // 透明度調整成30%
            }
        }

        // 釋放掉原本助力等級顏色的3個dot
        release_Wast_Ellipsis();

        // 先複製3個 灰色 dot, 修改名稱後, 放入容器 (Wast_Ellipsis_Container)
        ituIconClone((ITUWidget*)Wast_Ellipsis_tmpl_dot_Icon[assist_level], (ITUWidget**)&Wast_Ellipsis_dot_Icon_1);
        ituWidgetSetName(Wast_Ellipsis_dot_Icon_1, "Wast_Ellipsis_dot_Icon_1");
        ituWidgetAdd(Wast_Ellipsis_Container, Wast_Ellipsis_dot_Icon_1);

        ituIconClone((ITUWidget*)Wast_Ellipsis_tmpl_dot_Icon[assist_level], (ITUWidget**)&Wast_Ellipsis_dot_Icon_2);
        ituWidgetSetName(Wast_Ellipsis_dot_Icon_2, "Wast_Ellipsis_dot_Icon_2");
        ituWidgetAdd(Wast_Ellipsis_Container, Wast_Ellipsis_dot_Icon_2);

        ituIconClone((ITUWidget*)Wast_Ellipsis_tmpl_dot_Icon[assist_level], (ITUWidget**)&Wast_Ellipsis_dot_Icon_3);
        ituWidgetSetName(Wast_Ellipsis_dot_Icon_3, "Wast_Ellipsis_dot_Icon_3");
        ituWidgetAdd(Wast_Ellipsis_Container, Wast_Ellipsis_dot_Icon_3);

        // 3個dot 調整到 正確位置
        Wast_Ellipsis_dot_Icon_1->widget.rect.x =  0;
        Wast_Ellipsis_dot_Icon_2->widget.rect.x = 20;
        Wast_Ellipsis_dot_Icon_3->widget.rect.x = 40;
    }

}


void Wast_Ellipsis_play(uint8_t play){

    static uint32_t tcnt;
    static uint8_t  step;

    if (play) { // 播放 Ellipsis 跑馬燈 動畫
        if (tcnt % 17 == 0) { // 300 ms

            if (step == 0) {
                Wast_Ellipsis_dot_Icon_1->widget.color.alpha = 0xFF;
                Wast_Ellipsis_dot_Icon_2->widget.color.alpha = 0x4D;
                Wast_Ellipsis_dot_Icon_3->widget.color.alpha = 0x4D;
            }
            if (step == 1) {
                Wast_Ellipsis_dot_Icon_1->widget.color.alpha = 0xFF;
                Wast_Ellipsis_dot_Icon_2->widget.color.alpha = 0xFF;
                Wast_Ellipsis_dot_Icon_3->widget.color.alpha = 0x4D;
            }
            if (step == 2) {
                Wast_Ellipsis_dot_Icon_1->widget.color.alpha = 0x4D;
                Wast_Ellipsis_dot_Icon_2->widget.color.alpha = 0xFF;
                Wast_Ellipsis_dot_Icon_3->widget.color.alpha = 0xFF;
            }
            if (step == 3) {
                Wast_Ellipsis_dot_Icon_1->widget.color.alpha = 0x4D;
                Wast_Ellipsis_dot_Icon_2->widget.color.alpha = 0x4D;
                Wast_Ellipsis_dot_Icon_3->widget.color.alpha = 0xFF;
            }
            if (step == 4) {
                Wast_Ellipsis_dot_Icon_1->widget.color.alpha = 0x4D;
                Wast_Ellipsis_dot_Icon_2->widget.color.alpha = 0x4D;
                Wast_Ellipsis_dot_Icon_3->widget.color.alpha = 0x4D;
            }
            step++;
            step = step % 5;
        }

    } else { // 停止 Ellipsis 跑馬燈
        Wast_Ellipsis_dot_Icon_1->widget.color.alpha = 0x4D;
        Wast_Ellipsis_dot_Icon_2->widget.color.alpha = 0x4D;
        Wast_Ellipsis_dot_Icon_3->widget.color.alpha = 0x4D;
        step = 0;
    }

    tcnt++;
}

static uint16_t walk_assist_show_time; // *17ms

void WalkAst_ui_show_timeout_reset(uint8_t time){
    walk_assist_show_time = time;
}

static uint8_t enable_chk = 0xFF;
static uint8_t lang_chk   = 0xFF;

void WalkAst_ui_working(uint8_t enable, uint8_t lang){

    Wast_Layer_init();

    // 確認助推開關狀態是否改變 or 改變語系
    if (enable_chk != enable || lang_chk != lang) {
        enable_chk = enable;
        lang_chk   = lang;

        if (enable_chk == 0) {
            // "Press and hold the down key"
            ituTextSetString(Wast_Status_Text2,       get_str_by_lang("Press and hold the down key", lang));
            ituTextSetString(&Wast_ScrollText1->text, get_str_by_lang("Press and hold the down key", lang));

            switch (lang) {
            case LANG_DE:
            case LANG_FR:
            case LANG_IT:
                // Scrolling Display
                ituWidgetSetVisible(Wast_ScrollText1, true);
                ituWidgetSetVisible(Wast_Status_Text2, false);
                break;
            default:
                // Normal Display
                ituWidgetSetVisible(Wast_ScrollText1, false);
                ituWidgetSetVisible(Wast_Status_Text2, true);
                break;
            }
        }
        if (enable_chk == 1) {
            // "Operating"
            ituTextSetString(Wast_Status_Text2,       get_str_by_lang("Operating", lang));
            ituTextSetString(&Wast_ScrollText1->text, get_str_by_lang("Operating", lang));

            // Normal Display
            ituWidgetSetVisible(Wast_ScrollText1, false);
            ituWidgetSetVisible(Wast_Status_Text2, true);
        }
    }

    // 如果助推狀態持續啟動, 重置 WalkAst_ui 顯示時間
    if (enable_chk == 1)
        WalkAst_ui_show_timeout_reset(10);

    // 依照助推啟動狀態讓 Ellipsis播放或停止
    Wast_Ellipsis_play(enable_chk);
}

void WalkAst_ui_process(){

    static uint8_t Wast_Background1_Visible_chk;

    Wast_Layer_init();

    // 判斷助推 UI 頁面要顯示還是隱藏
    if (walk_assist_show_time > 0) {

        if (walk_assist_show_time == 1) {
            ituWidgetSetVisible(Wast_ScrollText1, false); // Avoid incorrect display
            ituWidgetSetVisible(Wast_Background1,false);
        }
        walk_assist_show_time--;
    }

    // 確認 Wast_Background1 的 fade out隱藏效果結束了
    if (Wast_Background1_Visible_chk != ituWidgetIsVisible(Wast_Background1)) {
        Wast_Background1_Visible_chk = ituWidgetIsVisible(Wast_Background1);

        if (ituWidgetIsVisible(Wast_Background1) == false) {

            // 釋放掉原本助力等級顏色的3個dot
            release_Wast_Ellipsis();
            Wast_Ellipsis_Container = NULL;

            ituWidgetSetVisible(Wast_Layer4, false);
        }
    }

}

void WalkAst_ui_show(uint8_t assist_level, uint8_t time, uint8_t lang){

    // 助推顯示時間重置 2秒
    WalkAst_ui_show_timeout_reset(time);

    // 依照當下助力等級初始化 Ellipsis dot
    Wast_Ellipsis_init(assist_level);

    ituWidgetSetVisible(Wast_Background1, true);
    ituWidgetSetVisible(Wast_Layer4, true);
}

void WalkAst_ui_hide(){

    Wast_Layer_init();

    ituWidgetSetVisible(Wast_Background1, false);

    if (ituWidgetIsVisible(Wast_Background1) == false) {

        // 釋放掉原本助力等級顏色的3個dot
        release_Wast_Ellipsis();
        Wast_Ellipsis_Container = NULL;

        ituWidgetSetVisible(Wast_Layer4, false);
    }
}

uint8_t Is_WalkAst_ui_show(){ // 確認 助推畫面是否顯示中

    Wast_Layer_init();

    return ituWidgetIsVisible(Wast_Layer4);
}

// ============ Walk Assist Layer4 ====================================
