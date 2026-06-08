#include <assert.h>
#include "scene.h"

/* widgets:
Eshft_Layer14
Eshft_Background1
Eshft_Screen_Container1
Eshft_Field_Container1
Eshft_dot_Text5
Eshft_Unit_Text4
Eshft_SubValue_Text3
Eshft_MainValue_Text2
Eshft_Title_Text1
Eshft_Title_ScrollText1
*/

ITULayer      *Eshft_Layer14;
ITUBackground *Eshft_Background1;
ITUContainer  *Eshft_Screen_Container1;
ITUContainer  *Eshft_Field_Container1;


ITUScrollText *Eshft_Title_ScrollText1;
ITUText       *Eshft_Title_Text1;
ITUText       *Eshft_MainValue_Text2;
ITUText       *Eshft_SubValue_Text3;
ITUText       *Eshft_Unit_Text4;
ITUText       *Eshft_dot_Text5;

uint8_t Is_Eshft_ui_show(){ // 確認 E-shift畫面顯示中

    if (!Eshft_Layer14) {
        Eshft_Layer14 = ituSceneFindWidget(&theScene, "Eshft_Layer14");
        assert(Eshft_Layer14);
    }

    return ituWidgetIsVisible(Eshft_Layer14);
}

void Eshft_ui_show(){

    if (!Is_Eshft_ui_show()) {
        ituWidgetSetVisible(Eshft_Layer14, true);
    }
}

void Eshft_ui_hide(){

    if (Is_Eshft_ui_show()) {
        ituWidgetSetVisible(Eshft_Layer14, false);
    }
}

void Eshft_Layer_init(){

    if (!Eshft_Layer14) {
        Eshft_Layer14 = ituSceneFindWidget(&theScene, "Eshft_Layer14");
        assert(Eshft_Layer14);
    }

    if (!Eshft_Background1) {
        Eshft_Background1 = ituSceneFindWidget(&theScene, "Eshft_Background1");
        assert(Eshft_Background1);
        Eshft_Background1->icon.widget.color.alpha = 0;              // 將黑色背景設成100%透明
    }

    if (!Eshft_Screen_Container1) {
        Eshft_Screen_Container1 = ituSceneFindWidget(&theScene, "Eshft_Screen_Container1");
        assert(Eshft_Screen_Container1);
    }

    if (!Eshft_Field_Container1) {
        Eshft_Field_Container1 = ituSceneFindWidget(&theScene, "Eshft_Field_Container1");
        assert(Eshft_Field_Container1);
    }

    if (!Eshft_Title_ScrollText1) {
        Eshft_Title_ScrollText1 = ituSceneFindWidget(&theScene, "Eshft_Title_ScrollText1");
        assert(Eshft_Title_ScrollText1);

        Eshft_Title_ScrollText1->text.letterSpacing = 0; // 預設字距:5pt
    }

    if (!Eshft_Title_Text1) {
        Eshft_Title_Text1 = ituSceneFindWidget(&theScene, "Eshft_Title_Text1");
        assert(Eshft_Title_Text1);

        Eshft_Title_Text1->letterSpacing = 0;  // 預設字距:5pt
    }

    if (!Eshft_MainValue_Text2) {
        Eshft_MainValue_Text2 = ituSceneFindWidget(&theScene, "Eshft_MainValue_Text2");
        assert(Eshft_MainValue_Text2);
    }

    if (!Eshft_SubValue_Text3) {
        Eshft_SubValue_Text3 = ituSceneFindWidget(&theScene, "Eshft_SubValue_Text3");
        assert(Eshft_SubValue_Text3);
    }

    if (!Eshft_dot_Text5) {
        Eshft_dot_Text5 = ituSceneFindWidget(&theScene, "Eshft_dot_Text5");
        assert(Eshft_dot_Text5);
    }

    if (!Eshft_Unit_Text4) {
        Eshft_Unit_Text4 = ituSceneFindWidget(&theScene, "Eshft_Unit_Text4");
        assert(Eshft_Unit_Text4);
    }
}

