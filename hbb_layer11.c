#include <assert.h>
#include "scene.h"

// ============ Horizontal Battery Bar ==================================
ITULayer      *Hbb_Layer11;
ITUBackground *Hbb_Background1;
ITUContainer  *Hbb_img_Container;
ITUIcon       *Hbb_img_icon;
ITUText       *Hbb_Text1;
ITUText       *Hbb_Text2;
ITUText       *Hbb_Texts[5];

ITUContainer  *Hbb_Ellipsis_Container;
ITUContainer  *Hbb_icon128px_Container;
ITUIcon       *Hbb_Ellipsis_dot_Icon[3];

static uint8_t frame_indx;
static uint8_t frame_stay_indx;

static uint8_t Hbb_lowPower_enable;

static const uint8_t fade_out_alpha_table[] = {0, 25, 51, 76, 102, 127, 153, 178, 204, 255};

static uint8_t  finished = 0;
static uint8_t  fade_out_and_hide = 0; // 0 :淡出隱藏   1: 停在最後一幀不消失

static uint8_t assist_level_chk = 0xFF;

void Hbb_RestFinished(){
    finished = 0;
}

void Hbb_showMultiLinesText(char* string, uint16_t frame_width, uint8_t font_size, uint8_t pos_x, uint8_t pos_y) {

    MultiTextBuffer_t multi_textbuf;

    splitTextStringToMultiTextBufferByWidth((char*)string, frame_width, font_size, &multi_textbuf, 0);

    for (int i = 0; i < 5; i++) {
        if (Hbb_Texts[i]) {
            ituWidgetSetPosition(Hbb_Texts[i], 240, 320);
            ituTextSetFontSize(Hbb_Texts[i], font_size);
        }
    }

    for (int i = 0; i < multi_textbuf.line_cnt; i++) {
        ituWidgetSetPosition(Hbb_Texts[i], pos_x, pos_y + (i * font_size));
        ituTextSetString(Hbb_Texts[i], multi_textbuf.lines[i]);
    }
}

void Hbb_init(){

    if (!Hbb_Layer11) {
        Hbb_Layer11 = ituSceneFindWidget(&theScene, "Hbb_Layer11");
        assert(Hbb_Layer11);
    }

    if (!Hbb_Background1) {
        Hbb_Background1 = ituSceneFindWidget(&theScene, "Hbb_Background1");
        assert(Hbb_Background1);

        Hbb_Background1->icon.widget.color.alpha = 0;   // 將黑色背景設成100%透明
    }

    if (!Hbb_Text1) {
        Hbb_Text1 = ituSceneFindWidget(&theScene, "Hbb_Text1");
        assert(Hbb_Text1);
        ituWidgetSetPosition(Hbb_Text1, 240, 320);

        // 先複製5個 Text 移動到畫面外
        for (int i = 0; i < 5; i++) {
            if (!Hbb_Texts[i]) {
                uint8_t name[50];
                sprintf(name, "Hbb_Texts_%d", i);
                ituTextClone((ITUWidget*)Hbb_Text1, (ITUWidget**)&Hbb_Texts[i]);
                ituWidgetSetName(Hbb_Texts[i], "Hbb_Texts");
                ituWidgetAdd(Hbb_Background1, Hbb_Texts[i]);
                ituWidgetSetPosition(Hbb_Texts[i], 240, 320);
                ituTextSetFontSize(Hbb_Texts[i],20);
            }
        }
    }

    if (!Hbb_Text2) {
        ituTextClone((ITUWidget*)Hbb_Text1, (ITUWidget**)&Hbb_Text2);
        ituWidgetSetName(Hbb_Text2, "Hbb_Text2");
        ituWidgetAdd(Hbb_Background1, Hbb_Text2);
        ituWidgetSetPosition(Hbb_Text2, 240, 320);
        ituTextSetFontSize(Hbb_Text2, 20);
    }

    if (!Hbb_icon128px_Container) {
        Hbb_icon128px_Container = ituSceneFindWidget(&theScene, "Hbb_icon128px_Container");
        assert(Hbb_icon128px_Container);
        ituWidgetSetPosition(Hbb_icon128px_Container, 240, 320);
    }

    if (!Hbb_img_Container) {
        Hbb_img_Container = ituSceneFindWidget(&theScene, "Hbb_img_Container");
        assert(Hbb_img_Container);

        ituWidgetSetPosition(Hbb_img_Container, 20, 135);
    }

    if (!Hbb_img_icon) {
        Hbb_img_icon = ituSceneFindWidget(&theScene, "Hbb_img_icon");
        assert(Hbb_img_icon);
    }

}