void set_Desired_Cadence_LV1(uint16_t cadence, uint8_t assist_level, uint8_t lang){

    uint16_t integerPart         = cadence;
    uint8_t  integerPart_str[10] = {0};

    Eshft_Screen_Container1->widget.rect.height = 310;

    // ================= 標題 =================================================================
    ituTextSetFontSize(Eshft_Title_Text1, 25);
    ituTextSetFontSize(&Eshft_Title_ScrollText1->text, 25);

    char text[256];
    sprintf(text, "%s", get_str_by_lang("Desired cadence", lang));

    Eshft_Title_Text1->widget.rect.width = 226;
    Eshft_Title_Text1->widget.rect.x     = 7;
    Eshft_Title_Text1->widget.rect.y     = 56;

    Eshft_Title_ScrollText1->text.widget.rect.width = 226;
    Eshft_Title_ScrollText1->text.widget.rect.x     = 7;
    Eshft_Title_ScrollText1->text.widget.rect.y     = 56;

    // Change Menu Title
    ituTextSetString(Eshft_Title_Text1, text);
    ituScrollTextSetString(Eshft_Title_ScrollText1, text);

    // 計算字串渲染後的長度
    int w_chk, h_chk;
    ituFtGetTextDimension(text, &w_chk, &h_chk);

    if (Eshft_Title_ScrollText1->text.letterSpacing > 0) {
        // letterSpacing 需要自己補算 加上去
        wchar_t buf[512];
        uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
        w_chk += len * Eshft_Title_ScrollText1->text.letterSpacing;
    }

    Eshft_Title_Text1->widget.color            = *color_assist[assist_level];
    Eshft_Title_ScrollText1->text.widget.color = *color_assist[assist_level];

    // 確認標題長度是否過長,如果過長需要啟動 ScrollText
    if (w_chk >= Eshft_Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

        if (Eshft_Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
            Eshft_Title_ScrollText1->offsetWidth = w_chk - Eshft_Title_ScrollText1->text.widget.rect.width;
        }
        
        Eshft_Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
        ituWidgetSetVisible(Eshft_Title_ScrollText1, true);
        ituWidgetSetVisible(Eshft_Title_Text1, false);

        if (Eshft_Title_ScrollText1->state == 0) { 
            ituScrollTextSetDelay(Eshft_Title_ScrollText1, 2, 50);
            Eshft_Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
        }

    } else {
      ituWidgetSetVisible(Eshft_Title_ScrollText1, false);
      ituWidgetSetVisible(Eshft_Title_Text1, true);
    }

    int pos_x = 0;
    // ================= 主數據 =================================
    Eshft_MainValue_Text2->layout = ITU_LAYOUT_CENTER;

    sprintf(integerPart_str, "%d", cadence);

    if (integerPart >= 100000) {
        ituTextSetFontSize(Eshft_MainValue_Text2, 60);
    } else if (integerPart >= 10000) {
        ituTextSetFontSize(Eshft_MainValue_Text2, 70);
    } else if (integerPart >= 1000) {
        ituTextSetFontSize(Eshft_MainValue_Text2, 80);
    } else {
        ituTextSetFontSize(Eshft_MainValue_Text2, 110);
    }

    sprintf(integerPart_str, "%d", integerPart);
    ituTextSetString_SemiBold(Eshft_MainValue_Text2, integerPart_str);

    // 計算字串渲染後的長度
    ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
    Eshft_MainValue_Text2->widget.rect.width  = w_chk + 10;
    Eshft_MainValue_Text2->widget.rect.height = h_chk + 10;

    // y_pos 置中
    int y_offset = (Eshft_Screen_Container1->widget.rect.height - h_chk - 40) / 2;
    Eshft_MainValue_Text2->widget.rect.y = y_offset;

    Eshft_MainValue_Text2->widget.rect.x = pos_x;
    pos_x += w_chk + 10;
    // ================= 主數據 =================================

    // ================= 小數點 =======================
    ituWidgetSetVisible(Eshft_dot_Text5, false);
    // ================= 小數點 =======================

    // ================= 副數據 =====================
    ituWidgetSetVisible(Eshft_SubValue_Text3, false);

    // After calculating the total length, align and center the offset X position
    int offset_x = (Eshft_Screen_Container1->widget.rect.width - pos_x) / 2;
    Eshft_MainValue_Text2->widget.rect.x += offset_x;

    // ================= 單位 =======================
    Eshft_Unit_Text4->widget.rect.y = 216;

    ituTextSetString(Eshft_Unit_Text4, "rpm");
}