void Hbb_Ellipsis_init(uint8_t assist_level){

    if (!Hbb_Ellipsis_Container) {
        Hbb_Ellipsis_Container = ituSceneFindWidget(&theScene, "Hbb_Ellipsis_Container");
        assert(Hbb_Ellipsis_Container);

        ituWidgetSetPosition(Hbb_Ellipsis_Container, 240, 320);
    }

    // 初始化7個助力等級dot Icon樣版
    for (int i = 0; i < 7; i++) {
        if (!Rd_Ellipsis_tmpl_dot_Icon[i]) {
            uint8_t icon_name[30];
            sprintf(icon_name, "Rd_Ellipsis_tmpl_dot_Icon_%d", i);
            Rd_Ellipsis_tmpl_dot_Icon[i] = ituSceneFindWidget(&theScene, icon_name);
            assert(Rd_Ellipsis_tmpl_dot_Icon[i]);
            Rd_Ellipsis_tmpl_dot_Icon[i]->widget.color.alpha = 0x4D; // 透明度調整成30%
        }
    }

    // 如果 助力等級 切換
    if (assist_level_chk != assist_level) {
        assist_level_chk = assist_level;

        // dots 如果已經存在 先釋放掉
        if (Hbb_Ellipsis_dot_Icon[2]) {
            Hbb_Ellipsis_Container->widget.tree.child->sibling->sibling = NULL;
            free(Hbb_Ellipsis_dot_Icon[2]);
            Hbb_Ellipsis_dot_Icon[2] = NULL;
        }

        if (Hbb_Ellipsis_dot_Icon[1]) {
            Hbb_Ellipsis_Container->widget.tree.child->sibling = NULL;
            free(Hbb_Ellipsis_dot_Icon[1]);
            Hbb_Ellipsis_dot_Icon[1] = NULL;
        }

        if (Hbb_Ellipsis_dot_Icon[0]) {
            Hbb_Ellipsis_Container->widget.tree.child = NULL;
            free(Hbb_Ellipsis_dot_Icon[0]);
            Hbb_Ellipsis_dot_Icon[0] = NULL;
        }

        // 依照 assist_level 複製3個新的
        for (int i = 0; i < 3; i++) {
            uint8_t name[50];
            sprintf(name, "Hbb_Ellipsis_dot_Icon_%d", i);
            ituIconClone((ITUWidget*)Rd_Ellipsis_tmpl_dot_Icon[assist_level], (ITUWidget**)&Hbb_Ellipsis_dot_Icon[i]);
            ituWidgetSetName(Hbb_Ellipsis_dot_Icon[i], name);
            ituWidgetAdd(Hbb_Ellipsis_Container, Hbb_Ellipsis_dot_Icon[i]);
        }

        // dot 調整到 正確位置
        if (Hbb_Ellipsis_dot_Icon[0]) Hbb_Ellipsis_dot_Icon[0]->widget.rect.x = 0;
        if (Hbb_Ellipsis_dot_Icon[1]) Hbb_Ellipsis_dot_Icon[1]->widget.rect.x = 23;
        if (Hbb_Ellipsis_dot_Icon[2]) Hbb_Ellipsis_dot_Icon[2]->widget.rect.x = 45;
    }

}

// =============== Hbb hide delay ===========================
static uint8_t hbb_hide_delay_cnt = 0;

static uint8_t Is_Hbb_ui_show(){ // 確認 Riding Data畫面顯示中

    Hbb_init();
    return ituWidgetIsVisible(Hbb_Layer11);
}

void Hbb_ui_hide_with_delay(uint8_t delay){

    if (delay > 0) hbb_hide_delay_cnt = delay;
    else Hbb_hide();
}

void Hbb_hide_delay_process(){

    if (hbb_hide_delay_cnt > 0){
        if (hbb_hide_delay_cnt == 1) {
            if (Is_Hbb_ui_show()) Hbb_hide();
        }
        hbb_hide_delay_cnt--;
    }
}
// =============== Hbb hide delay ===========================

void Hbb_hide(){

    Hbb_init();

    if (ituWidgetIsVisible(Hbb_Layer11) == true) {
        // =========== Release Horizontal Battery Bar Layer =================
        if (Hbb_img_icon != NULL) {
            if (Hbb_img_icon->surf) {
                ituDestroySurface(Hbb_img_icon->surf);
                Hbb_img_icon->surf = NULL;
            }
        }
        Hbb_img_icon      = NULL;
        Hbb_img_Container = NULL;
        // =========== Release Horizontal Battery Bar Layer =================

        destroy_container_icon(Hbb_icon128px_Container); // 閃電ICON

        ituWidgetSetVisible(Hbb_Layer11, false);
    }

    finished = 1;
}

// xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx 此區 目前沒有使用 xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
void Hbb_show(uint8_t batt_level, uint8_t assist_level, uint8_t play_and_hide){

    frame_stay_indx = batt_level / 4;
    fade_out_and_hide = play_and_hide;
    Hbb_init();

    if (finished == 0) {
        // 確認 surf 目前是 NULL(已釋放Heap空間) 才去讀取PNG圖檔
        if (Hbb_img_icon->surf == NULL) {
            ituIconLoadPngFile(Hbb_img_icon, "B:/image/bat_bar_horizontal.png");
        }

        // 透明度重置 (淡出效果)
        Hbb_Background1->icon.widget.alpha = 255;

        if (batt_level > 16) {
            Hbb_lowPower_enable = 0;
        } else {
            Hbb_lowPower_enable = 1;
        }

        // 標題修改成當下電量百分比
        uint8_t bat_str[10];
        sprintf(bat_str, "%d%%", batt_level);
        ituTextSetString_SemiBold(Hbb_Text1, bat_str);

        // 修改電量 文字顏色
        Hbb_Text1->widget.color = *color_assist[assist_level];

        // 開機動畫 從第0幀開始
        frame_indx = 0;
        ituWidgetSetVisible(Hbb_Layer11, true);
    }
}

static void set_battery_sprite_byIndex(uint8_t index){

    uint8_t i;
    uint8_t j;

    if (index >= 1 && index <= 3) {
        if (Hbb_lowPower_enable) {
            index += 24;
        }
    }

    j = index % 4;
    i = index / 4;

    if (Hbb_img_icon) {
        Hbb_img_icon->widget.rect.x = -i * (Hbb_img_Container->widget.rect.width);
        Hbb_img_icon->widget.rect.y = -j * (Hbb_img_Container->widget.rect.height);
    }
}

void Hbb_set_batt_level(uint8_t assist_level, uint8_t batt_level){

    Hbb_init();

    if ((Hbb_Layer11 != NULL) && (ituWidgetIsVisible(Hbb_Layer11) == true)) {

        static uint8_t batt_level_chk;

        if (batt_level_chk != batt_level) {
            batt_level_chk = batt_level;

            frame_stay_indx = batt_level / 4;

            if (batt_level > 16) {
                Hbb_lowPower_enable = 0;
            } else {
                Hbb_lowPower_enable = 1;
            }

            if (frame_stay_indx >= 1 && frame_stay_indx <= 3) {
                if (Hbb_lowPower_enable) {
                    frame_stay_indx += 24;
                }
            }
            set_battery_sprite_byIndex(frame_stay_indx);

            // 標題修改成當下電量百分比
            uint8_t bat_str[10];
            sprintf(bat_str, "%d%%", batt_level);
            ituTextSetString_SemiBold(Hbb_Text1, bat_str);

            // 修改電量 文字顏色
            Hbb_Text1->widget.color = *color_assist[assist_level];
        }
    }
}