void set_Eshift_Gear_LV1(uint16_t gear, uint8_t assist_level, uint8_t lang){

    uint16_t integerPart         = gear;
    uint8_t  integerPart_str[10] = {0};

    Eshft_Screen_Container1->widget.rect.height = 310;

    // ================= 標題 =================================================================
    ituTextSetFontSize(Eshft_Title_Text1, 25);
    ituTextSetFontSize(&Eshft_Title_ScrollText1->text, 25);

    char text[256];
    sprintf(text, "%s", get_str_by_lang("Gear", lang));

    Eshft_Title_Text1->widget.rect.width = 226;
    Eshft_Title_Text1->widget.rect.x     = 7;
    Eshft_Title_Text1->widget.rect.y     = 56;

    Eshft_Title_ScrollText1->text.widget.rect.width = 226;
    Eshft_Title_ScrollText1->text.widget.rect.x     = 7;
    Eshft_Title_ScrollText1->text.widget.rect.y     = 56;

    // Change Menu Title
    ituTextSetString(Eshft_Title_Text1, text);
    ituScrollTextSetString(Eshft_Title_ScrollText1, text);

    // 計算字串渲染後的長度
    int w_chk, h_chk;
    ituFtGetTextDimension(text, &w_chk, &h_chk);

    if (Eshft_Title_ScrollText1->text.letterSpacing > 0) {
        // letterSpacing 需要自己補算 加上去
        wchar_t buf[512];
        uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
        w_chk += len * Eshft_Title_ScrollText1->text.letterSpacing;
    }

    Eshft_Title_Text1->widget.color            = *color_assist[assist_level];
    Eshft_Title_ScrollText1->text.widget.color = *color_assist[assist_level];

    // 確認標題長度是否過長,如果過長需要啟動 ScrollText
    if (w_chk >= Eshft_Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

        if (Eshft_Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
            Eshft_Title_ScrollText1->offsetWidth = w_chk - Eshft_Title_ScrollText1->text.widget.rect.width;
        }
        
        Eshft_Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
        ituWidgetSetVisible(Eshft_Title_ScrollText1, true);
        ituWidgetSetVisible(Eshft_Title_Text1, false);

        if (Eshft_Title_ScrollText1->state == 0) { 
            ituScrollTextSetDelay(Eshft_Title_ScrollText1, 2, 50);
            Eshft_Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
        }

    } else {
      ituWidgetSetVisible(Eshft_Title_ScrollText1, false);
      ituWidgetSetVisible(Eshft_Title_Text1, true);
    }

    int pos_x = 0;
    // ================= 主數據 =================================
    Eshft_MainValue_Text2->layout = ITU_LAYOUT_CENTER;

    sprintf(integerPart_str, "%d", gear);

    if (integerPart >= 100000) {
        ituTextSetFontSize(Eshft_MainValue_Text2, 60);
    } else if (integerPart >= 10000) {
        ituTextSetFontSize(Eshft_MainValue_Text2, 70);
    } else if (integerPart >= 1000) {
        ituTextSetFontSize(Eshft_MainValue_Text2, 80);
    } else {
        ituTextSetFontSize(Eshft_MainValue_Text2, 110);
    }

    sprintf(integerPart_str, "%d", integerPart);
    ituTextSetString_SemiBold(Eshft_MainValue_Text2, integerPart_str);

    // 計算字串渲染後的長度
    ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
    Eshft_MainValue_Text2->widget.rect.width  = w_chk + 10;
    Eshft_MainValue_Text2->widget.rect.height = h_chk + 10;

    // y_pos 置中
    int y_offset = (Eshft_Screen_Container1->widget.rect.height - h_chk - 40) / 2;
    Eshft_MainValue_Text2->widget.rect.y = y_offset;

    Eshft_MainValue_Text2->widget.rect.x = pos_x;
    pos_x += w_chk + 10;
    // ================= 主數據 =================================

    // ================= 小數點 =======================
    ituWidgetSetVisible(Eshft_dot_Text5, false);
    // ================= 小數點 =======================

    // ================= 副數據 =====================
    ituWidgetSetVisible(Eshft_SubValue_Text3, false);

    // After calculating the total length, align and center the offset X position
    int offset_x = (Eshft_Screen_Container1->widget.rect.width - pos_x) / 2;
    Eshft_MainValue_Text2->widget.rect.x += offset_x;

    // ================= 單位 =======================
    Eshft_Unit_Text4->widget.rect.y = 320;
    ituTextSetString(Eshft_Unit_Text4, "");
}

uint16_t eshft_show_cnt = 0;

void set_eshift_show_cnt(uint16_t cnt){
    eshft_show_cnt = cnt;
}

uint16_t get_eshift_show_cnt(){
    return  eshft_show_cnt;
}

static uint16_t gear_chk;
static uint16_t cadence_chk;

void Eshft_data_refresh(){
    gear_chk    = 0xFF;
    cadence_chk = 0xFF;
}

void Eshft_Gear_skipRefresh(uint16_t gear_input){
    gear_chk = gear_input;
}

void Eshft_ui_process(uint8_t en, uint8_t shift_mode, uint16_t gear, uint16_t cadence, uint8_t assist_level, uint8_t lang){

    Eshft_Layer_init();

    if (shift_mode == 1) {          // Auto Shift
        if (cadence_chk != cadence) {
            cadence_chk = cadence;

            set_Desired_Cadence_LV1(cadence, assist_level, lang);
            Eshft_ui_show();
            
            set_eshift_show_cnt(118); // 2 sec 118
        }
    } else if (shift_mode == 2) {   // Manual Shift
        if (gear_chk != gear) {
            gear_chk = gear;

            set_Eshift_Gear_LV1(gear, assist_level, lang);
            Eshft_ui_show();

            set_eshift_show_cnt(118); // 2 sec 118
        }
    }

    Eshft_ui_countdown_handler();
}

void Eshft_ui_countdown_handler() {

    if (Is_Eshft_ui_show()) {  // 有在顯示才倒數
        if (eshft_show_cnt > 0) {
            if (eshft_show_cnt == 1) {
                Eshft_ui_hide();
            }
            eshft_show_cnt--;
        }
    }

}