uint8_t Hbb_play(){

    static uint32_t t_cnt;
    static uint8_t  fade_out_cnt;

    uint8_t last_frame_stay_time = 19; // 開機logo顯示最後一幀停留的時間 19 * 17ms = 323 ms 

    if (Hbb_lowPower_enable) {
        last_frame_stay_time = 35; //低電量時顯示600ms
    }

    if ((Hbb_Layer11 != NULL) && (ituWidgetIsVisible(Hbb_Layer11) == true)) {
        // ========================= Play the Horizontal Battery animation  ==============================================
        if (t_cnt % 2 == 0) {
            if (frame_stay_indx == 0) {
                set_battery_sprite_byIndex(0);
            }

            // 垂直 電池動畫 幀顯示
            if (frame_indx < frame_stay_indx) {
                set_battery_sprite_byIndex(frame_indx);
                finished = 0;
            }

            // 最後一幀停留顯示
            if (frame_indx < (frame_stay_indx + last_frame_stay_time)) { // the last frame stay about 300ms
                if (frame_indx == (frame_stay_indx + last_frame_stay_time) - 1) { // 最後一幀停留時間結束

                    fade_out_cnt = sizeof(fade_out_alpha_table); // 設置淡出效果 cnt
                }
                frame_indx++;
            }
        }
        // ========================= Play the Horizontal battery animation  ==============================================
        if (fade_out_and_hide) {
            if (fade_out_cnt > 0) {
                fade_out_cnt--;

                Hbb_Background1->icon.widget.alpha = fade_out_alpha_table[fade_out_cnt]; // 設定alpha->淡出效果

                if (fade_out_cnt == 0) { // 淡出結束
                    // =========== Release Horizontal Battery Layer =================
                    if (Hbb_img_icon->surf) {
                        ituDestroySurface(Hbb_img_icon->surf);
                        Hbb_img_icon->surf = NULL;
                    }
                    Hbb_img_icon = NULL;
                    Hbb_img_Container = NULL;

                    ituWidgetSetVisible(Hbb_Layer11, false);
                    finished = 1;
                    // =========== Release Horizontal Battery Layer =================
                }
            }
            // ======================= Hide  Horizontal Battery Layer (fade out effect) ===============================
        }
        // ======================= Hide Horizontal Battery Layer (fade out effect) ===============================
    }

    t_cnt++;
    return finished;
}
// xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx 此區 目前沒有使用 xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

static uint8_t show_detect;
static uint8_t show_detect_cnt;
static uint8_t show_detect_skip;

void Hbb_charging_detected(){
    show_detect     = 1;
    show_detect_cnt = 118;  // 118 * 17 =  2006ms
}

void Hbb_skip_charging_detected(){
    show_detect_skip = 1;
}


// =============== Hbb show delay ===========================
static uint32_t hbb_show_delay_cnt;

uint32_t get_hbb_show_delay_cnt(){
    return hbb_show_delay_cnt;
}
// =============== Hbb show delay ===========================

void Hbb_charging(uint8_t main_batt_lvl, uint8_t sub_batt_lvl, uint8_t mbs, uint8_t sbs, uint8_t assist_level){

    static uint8_t mbs_chk;  // 主電池狀態  (0x0 不顯示放電提示,  0x1 充電中,  0x2 放電中, 0x3 主副轉換中)
    static uint8_t sbs_chk;  // 副電池狀態  (0x0 不顯示放電提示,  0x1 充電中,  0x2 放電中, 0x3 主副轉換中)

    uint8_t batt_level = 0;

    static uint32_t t_cnt;
    t_cnt++;

    //初始化UI物件
    Hbb_init(); 
    Hbb_Ellipsis_init(assist_level);

    // 顯示
    // 確認主電池狀態改變
    if (mbs_chk != mbs) {
        mbs_chk = mbs;
    }

    // 確認副電池狀態改變
    if (sbs_chk != sbs) {
        sbs_chk = sbs;
    }

    if (ituWidgetIsVisible(Hbb_Layer11) == false) {
        ituWidgetSetVisible(Hbb_Layer11, true);

        // =============== Hbb show delay =======================================
        hbb_show_delay_cnt = 20;
        ituWidgetSetPosition(Hbb_Background1, 240, 0); // 先移到畫面外載入 外部圖檔
        // =============== Hbb show delay =======================================

        hbb_hide_delay_cnt = 0; // Hbb_Layer11 visible = true 時, 必須清除hide delay，否則可能會顯示異常
    }

    // =============== Hbb show delay ===========================
    if (hbb_show_delay_cnt > 0) {
        if (hbb_show_delay_cnt == 1) {
            ituWidgetSetPosition(Hbb_Background1, 0, 0); // 外部圖檔 載入完成
        }
        hbb_show_delay_cnt--;
    }
    // =============== Hbb show delay ===========================

    if (show_detect_skip == 1) {  // 跳過2秒偵測
        show_detect      = 0;
        show_detect_cnt  = 0;
        show_detect_skip = 0;
    }

    if (show_detect == 1) { // 顯示2秒 偵測到充電器畫面

        // 顯示
        extractIcon_toContainer_fromSprite_byIndex(Hbb_icon128px_Container, icon128px, 0); // 0: icon128px_01-charge.png   載入 閃電ICON
        ituWidgetSetPosition(Hbb_icon128px_Container, 56, 96);

        ITUIcon* Hbb_icon128px = (ITUIcon*)Hbb_icon128px_Container->widget.tree.child->child;

        if (Hbb_icon128px->surf != NULL && show_detect_cnt < 111) {  //優化: 讓文字跟 閃電ICON同時出現
            ituTextSetString(Hbb_Text2, (char*)get_str_by_lang("Charger detected", sys_lang));
            ituWidgetSetPosition(Hbb_Text2, 0, 60);

            Hbb_showMultiLinesText((char*)get_str_by_lang("EnergyPak status checking", sys_lang), 222, 20, 0, 235);
        } else {
            // 閃電ICON載入中, 先隱藏其他文字
            ituWidgetSetPosition(Hbb_Text2, 240, 320);
            // 先把5個 Text 移動到畫面外
            for (int i = 0; i < 5; i++) {
                if (Hbb_Texts[i]) {
                    ituWidgetSetPosition(Hbb_Texts[i], 240, 320);
                }
            }
        }

        // 隱藏
        ituWidgetSetPosition(Hbb_Text1, 240, 320); // 隱藏 電量百分比%

        // =========== Release Horizontal Battery Bar Layer =================  釋放 水平電池bar
        if (Hbb_img_icon != NULL) {
            if (Hbb_img_icon->surf) {
                ituDestroySurface(Hbb_img_icon->surf);
                Hbb_img_icon->surf = NULL;
            }
        }
        Hbb_img_icon      = NULL;
        Hbb_img_Container = NULL;
        // =========== Release Horizontal Battery Bar Layer =================

        ituWidgetSetPosition(Hbb_Ellipsis_Container, 240, 320);  // 隱藏 Ellipsis 跑馬 dot

        show_detect_cnt = (show_detect_cnt > 0) ? (show_detect_cnt - 1) : 0;
        if (show_detect_cnt == 0) { //2秒偵測畫面結束
            show_detect = 0;
        }
    }

    if (show_detect == 0) {

        // 主、副電池 都沒有在充電
        if (mbs != 1 && sbs != 1) {

            extractIcon_toContainer_fromSprite_byIndex(Hbb_icon128px_Container, icon128px, 0); // 0: icon128px_01-charge.png  載入 閃電ICON
            ituWidgetSetPosition(Hbb_icon128px_Container, 56, 96);   // 顯示 閃電ICON

            ITUIcon* Hbb_icon128px = (ITUIcon*)Hbb_icon128px_Container->widget.tree.child->child;

            if (Hbb_icon128px->surf != NULL) {
                // 顯示
                ituTextSetString(Hbb_Text2, (char*)get_str_by_lang("Charger detected", sys_lang));
                ituWidgetSetPosition(Hbb_Text2, 0, 60);

                uint8_t show_checking = 0;
                //========================== 特殊狀況判斷 ============================================
                if (mbs != 1 && main_batt_lvl < 100) {   // 主電池 沒在充電 , 但是電量 < 100%
                    show_checking = 1;
                }

                if (sbs != 1 && sub_batt_lvl < 100) {    // 副電池 沒在充電 , 但是電量 < 100%
                    show_checking = 1;
                }

                if (main_batt_lvl == 0xFF && sub_batt_lvl == 0xFF) { // 2顆電池都不存在但是接上充電器
                    show_checking = 1;
                }
                //========================== 特殊狀況判斷 ============================================

                if (show_checking == 1) {
                    Hbb_showMultiLinesText((char*)get_str_by_lang("EnergyPak status checking", sys_lang), 222, 20, 0, 235);
                } else {
                    Hbb_showMultiLinesText((char*)get_str_by_lang("EnergyPak fully charged", sys_lang), 222, 20, 0, 235);  // 顯示完成充電
                }

                // 隱藏
                ituWidgetSetPosition(Hbb_Text1, 240, 320);  // 電量百分比%

                // =========== Release Horizontal Battery Bar Layer =================  釋放 水平電池bar
                if (Hbb_img_icon != NULL) {
                    if (Hbb_img_icon->surf) {
                        ituDestroySurface(Hbb_img_icon->surf);
                        Hbb_img_icon->surf = NULL;
                    }
                }
                Hbb_img_icon      = NULL;
                Hbb_img_Container = NULL;
                // =========== Release Horizontal Battery Bar Layer =================
            }

            ituWidgetSetPosition(Hbb_Ellipsis_Container, 240, 320);  // 隱藏 Ellipsis 跑馬 dot

        } else {

            if (mbs == 1) { 
                batt_level = main_batt_lvl;  // 主充電
            } else if (sbs == 1) { 
                batt_level = sub_batt_lvl;   // 副充電
            }

            if (ituWidgetIsVisible(Hbb_Layer11) == true) {
                // 確認 surf 目前是 NULL(已釋放Heap空間) 才去讀取PNG圖檔    載入 水平電池bar
                if (Hbb_img_icon) {
                    if (Hbb_img_icon->surf == NULL) {
                        ituIconLoadPngFile(Hbb_img_icon, "B:/image/bat_bar_horizontal.png");
                    }

                    if (Hbb_img_icon->surf != NULL) {

                        if (mbs_chk == 0x1) { // 偵測到 主充電
                            Hbb_showMultiLinesText((char*)get_str_by_lang("Main EnergyPak charging", sys_lang), 222, 20, 0, 210);
                        }
                        if (sbs_chk == 0x1) { // 偵測到 副充電
                            Hbb_showMultiLinesText((char*)get_str_by_lang("Sub EnergyPak charging", sys_lang), 222, 20, 0, 210);
                        }

                        // 隱藏
                        ituWidgetSetPosition(Hbb_Text2, 240, 320);                  // 隱藏 "Charger detected"
                        destroy_container_icon(Hbb_icon128px_Container);            // 釋放 閃電ICON

                        //-----------------------------------------------------  顯示 電量百分比%
                        // 當下電量百分比
                        uint8_t bat_str[10];
                        sprintf(bat_str, "%d%%", batt_level);
                        ituTextSetString_SemiBold(Hbb_Text1, bat_str);
                        ituWidgetSetPosition(Hbb_Text1, 0, 58);
                        // 修改電量 文字顏色
                        Hbb_Text1->widget.color = *color_assist[assist_level];
                        //-----------------------------------------------------

                    }
                }
            }

           // indx 0 ~ 24 分配給 0 ~ 100%   水平電池bar充電動畫 frame_indx
           frame_indx = (batt_level / 4 > 24) ? 24 : batt_level / 4;

           if (t_cnt % 59 == 0) {
               static uint8_t toggle;
               toggle = (toggle == 0) ? 1 : 0;

               uint8_t next_frame_indx;
               next_frame_indx = (frame_indx + 1 > 24) ? 24 : frame_indx + 1;

               if (toggle) set_battery_sprite_byIndex(frame_indx);
               else        set_battery_sprite_byIndex(next_frame_indx);
           }

            ////================ dot Ellipsis ================================
            ituWidgetSetPosition(Hbb_Ellipsis_Container, 93, 301);
            if (t_cnt % 30 == 0) { //// 500 ms
                static uint8_t step;
                if (step == 0) {
                    Hbb_Ellipsis_dot_Icon[0]->widget.color.alpha = 0xFF;
                    Hbb_Ellipsis_dot_Icon[1]->widget.color.alpha = 0x4D;
                    Hbb_Ellipsis_dot_Icon[2]->widget.color.alpha = 0x4D;
                }
                if (step == 1) {
                    Hbb_Ellipsis_dot_Icon[0]->widget.color.alpha = 0xFF;
                    Hbb_Ellipsis_dot_Icon[1]->widget.color.alpha = 0xFF;
                    Hbb_Ellipsis_dot_Icon[2]->widget.color.alpha = 0x4D;
                }
                if (step == 2) {
                    Hbb_Ellipsis_dot_Icon[0]->widget.color.alpha = 0x4D;
                    Hbb_Ellipsis_dot_Icon[1]->widget.color.alpha = 0xFF;
                    Hbb_Ellipsis_dot_Icon[2]->widget.color.alpha = 0xFF;
                }
                if (step == 3) {
                    Hbb_Ellipsis_dot_Icon[0]->widget.color.alpha = 0x4D;
                    Hbb_Ellipsis_dot_Icon[1]->widget.color.alpha = 0x4D;
                    Hbb_Ellipsis_dot_Icon[2]->widget.color.alpha = 0xFF;
                }
                if (step == 4) {
                    Hbb_Ellipsis_dot_Icon[0]->widget.color.alpha = 0x4D;
                    Hbb_Ellipsis_dot_Icon[1]->widget.color.alpha = 0x4D;
                    Hbb_Ellipsis_dot_Icon[2]->widget.color.alpha = 0x4D;
                }
                step++;
                step = step % 5;
            }
            //================ dot Ellipsis ================================
        }
    }

}
// ============ Horizontal Battery Bar ==================================
