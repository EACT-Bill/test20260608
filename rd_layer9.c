#include <assert.h>
#include "scene.h"
#pragma execution_character_set("utf-8")

// ============ Riding Data ==========================================
ITUContainer *Rd_icon96px_Container;
ITUContainer *Rd_icon96px_offset_Container;
ITUIcon      *Rd_icon96px_icon;

ITUContainer *Rd_icon32px_Container;
ITUContainer *Rd_icon32px_offset_Container;
ITUIcon      *Rd_icon32px_icon;

ITUText      *Rd_Description_Texts[MAX_LINES];


ITULayer      *Rd_Layer9;
ITUBackground *Rd_Background1;
ITUCoverFlow *Rd_CoverFlow1;
ITUContainer *Rd_Screen_Container1;
ITUContainer *RD_Field_Container1;
ITUContainer *RD_Field_Container[4];
ITUContainer *Rd_Screen_Containers[10];

ITUScrollText *Rd_Title_ScrollText1;

ITUText *Rd_Title_Text1;
ITUText *Rd_MainValue_Text2;
ITUText *Rd_SubValue_Text3;
ITUText *Rd_Unit_Text4;
ITUText *Rd_dot_Text5;

ITUIcon      *Rd_Ellipsis_tmpl_dot_Icon[7];
ITUContainer *Rd_Ellipsis_Container;
ITUIcon      *Rd_Ellipsis_dot_Icon[10];

static uint8_t riding_data_hide_delay_cnt = 0;


static uint32_t alarm_t_cnt;
static uint8_t  alarm_state; // 680 ms 閃爍

void alarm_cnt_process(){

    if (alarm_t_cnt % 40 == 0) {
        alarm_state = (alarm_state == 0) ? 1 : 0;
    }
    alarm_t_cnt++;
}

// ------------------------ Rd MultiLinesText --------------------------------------------------------
void Rd_hideMultiLinesText(){

    // 先把9個 Text 移動到畫面外
    for (int i = 0; i < MAX_LINES; i++) {
        if (Rd_Description_Texts[i]) {
            ituWidgetSetPosition(Rd_Description_Texts[i], 240, 320);
        }
    }
}

uint16_t Rd_showMultiLinesText(ITUText** Description_Texts,char* string, uint16_t frame_width, uint8_t font_size, uint8_t pos_x, uint8_t pos_y, uint8_t letterSpacing, ITULayout align) {

    MultiTextBuffer_t multi_textbuf;
    uint16_t textsBottomY;

    splitTextStringToMultiTextBufferByWidth((char*)string, frame_width, font_size, &multi_textbuf, letterSpacing);

    for (int i = 0; i < MAX_LINES; i++) {
        if (Description_Texts[i]) {
            ituWidgetSetPosition(Description_Texts[i], 240, 320);
            ituTextSetFontSize(Description_Texts[i], font_size);
            Description_Texts[i]->letterSpacing = letterSpacing;
            Description_Texts[i]->layout = align;
            Description_Texts[i]->widget.rect.width = frame_width;
        }
    }

    for (int i = 0; i < multi_textbuf.line_cnt; i++) {
        ituWidgetSetPosition(Description_Texts[i], pos_x, pos_y + (i * (font_size + 3)));
        ituTextSetString(Description_Texts[i], multi_textbuf.lines[i]);
    }

    textsBottomY = Description_Texts[multi_textbuf.line_cnt - 1]->widget.rect.y + Description_Texts[multi_textbuf.line_cnt - 1]->widget.rect.height;

    return textsBottomY;
}
// ------------------------ Rd MultiLinesText --------------------------------------------------------

static int round_div(int a, int b) {
    // 進行四捨五入
    if (a % b >= b / 2) {
        return a / b + 1;
    } else {
        return a / b;
    }
}

uint8_t Is_Rd_ui_show(){ // 確認 Riding Data畫面顯示中

    if (!Rd_Layer9) {
        Rd_Layer9 = ituSceneFindWidget(&theScene, "Rd_Layer9");
        assert(Rd_Layer9);

        //Rd_Layer9->widget.effects[2] = ITU_EFFECT_FADE; // 設定淡出隱藏動畫
    }

    return ituWidgetIsVisible(Rd_Layer9);
}

void RidingData_show(){

    if (!Is_Rd_ui_show()) {
        ituWidgetSetVisible(Rd_Layer9, true);
        riding_data_hide_delay_cnt = 0; // Rd_Layer9 visible = true 時, 必須清除hide delay，否則可能會顯示異常
    }
}

void RidingData_hide(){

    if (Is_Rd_ui_show()) {
        ituWidgetSetVisible(Rd_Layer9, false);
    }
}


void RidingData_hide_with_delay(uint8_t delay){

    if (delay > 0) riding_data_hide_delay_cnt = delay;
    else RidingData_hide();
}

void RidingData_hide_delay_process(){

    if (riding_data_hide_delay_cnt > 0){
        if (riding_data_hide_delay_cnt == 1) {
            if (Is_Rd_ui_show()) ituWidgetSetVisible(Rd_Layer9, false);
        }
        riding_data_hide_delay_cnt--;
    }
}

void Rd_FocusNextDataScreen(uint8_t page_num, uint8_t* focus_page){

    // Riding Data focus Page +1
    if (Is_Rd_ui_show()) {
        if (Rd_CoverFlow1->frame == 0 || Rd_CoverFlow1->frame >= 6) {
            *focus_page += 1;
            *focus_page = *focus_page % page_num;
        }
    }
}

void Rd_FocusPrevDataScreen(uint8_t page_num, uint8_t* focus_page){

    // Riding Data focus Page -1
    if (Is_Rd_ui_show()) {
        if (Rd_CoverFlow1->frame == 0 || Rd_CoverFlow1->frame >= 6) {
            if (*focus_page == 0)  *focus_page = page_num;
            *focus_page -= 1;
            *focus_page = *focus_page % page_num;
        }
    }
}


static void release_Rd_Ellipsis(){

    // 釋放掉原本助力等級顏色的10個dot
    if (Rd_Ellipsis_dot_Icon[9]) {
        Rd_Ellipsis_Container->widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling = NULL;
        free(Rd_Ellipsis_dot_Icon[9]);
        Rd_Ellipsis_dot_Icon[9] = NULL;
    }

    if (Rd_Ellipsis_dot_Icon[8]) {
        Rd_Ellipsis_Container->widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling = NULL;
        free(Rd_Ellipsis_dot_Icon[8]);
        Rd_Ellipsis_dot_Icon[8] = NULL;
    }

    if (Rd_Ellipsis_dot_Icon[7]) {
        Rd_Ellipsis_Container->widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling = NULL;
        free(Rd_Ellipsis_dot_Icon[7]);
        Rd_Ellipsis_dot_Icon[7] = NULL;
    }

    if (Rd_Ellipsis_dot_Icon[6]) {
        Rd_Ellipsis_Container->widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling = NULL;
        free(Rd_Ellipsis_dot_Icon[6]);
        Rd_Ellipsis_dot_Icon[6] = NULL;
    }

    if (Rd_Ellipsis_dot_Icon[5]) {
        Rd_Ellipsis_Container->widget.tree.child->sibling->sibling->sibling->sibling->sibling = NULL;
        free(Rd_Ellipsis_dot_Icon[5]);
        Rd_Ellipsis_dot_Icon[5] = NULL;
    }

    if (Rd_Ellipsis_dot_Icon[4]) {
        Rd_Ellipsis_Container->widget.tree.child->sibling->sibling->sibling->sibling = NULL;
        free(Rd_Ellipsis_dot_Icon[4]);
        Rd_Ellipsis_dot_Icon[4] = NULL;
    }

    if (Rd_Ellipsis_dot_Icon[3]) {
        Rd_Ellipsis_Container->widget.tree.child->sibling->sibling->sibling = NULL;
        free(Rd_Ellipsis_dot_Icon[3]);
        Rd_Ellipsis_dot_Icon[3] = NULL;
    }

    if (Rd_Ellipsis_dot_Icon[2]) {
        Rd_Ellipsis_Container->widget.tree.child->sibling->sibling = NULL;
        free(Rd_Ellipsis_dot_Icon[2]);
        Rd_Ellipsis_dot_Icon[2] = NULL;
    }

    if (Rd_Ellipsis_dot_Icon[1]) {
        Rd_Ellipsis_Container->widget.tree.child->sibling = NULL;
        free(Rd_Ellipsis_dot_Icon[1]);
        Rd_Ellipsis_dot_Icon[1] = NULL;
    }

    if (Rd_Ellipsis_dot_Icon[0]) {
        Rd_Ellipsis_Container->widget.tree.child = NULL;
        free(Rd_Ellipsis_dot_Icon[0]);
        Rd_Ellipsis_dot_Icon[0] = NULL;
    }
}

static void Rd_Ellipsis_init(uint8_t dot_num, uint8_t focus_index, uint8_t assist_level){

    static uint8_t focus_index_chk;
    static uint8_t assist_level_chk;
    static uint8_t dot_num_chk;
    static uint8_t ui_update;

    // 最多只有10頁
    if (dot_num > 10) {
        dot_num = 10;
    }

    // 初始化最多放10個dot的容器
    if (!Rd_Ellipsis_Container) {
        Rd_Ellipsis_Container = ituSceneFindWidget(&theScene, "Rd_Ellipsis_Container");
        assert(Rd_Ellipsis_Container);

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

        // 讓第一次初始化時更新 Ellipsis dot
        focus_index_chk  = 0xFF;
        assist_level_chk = 0xFF;
    }

    // 助力等級改變
    if (assist_level_chk != assist_level) {
        assist_level_chk = assist_level;
        ui_update = 1;
    }

    // Riding Page切換
    if (focus_index_chk != focus_index) {
        focus_index_chk = focus_index;
        ui_update = 1;
    }

    // Riding Page頁數量改變
    if (dot_num_chk != dot_num) {
        dot_num_chk = dot_num;
        ui_update = 1;
    }

    // 更新 Ellipsis dot UI
    if (ui_update == 1) {
        ui_update = 0;

        // 釋放掉原本助力等級顏色的3個dot
        release_Rd_Ellipsis();

        // 依照 dot_num 複製 Icon, 修改名稱後, 放入容器 (Rd_Ellipsis_Container)
        for (int i = 0; i < dot_num; i++) {

            if (Rd_Ellipsis_dot_Icon[i] == NULL) {

                uint8_t name[50];

                sprintf(name, "Rd_Ellipsis_dot_Icon_%d", i);
                ituIconClone((ITUWidget*)Rd_Ellipsis_tmpl_dot_Icon[assist_level], (ITUWidget**)&Rd_Ellipsis_dot_Icon[i]);
                ituWidgetSetName(Rd_Ellipsis_dot_Icon[i], name);
                ituWidgetAdd(Rd_Ellipsis_Container, Rd_Ellipsis_dot_Icon[i]);

                // dot 調整到 正確位置
                uint8_t offset_x = (10 - dot_num) * 10;

                Rd_Ellipsis_dot_Icon[i]->widget.rect.x = offset_x + i * 20;

                if (focus_index == i) {
                    Rd_Ellipsis_dot_Icon[i]->widget.color.alpha = 0xFF;  // 亮
                } else {
                    Rd_Ellipsis_dot_Icon[i]->widget.color.alpha = 0x4D;  // 暗
                }
            }

        }
    }
}


void Last_sibling_set_NULL(){

    if (Rd_CoverFlow1->fwin.widget.tree.child != NULL) { // [0]

        if (Rd_CoverFlow1->fwin.widget.tree.child->sibling != NULL) { // [1]

            if (Rd_CoverFlow1->fwin.widget.tree.child->sibling->sibling != NULL) { // [2]

                if (Rd_CoverFlow1->fwin.widget.tree.child->sibling->sibling->sibling != NULL) { // [3]

                    if (Rd_CoverFlow1->fwin.widget.tree.child->sibling->sibling->sibling->sibling != NULL) { // [4]

                        if (Rd_CoverFlow1->fwin.widget.tree.child->sibling->sibling->sibling->sibling->sibling != NULL) { // [5]

                            if (Rd_CoverFlow1->fwin.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling != NULL) { // [6]

                                if (Rd_CoverFlow1->fwin.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling != NULL) { // [7]

                                    if (Rd_CoverFlow1->fwin.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling != NULL) { // [8]

                                        if (Rd_CoverFlow1->fwin.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling != NULL) { // [9]

                                            Rd_CoverFlow1->fwin.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling = NULL;
                                            return;
                                        }

                                        Rd_CoverFlow1->fwin.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling = NULL;
                                        return;
                                    }

                                    Rd_CoverFlow1->fwin.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling = NULL;
                                    return;
                                }

                                Rd_CoverFlow1->fwin.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling = NULL;
                                return;
                            }

                            Rd_CoverFlow1->fwin.widget.tree.child->sibling->sibling->sibling->sibling->sibling = NULL;
                            return;
                        }

                        Rd_CoverFlow1->fwin.widget.tree.child->sibling->sibling->sibling->sibling = NULL;
                        return;
                    }

                    Rd_CoverFlow1->fwin.widget.tree.child->sibling->sibling->sibling = NULL;
                    return;
                }

                Rd_CoverFlow1->fwin.widget.tree.child->sibling->sibling = NULL;
                return;
            }

            Rd_CoverFlow1->fwin.widget.tree.child->sibling = NULL;
            return;
        }

        Rd_CoverFlow1->fwin.widget.tree.child = NULL;
        return;
    }
}

static void release_field_container(ITUContainer *field_container){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;
    ITUContainer *icon64px_Container;
    ITUContainer *icon32px_Container;
    ITUContainer *icon96px_Container;

    if (field_container != NULL) {

        icon96px_Container = (ITUContainer*)field_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling;
        destroy_Internal_container_icon(icon96px_Container);

        icon32px_Container = (ITUContainer*)field_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling;
        destroy_Internal_container_icon(icon32px_Container);

        icon64px_Container = (ITUContainer*)field_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling;
        destroy_Internal_container_icon(icon64px_Container);

        Dot_Text5 = (ITUText*)field_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;
        ituWidgetExit(Dot_Text5);

        Unit_Text4 = (ITUText*)field_container->widget.tree.child->sibling->sibling->sibling->sibling;
        ituWidgetExit(Unit_Text4);

        SubValue_Text3 = (ITUText*)field_container->widget.tree.child->sibling->sibling->sibling;
        ituWidgetExit(SubValue_Text3);

        MainValue_Text2 = (ITUText*)field_container->widget.tree.child->sibling->sibling;
        ituWidgetExit(MainValue_Text2);

        Title_Text1 = (ITUText*)field_container->widget.tree.child->sibling;
        ituWidgetExit(Title_Text1);

        Title_ScrollText1 = (ITUScrollText*)field_container->widget.tree.child;
        ituWidgetExit(&Title_ScrollText1->text);
    }

}

static void release_screen_container(ITUContainer *screen_container){

    ITUContainer *Field_Container[4];

    Field_Container[0] = (ITUContainer*)screen_container->widget.tree.child;
    Field_Container[1] = (ITUContainer*)screen_container->widget.tree.child->sibling;
    Field_Container[2] = (ITUContainer*)screen_container->widget.tree.child->sibling->sibling;
    Field_Container[3] = (ITUContainer*)screen_container->widget.tree.child->sibling->sibling->sibling;

    release_field_container(Field_Container[0]);
    free(Field_Container[0]);

    release_field_container(Field_Container[1]);
    free(Field_Container[1]);

    release_field_container(Field_Container[2]);
    free(Field_Container[2]);

    release_field_container(Field_Container[3]);
    free(Field_Container[3]);

}

static void release_Rd_Screen_Containers(){

    // 釋放掉原本 10個 Riding Data Containers
    if (Rd_Screen_Containers[9]) {
        release_screen_container(Rd_Screen_Containers[9]);
        Last_sibling_set_NULL();
        free(Rd_Screen_Containers[9]);
        Rd_Screen_Containers[9] = NULL;
    }

    if (Rd_Screen_Containers[8]) {
        release_screen_container(Rd_Screen_Containers[8]);
        Last_sibling_set_NULL();
        free(Rd_Screen_Containers[8]);
        Rd_Screen_Containers[8] = NULL;
    }

    if (Rd_Screen_Containers[7]) {
        release_screen_container(Rd_Screen_Containers[7]);
        Last_sibling_set_NULL();
        free(Rd_Screen_Containers[7]);
        Rd_Screen_Containers[7] = NULL;
    }

    if (Rd_Screen_Containers[6]) {
        release_screen_container(Rd_Screen_Containers[6]);
        Last_sibling_set_NULL();
        free(Rd_Screen_Containers[6]);
        Rd_Screen_Containers[6] = NULL;
    }

    if (Rd_Screen_Containers[5]) {
        release_screen_container(Rd_Screen_Containers[5]);
        Last_sibling_set_NULL();
        free(Rd_Screen_Containers[5]);
        Rd_Screen_Containers[5] = NULL;
    }

    if (Rd_Screen_Containers[4]) {
        release_screen_container(Rd_Screen_Containers[4]);
        Last_sibling_set_NULL();
        free(Rd_Screen_Containers[4]);
        Rd_Screen_Containers[4] = NULL;
    }

    if (Rd_Screen_Containers[3]) {
        release_screen_container(Rd_Screen_Containers[3]);
        Last_sibling_set_NULL();
        free(Rd_Screen_Containers[3]);
        Rd_Screen_Containers[3] = NULL;
    }

    if (Rd_Screen_Containers[2]) {
        release_screen_container(Rd_Screen_Containers[2]);
        Last_sibling_set_NULL();
        free(Rd_Screen_Containers[2]);
        Rd_Screen_Containers[2] = NULL;
    }

    if (Rd_Screen_Containers[1]) {
        release_screen_container(Rd_Screen_Containers[1]);
        Last_sibling_set_NULL();
        free(Rd_Screen_Containers[1]);
        Rd_Screen_Containers[1] = NULL;
    }

    if (Rd_Screen_Containers[0]) {
        release_screen_container(Rd_Screen_Containers[0]);
        Last_sibling_set_NULL();
        free(Rd_Screen_Containers[0]);
        Rd_Screen_Containers[0] = NULL;
    }

}

void Rd_Layer_init(uint8_t page_num, uint8_t* focus_index, uint8_t assist_level, DataScreen_t* data_screens){

    static uint8_t focus_index_chk;
    static uint8_t assist_level_chk;
    static uint8_t page_num_chk;
    static uint8_t ui_update;
    static uint16_t total_df_num_chk;
    static uint8_t field_num_chk[DATA_SCREENS_NUM_MAX];
    static uint8_t screen_enable_chk[DATA_SCREENS_NUM_MAX];
    static uint8_t screen_visible_chk[DATA_SCREENS_NUM_MAX];

    uint8_t assist_level_change = 0;
    uint8_t focus_index_change  = 0;
    uint8_t page_num_change     = 0;

    int8_t focus_index_diff = 0;

    if (!Rd_Layer9) {
        Rd_Layer9 = ituSceneFindWidget(&theScene, "Rd_Layer9");
        assert(Rd_Layer9);

        //Rd_Layer9->widget.effects[2] = ITU_EFFECT_FADE; // 設定淡出隱藏動畫
    }

    if (!Rd_Background1) {
        Rd_Background1 = ituSceneFindWidget(&theScene, "Rd_Background1");
        assert(Rd_Background1);
        Rd_Background1->icon.widget.color.alpha = 0;              // 將黑色背景設成100%透明

        // 讓第一次初始化時更新 Ellipsis dot
        assist_level_chk = 0xFF;
        page_num_chk     = 0xFF;
    }

    if (!Rd_CoverFlow1) {
        Rd_CoverFlow1 = ituSceneFindWidget(&theScene, "Rd_CoverFlow1");
        assert(Rd_CoverFlow1);

        Rd_CoverFlow1->coverFlowFlags = Rd_CoverFlow1->coverFlowFlags | ITU_COVERFLOW_CYCLE; // CoverFlow 循環模式  Page0 -> Page1 -> .... -> Last_Page -> Page0
    }

    if (!Rd_Screen_Container1) {
        Rd_Screen_Container1 = ituSceneFindWidget(&theScene, "Rd_Screen_Container1");
        assert(Rd_Screen_Container1);

        Rd_Screen_Container1->widget.rect.x = 240;   // 把Riding Data Container 樣板移到畫面外
        Rd_Screen_Container1->widget.rect.y = 320;
    }

    if (!RD_Field_Container1) {
        RD_Field_Container1 = ituSceneFindWidget(&theScene, "RD_Field_Container1");
        assert(RD_Field_Container1);


        // 先讓一個Screen裡面有4個 Date Field
        RD_Field_Container[0] = RD_Field_Container1;

        for (int i = 1; i < FIELD_NUM_MAX; i++) {
            uint8_t name[50];
            sprintf(name, "RD_Field_Container%d", i + 1);
            ituContainerClone((ITUWidget*)RD_Field_Container1, (ITUWidget**)&RD_Field_Container[i]);
            ituWidgetSetName(RD_Field_Container[i], name);
            ituWidgetAdd(Rd_Screen_Container1, RD_Field_Container[i]);
        }

        RD_Field_Container[0]->widget.rect.x = 0;
        RD_Field_Container[0]->widget.rect.y = 0;

        RD_Field_Container[1]->widget.rect.x = 120;
        RD_Field_Container[1]->widget.rect.y = 0;

        RD_Field_Container[2]->widget.rect.x = 120;
        RD_Field_Container[2]->widget.rect.y = 160;

        RD_Field_Container[3]->widget.rect.x = 0;
        RD_Field_Container[3]->widget.rect.y = 160;

        // 全部 Field 先都隱藏
        for (int i = 1; i < FIELD_NUM_MAX; i++) {
            ituWidgetSetVisible(RD_Field_Container[i], false);
        }

    }

    if (!Rd_Title_ScrollText1) {
        Rd_Title_ScrollText1 = ituSceneFindWidget(&theScene, "Rd_Title_ScrollText1");
        assert(Rd_Title_ScrollText1);

        Rd_Title_ScrollText1->text.letterSpacing = 5; // 預設字距:5pt
    }

    if (!Rd_Title_Text1) {
        Rd_Title_Text1 = ituSceneFindWidget(&theScene, "Rd_Title_Text1");
        assert(Rd_Title_Text1);

        Rd_Title_Text1->letterSpacing = 5;  // 預設字距:5pt
    }

    if (Rd_Title_Text1) {
        // 先複製12個 Text 移動到畫面外
        for (int i = 0; i < MAX_LINES; i++) {
            if (!Rd_Description_Texts[i]) {
                uint8_t name[50];
                sprintf(name, "Rd_Description_Texts_%d", i);
                ituTextClone((ITUWidget*)Rd_Title_Text1, (ITUWidget**)&Rd_Description_Texts[i]);
                ituWidgetSetName(Rd_Description_Texts[i], name);
                ituWidgetAdd(RD_Field_Container1, Rd_Description_Texts[i]);
                ituWidgetSetPosition(Rd_Description_Texts[i], 240, 320);
                Rd_Description_Texts[i]->widget.rect.width = 240;
                ituTextSetFontSize(Rd_Description_Texts[i],18);
                Rd_Description_Texts[i]->layout = ITU_LAYOUT_TOP_LEFT;
            }
        }
    }


    if (!Rd_MainValue_Text2) {
        Rd_MainValue_Text2 = ituSceneFindWidget(&theScene, "Rd_MainValue_Text2");
        assert(Rd_MainValue_Text2);
    }

    if (!Rd_SubValue_Text3) {
        Rd_SubValue_Text3 = ituSceneFindWidget(&theScene, "Rd_SubValue_Text3");
        assert(Rd_SubValue_Text3);
    }

    if (!Rd_dot_Text5) {
        Rd_dot_Text5 = ituSceneFindWidget(&theScene, "Rd_dot_Text5");
        assert(Rd_dot_Text5);
    }

    if (!Rd_Unit_Text4) {
        Rd_Unit_Text4 = ituSceneFindWidget(&theScene, "Rd_Unit_Text4");
        assert(Rd_Unit_Text4);
    }

    // 助力等級改變
    if (assist_level_chk != assist_level) {
        assist_level_chk = assist_level;

        ui_update = 1;
        assist_level_change = 1;
    }

    // Riding Page切換
    if (focus_index_chk != *focus_index) {
        focus_index_diff = *focus_index - focus_index_chk;
        focus_index_chk = *focus_index;

        ui_update = 1;
        focus_index_change = 1;
    }

    // Riding Page 頁數量改變
    if (page_num_chk != page_num) {
        page_num_chk = page_num;

        if (*focus_index >= (page_num - 1)) {
            *focus_index = (page_num - 1);

            focus_index_change = 1;
        }

        ui_update = 1;
        page_num_change = 1;
    }

    // 計算 Riding Data Field 總數量
    uint16_t total_df_num = 0;
    for (int s_idx = 0; s_idx < DATA_SCREENS_NUM_MAX; s_idx++) {
        if (data_screens[s_idx].enable == true && data_screens[s_idx].visible == true) {
            total_df_num += data_screens[s_idx].field_num;
        }
    }

    // 確認 Riding Data Field 總數量是否改變
    if (total_df_num_chk != total_df_num) {
        total_df_num_chk = total_df_num;

        ui_update = 1;
        page_num_change = 1;
    }

    // 確認 data_screens 每一頁的 Field 數量是否有改變
    for (int s_idx = 0; s_idx < DATA_SCREENS_NUM_MAX; s_idx++) {
        if (data_screens[s_idx].field_num != field_num_chk[s_idx]) {
            field_num_chk[s_idx] = data_screens[s_idx].field_num;

            ui_update = 1;
            page_num_change = 1;
        }
    }

    // 確認 data_screens enable 狀態是否改變
    for (int s_idx = 0; s_idx < DATA_SCREENS_NUM_MAX; s_idx++) {
        if (data_screens[s_idx].enable != screen_enable_chk[s_idx]) {
            screen_enable_chk[s_idx] = data_screens[s_idx].enable;

            ui_update = 1;
            page_num_change = 1;
        }
    }

    // 確認 data_screens visible 狀態是否改變
    for (int s_idx = 0; s_idx < DATA_SCREENS_NUM_MAX; s_idx++) {
        if (data_screens[s_idx].visible != screen_visible_chk[s_idx]) {
            screen_visible_chk[s_idx] = data_screens[s_idx].visible;

            ui_update = 1;
            page_num_change = 1;
        }
    }

    // 確認 Data Screen內容是否有任何改變
    uint8_t* DataScreen_rawdata = get_DataScreen_rawdata();
    static uint8_t DataScreen_rawdata_chk[70];

    if (memcmp(DataScreen_rawdata_chk, DataScreen_rawdata, sizeof(DataScreen_rawdata_chk)) != 0) {
        memcpy(DataScreen_rawdata_chk, DataScreen_rawdata, sizeof(DataScreen_rawdata_chk));
        ui_update       = 1;
        page_num_change = 1;
    }

    // 更新 Layer UI
    if (ui_update == 1) {
        ui_update = 0;

        if (page_num_change) {

            // 先釋放掉所有Page的Container
            release_Rd_Screen_Containers();

            // Riding Data最多10頁防止輸入 > 10
            if (page_num > 10) {
                page_num = 10;
            }

            uint8_t visible = Is_Rd_ui_show(); // 確認當下是否顯示中

            if (visible == 1) ituWidgetSetVisible(Rd_Layer9, false);

            for (int s_idx = 0; s_idx < DATA_SCREENS_NUM_MAX; s_idx++) {
                if (data_screens[s_idx].enable == true && data_screens[s_idx].visible == true) {

                    if (Rd_Screen_Containers[s_idx] == NULL) {
                        uint8_t name[30];
                        sprintf(name, "Rd_Screen_Containers_%d", s_idx);
                        ituContainerClone((ITUWidget*)Rd_Screen_Container1, (ITUWidget**)&Rd_Screen_Containers[s_idx]);
                        ituWidgetSetName(Rd_Screen_Containers[s_idx], name);
                        ituWidgetAdd(Rd_CoverFlow1, Rd_Screen_Containers[s_idx]);

                        ITUContainer *Field_Container[4];

                        Field_Container[0] = (ITUContainer*)Rd_Screen_Containers[s_idx]->widget.tree.child;
                        Field_Container[1] = (ITUContainer*)Rd_Screen_Containers[s_idx]->widget.tree.child->sibling;
                        Field_Container[2] = (ITUContainer*)Rd_Screen_Containers[s_idx]->widget.tree.child->sibling->sibling;
                        Field_Container[3] = (ITUContainer*)Rd_Screen_Containers[s_idx]->widget.tree.child->sibling->sibling->sibling;

                        for (int f_idx = 0; f_idx < data_screens[s_idx].field_num; f_idx++) {
                            ituWidgetSetVisible(Field_Container[f_idx], true);
                        }
                    }
                }
            }

            if (visible == 1) ituWidgetSetVisible(Rd_Layer9, true);

            ituCoverFlowGoto(Rd_CoverFlow1, *focus_index);
        }

        // 切換頁面
        if (focus_index_change) {
            if (page_num_change == 0) {
                if (abs(focus_index_diff) == 1) {
                    if (focus_index_diff > 0) {
                        ituCoverFlowNext(Rd_CoverFlow1); // 下一頁
                    } else if (focus_index_diff < 0) {
                        ituCoverFlowPrev(Rd_CoverFlow1); // 上一頁
                    }
                } else {
                    if (focus_index_diff == -(page_num - 1)) {        // 如果等於 -(page num -1) 循環回到 0
                        if ((focus_index_diff == 0) && (page_num - 1 == 0)) { // 如果只剩1頁可顯示, 第1頁就是最後1頁
                        } else {
                            ituCoverFlowNext(Rd_CoverFlow1);
                        }
                    } else if (focus_index_diff == (page_num - 1)) {  // 如果等於  (page num -1) 循環回到 last Page
                        ituCoverFlowPrev(Rd_CoverFlow1);
                    } else {
                        ituCoverFlowGoto(Rd_CoverFlow1, *focus_index);
                    }
                }
            }
        }

        // 初始 Ellipsis dot focus在 index = 0
        Rd_Ellipsis_init(page_num, *focus_index, assist_level);
    }
}

// =============================================================================================

// =============================================================================================

void Refresh_RidingData(DataScreen_t* data_screens, UIRidingData_t rd, uint8_t sys_unit, uint8_t assist_level, uint8_t lang){

    for (int s_idx = 0; s_idx < DATA_SCREENS_NUM_MAX; s_idx++) {
        if (data_screens[s_idx].enable == true && data_screens[s_idx].visible == true) {

            if (Rd_Screen_Containers[s_idx] != NULL) {
                ITUContainer *Field_Container[4];

                Field_Container[0] = (ITUContainer*)Rd_Screen_Containers[s_idx]->widget.tree.child;
                Field_Container[1] = (ITUContainer*)Rd_Screen_Containers[s_idx]->widget.tree.child->sibling;
                Field_Container[2] = (ITUContainer*)Rd_Screen_Containers[s_idx]->widget.tree.child->sibling->sibling;
                Field_Container[3] = (ITUContainer*)Rd_Screen_Containers[s_idx]->widget.tree.child->sibling->sibling->sibling;

                for (int f_idx = 0; f_idx < (data_screens[s_idx].field_num); f_idx++) {

                    if (strcmp(data_screens[s_idx].field_data[f_idx], "Speed") == 0) {
                        set_RidingData_BikeSpeed(Field_Container[f_idx], rd.speed, sys_unit, assist_level, lang, data_screens[s_idx].field_num, f_idx); //sys_bike_speed
                    }

                    if (strcmp(data_screens[s_idx].field_data[f_idx], "Range") == 0) {
                        set_RidingData_RemainRange(Field_Container[f_idx], rd.remainingrange, sys_unit, assist_level, lang, data_screens[s_idx].field_num, f_idx);
                    }

                    if (strcmp(data_screens[s_idx].field_data[f_idx], "Distance") == 0) {
                        set_RidingData_TripDistance(Field_Container[f_idx], rd.distance, sys_unit, assist_level, lang, data_screens[s_idx].field_num, f_idx);
                    }

                    if (strcmp(data_screens[s_idx].field_data[f_idx], "Trip time") == 0) {
                        set_RidingData_TripTime(Field_Container[f_idx], rd.triptime, assist_level, lang, data_screens[s_idx].field_num, f_idx);
                    }

                    if (strcmp(data_screens[s_idx].field_data[f_idx], "Cadence") == 0) {
                        set_RidingData_Cadence(Field_Container[f_idx], rd.cadence, assist_level, lang, data_screens[s_idx].field_num, f_idx);
                    }

                    if (strcmp(data_screens[s_idx].field_data[f_idx], "ODO") == 0) {
                        set_RidingData_ODO(Field_Container[f_idx], rd.odo, sys_unit, assist_level, lang, data_screens[s_idx].field_num, f_idx);
                    }

                    if (strcmp(data_screens[s_idx].field_data[f_idx], "Time") == 0) {
                        set_RidingData_Time(Field_Container[f_idx], rd.time, assist_level, lang, data_screens[s_idx].field_num, f_idx);
                    }

                    if (strcmp(data_screens[s_idx].field_data[f_idx], "Calories") == 0) {
                        set_RidingData_Calories(Field_Container[f_idx], rd.calories, assist_level, lang, data_screens[s_idx].field_num, f_idx);
                    }

                    if (strcmp(data_screens[s_idx].field_data[f_idx], "Elevation") == 0) {
                        set_RidingData_Elevation(Field_Container[f_idx], rd.elevation, sys_unit, assist_level, lang, data_screens[s_idx].field_num, f_idx);
                    }

                    if (strcmp(data_screens[s_idx].field_data[f_idx], "Phone battery") == 0) {
                        set_RidingData_Phonebattery(Field_Container[f_idx], rd.phonebattery, assist_level, lang, data_screens[s_idx].field_num, f_idx);
                    }

                    if (strcmp(data_screens[s_idx].field_data[f_idx], "Avg speed") == 0) {
                        set_RidingData_AvgSpeed(Field_Container[f_idx], rd.avgspeed, sys_unit, assist_level, lang, data_screens[s_idx].field_num, f_idx);
                    }

                    if (strcmp(data_screens[s_idx].field_data[f_idx], "Avg cadence") == 0) {
                        set_RidingData_AvgCadence(Field_Container[f_idx], rd.avgcadence, assist_level, lang, data_screens[s_idx].field_num, f_idx);
                    }

                    if (strcmp(data_screens[s_idx].field_data[f_idx], "Power") == 0) {
                        set_RidingData_Power(Field_Container[f_idx], rd.power, assist_level, lang, data_screens[s_idx].field_num, f_idx);
                    }

                    if (strcmp(data_screens[s_idx].field_data[f_idx], "Avg power") == 0) {
                        set_RidingData_AvgPower(Field_Container[f_idx], rd.avgpower, assist_level, lang, data_screens[s_idx].field_num, f_idx);
                    }

                    if (strcmp(data_screens[s_idx].field_data[f_idx], "Battery level") == 0) {
                        set_RidingData_Batterylevel(Field_Container[f_idx], rd.batterylevel, assist_level, lang, data_screens[s_idx].field_num, f_idx);
                    }

                    if (strcmp(data_screens[s_idx].field_data[f_idx], "Main battery") == 0) {
                        set_RidingData_MainBattery(Field_Container[f_idx], rd.mainbattery, assist_level, lang, data_screens[s_idx].field_num, f_idx);
                    }

                    if (strcmp(data_screens[s_idx].field_data[f_idx], "Sub battery") == 0) {
                        set_RidingData_SubBattery(Field_Container[f_idx], rd.subbattery, assist_level, lang, data_screens[s_idx].field_num, f_idx);
                    }

                    if (strcmp(data_screens[s_idx].field_data[f_idx], "Heart rate") == 0) {
                        set_RidingData_HeartRate(Field_Container[f_idx], rd.heartrate, assist_level, lang, data_screens[s_idx].field_num, f_idx);
                    }

                    if (strcmp(data_screens[s_idx].field_data[f_idx], "Max speed") == 0) {
                        set_RidingData_MaxSpeed(Field_Container[f_idx], rd.maxspeed, sys_unit, assist_level, lang, data_screens[s_idx].field_num, f_idx);
                    }

                    if (strcmp(data_screens[s_idx].field_data[f_idx], "Max power") == 0) {
                        set_RidingData_MaxPower(Field_Container[f_idx], rd.maxpower, assist_level, lang, data_screens[s_idx].field_num, f_idx);
                    }

                    if (strcmp(data_screens[s_idx].field_data[f_idx], "Max cadence") == 0) {
                        set_RidingData_MaxCadence(Field_Container[f_idx], rd.maxcadence, assist_level, lang, data_screens[s_idx].field_num, f_idx);
                    }

                    //=======================確認TPMS單位顯示==========================
                    uint8_t tpms_config_unit = 0;  // 0:公制  1:英制  
                    
                    if (sys_tpms_unit == 0) {   // 使用全域單位
                        tpms_config_unit = sys_unit;
                    } else {                    // 使用獨立單位
                        if      (sys_tpms_unit == 1) tpms_config_unit = 0; // 0:公制
                        else if (sys_tpms_unit == 2) tpms_config_unit = 1; // 1:英制
                    }

                    if (strcmp(data_screens[s_idx].field_data[f_idx], "Front Tire") == 0) {
                        set_RidingData_FrontTPMS(Field_Container[f_idx], rd.frontTPMS_conn, rd.frontTPMS_Alarm, rd.frontTPMS, tpms_config_unit, assist_level, lang, data_screens[s_idx].field_num, f_idx);
                    }

                    if (strcmp(data_screens[s_idx].field_data[f_idx], "Rear Tire") == 0) {
                        set_RidingData_RearTPMS(Field_Container[f_idx], rd.rearTPMS_conn, rd.rearTPMS_Alarm, rd.rearTPMS, tpms_config_unit, assist_level, lang, data_screens[s_idx].field_num, f_idx);
                    }

                    if (strcmp(data_screens[s_idx].field_data[f_idx], "Navigation") == 0 && Rd_CoverFlow1->frame == 0) {
#if defined(_HMI20_GOMINI_) || defined(_HMI20_EVO3_)
                        set_RidingData_Navigation_LV2(Field_Container[f_idx], rd.nav_distToIns1, rd.nav_ins1, rd.nav_ins2, sys_unit, assist_level, lang, rd.nav_en);

                        set_RidingData_Estimated_Time_of_Arrival(Field_Container[1], rd.nav_eta, assist_level, lang, 3, 1, rd.nav_en);
                        if (!ituWidgetIsVisible(Field_Container[1])) ituWidgetSetVisible(Field_Container[1], true);

                        set_RidingData_Estimated_Distance_of_Arrival(Field_Container[2], rd.nav_eda, sys_unit, assist_level, lang, 3, 2, rd.nav_en);
                        if (!ituWidgetIsVisible(Field_Container[2])) ituWidgetSetVisible(Field_Container[2], true);
#elif defined(_HMI20_DASH2_)
                        set_RidingData_Navigation_LV1(Field_Container[f_idx], rd.nav_distToIns1, rd.nav_ins1, rd.nav_ins2, sys_unit, assist_level, lang, rd.nav_en);
#endif
                    }

                }
            }
        }
    }

    alarm_cnt_process();
}

void set_RidingData_BikeSpeed(ITUContainer* rd_container, uint16_t spd_kph, uint8_t sys_unit, uint8_t assist_level, uint8_t lang, uint8_t field_num, uint8_t f_idx){

    if (rd_container != NULL) {

        if (field_num == 4) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 175;
            }
            if (f_idx == 3) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 175;
            }
            set_RidingData_BikeSpeed_LV3(rd_container, spd_kph, sys_unit, assist_level, lang);
        }

        if (field_num == 3) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 57;
                set_RidingData_BikeSpeed_LV2(rd_container, spd_kph, sys_unit, assist_level, lang);
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 198;
                set_RidingData_BikeSpeed_LV3(rd_container, spd_kph, sys_unit, assist_level, lang);
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 198;
                set_RidingData_BikeSpeed_LV3(rd_container, spd_kph, sys_unit, assist_level, lang);
            }
        }

        if (field_num == 2) {

            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 39;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 171;
            }

            set_RidingData_BikeSpeed_LV2(rd_container, spd_kph, sys_unit, assist_level, lang);
        }

        if (field_num == 1) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 0;
                set_RidingData_BikeSpeed_LV1(rd_container, spd_kph, sys_unit, assist_level, lang);
            }
        }

    }

}

void set_RidingData_BikeSpeed_LV1(ITUContainer* rd_container, uint16_t spd_kph, uint8_t sys_unit, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart = 0;
    uint8_t  decimalPart = 0;

    uint8_t integerPart_str[5];
    uint8_t decimalPart_str[5];

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 310;  //295 ------------------------------------

        if (sys_unit == 0) {         // Metric
            integerPart = spd_kph / 10;
            decimalPart = spd_kph % 10;
        } else if (sys_unit == 1) {  // Imperial
            uint16_t spd_mph = 0;
            spd_mph = (spd_kph * 6214) / 10000;
            integerPart = spd_mph / 10;
            decimalPart = spd_mph % 10;
        }

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 25);
        ituTextSetFontSize(&Title_ScrollText1->text, 25);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("SPEED", lang));  // LANG_DE  lang

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 56;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 56;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 ===============================================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 65);
        } else if (integerPart >= 100) {
            ituTextSetFontSize(MainValue_Text2, 80);
        } else {
            ituTextSetFontSize(MainValue_Text2, 110);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 5;
        MainValue_Text2->widget.rect.height = h_chk + 10; //h_chk ------------------------------------

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 5;
        // ================= 主數據 ======================================

        // ================= 小數點 =======================
        Dot_Text5->layout = ITU_LAYOUT_CENTER;

        ituTextSetFontSize(Dot_Text5, 60);
        ituTextSetString(Dot_Text5, ".");

        // 計算字串渲染後的長度
        ituFtGetTextDimension(".", &w_chk, &h_chk);
        Dot_Text5->widget.rect.width  = w_chk;
        Dot_Text5->widget.rect.height = h_chk + 10; //h_chk


        if (integerPart >= 1000) {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 4;
        } else if (integerPart >= 100) {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 20;
        } else {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 51;
        }

        Dot_Text5->widget.rect.x = pos_x;
        pos_x += w_chk;

        ituWidgetSetVisible(Dot_Text5, true);
        // ================= 小數點 =======================

        // ================= 副數據 =======================
        SubValue_Text3->layout = ITU_LAYOUT_CENTER;

        ituTextSetFontSize(SubValue_Text3, 60);
        sprintf(decimalPart_str, "%d", decimalPart);
        ituTextSetString(SubValue_Text3, decimalPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(decimalPart_str, &w_chk, &h_chk);
        SubValue_Text3->widget.rect.width  = w_chk + 4;
        SubValue_Text3->widget.rect.height = h_chk + 10; //h_chk ------------------------------------


        if (integerPart >= 1000) {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 4;
        } else if (integerPart >= 100) {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 20;
        } else {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 51;
        }

        SubValue_Text3->widget.rect.x = pos_x;
        ituWidgetSetVisible(SubValue_Text3, true);

        pos_x += w_chk + 4;

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;
        SubValue_Text3->widget.rect.x  += offset_x;
        Dot_Text5->widget.rect.x       += offset_x;



        // ================= 單位 =======================
        Unit_Text4->widget.rect.y = 216;

        if (sys_unit == 0) {         // Metric
            ituTextSetString(Unit_Text4, "km/h");
        } else if (sys_unit == 1) {  // Imperial
            ituTextSetString(Unit_Text4, "mph");
        }
    }

}

void set_RidingData_BikeSpeed_LV2(ITUContainer* rd_container ,uint16_t spd_kph, uint8_t sys_unit, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart = 0;
    uint8_t  decimalPart = 0;

    uint8_t integerPart_str[5];
    uint8_t decimalPart_str[5];

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 140;

        if (sys_unit == 0) {         // Metric

            integerPart = spd_kph / 10;
            decimalPart = spd_kph % 10;
        } else if (sys_unit == 1) {  // Imperial
            uint16_t spd_mph = 0;

            spd_mph = (spd_kph * 6214) / 10000;
            integerPart = spd_mph / 10;
            decimalPart = spd_mph % 10;
        }

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 18);
        ituTextSetFontSize(&Title_ScrollText1->text, 18);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("SPEED", lang));  // LANG_DE  lang

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 0;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        Title_Text1->letterSpacing            = 3; // LV2
        Title_ScrollText1->text.letterSpacing = 3; // LV2

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }

            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 ===============================================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 65);
        } else if (integerPart >= 100) {
            ituTextSetFontSize(MainValue_Text2, 80);
        } else {
            ituTextSetFontSize(MainValue_Text2, 90);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 5;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 5;
        // ================= 主數據 ======================================

        // ================= 小數點 =======================
        Dot_Text5->layout = ITU_LAYOUT_CENTER;

        ituTextSetFontSize(Dot_Text5, 60);
        ituTextSetString(Dot_Text5, ".");

        // 計算字串渲染後的長度
        ituFtGetTextDimension(".", &w_chk, &h_chk);
        Dot_Text5->widget.rect.width  = w_chk;
        Dot_Text5->widget.rect.height = h_chk + 10;


        if (integerPart >= 1000) {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 4;
        } else if (integerPart >= 100) {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 20;
        } else {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 30;
        }

        Dot_Text5->widget.rect.x = pos_x;
        pos_x += w_chk;

        ituWidgetSetVisible(Dot_Text5, true);
        // ================= 小數點 =======================

        // ================= 副數據 =======================
        SubValue_Text3->layout = ITU_LAYOUT_CENTER;

        ituTextSetFontSize(SubValue_Text3, 60);
        sprintf(decimalPart_str, "%d", decimalPart);
        ituTextSetString(SubValue_Text3, decimalPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(decimalPart_str, &w_chk, &h_chk);
        SubValue_Text3->widget.rect.width  = w_chk + 4;
        SubValue_Text3->widget.rect.height = h_chk;


        if (integerPart >= 1000) {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 4;
        } else if (integerPart >= 100) {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 20;
        } else {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 30;
        }

        SubValue_Text3->widget.rect.x = pos_x;
        ituWidgetSetVisible(SubValue_Text3, true);

        pos_x += w_chk + 4;

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;
        SubValue_Text3->widget.rect.x  += offset_x;
        Dot_Text5->widget.rect.x       += offset_x;

        // ================= 單位 =======================
        ituTextSetFontSize(Unit_Text4, 17);

        Unit_Text4->widget.rect.y = 102;

        if (sys_unit == 0) {         // Metric
            ituTextSetString(Unit_Text4, "km/h");
        } else if (sys_unit == 1) {  // Imperial
            ituTextSetString(Unit_Text4, "mph");
        }
    }

}

void set_RidingData_BikeSpeed_LV3(ITUContainer* rd_container ,uint16_t spd_kph, uint8_t sys_unit, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart = 0;
    uint8_t  decimalPart = 0;

    uint8_t integerPart_str[5];
    uint8_t decimalPart_str[5];

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.width  = 120;
        rd_container->widget.rect.height = 96;

        if (sys_unit == 0) {         // Metric

            integerPart = spd_kph / 10;
            decimalPart = spd_kph % 10;
        } else if (sys_unit == 1) {  // Imperial
            uint16_t spd_mph = 0;

            spd_mph = (spd_kph * 6214) / 10000;
            integerPart = spd_mph / 10;
            decimalPart = spd_mph % 10;
        }

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 16);
        ituTextSetFontSize(&Title_ScrollText1->text, 16);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("SPEED", lang));  // LANG_DE  lang

        Title_Text1->widget.rect.width = 113;
        Title_Text1->widget.rect.x     = 3;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 113;
        Title_ScrollText1->text.widget.rect.x     = 3;
        Title_ScrollText1->text.widget.rect.y     = 0;

        Title_Text1->letterSpacing            = 1; // LV3
        Title_ScrollText1->text.letterSpacing = 1; // LV3

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }

            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 ===============================================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 32);
        } else if (integerPart >= 100) {
            ituTextSetFontSize(MainValue_Text2, 40);
        } else {
            ituTextSetFontSize(MainValue_Text2, 50);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 5;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 20) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 5;
        // ================= 主數據 ======================================

        // ================= 小數點 =======================
        Dot_Text5->layout = ITU_LAYOUT_CENTER;

        ituTextSetFontSize(Dot_Text5, 30);
        ituTextSetString(Dot_Text5, ".");

        // 計算字串渲染後的長度
        ituFtGetTextDimension(".", &w_chk, &h_chk);
        Dot_Text5->widget.rect.width  = w_chk;
        Dot_Text5->widget.rect.height = h_chk + 10;

        if (integerPart >= 1000) {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 2;
        } else if (integerPart >= 100) {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 10;
        } else {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 20;
        }

        Dot_Text5->widget.rect.x = pos_x;
        pos_x += w_chk;

        ituWidgetSetVisible(Dot_Text5, true);
        // ================= 小數點 =======================

        // ================= 副數據 =======================
        SubValue_Text3->layout = ITU_LAYOUT_CENTER;

        ituTextSetFontSize(SubValue_Text3, 30);
        sprintf(decimalPart_str, "%d", decimalPart);
        ituTextSetString(SubValue_Text3, decimalPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(decimalPart_str, &w_chk, &h_chk);
        SubValue_Text3->widget.rect.width  = w_chk + 4;
        SubValue_Text3->widget.rect.height = h_chk + 10;


        if (integerPart >= 1000) {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 2;
        } else if (integerPart >= 100) {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 10;
        } else {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 20;
        }

        SubValue_Text3->widget.rect.x = pos_x;
        ituWidgetSetVisible(SubValue_Text3, true);

        pos_x += w_chk + 4;

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;
        SubValue_Text3->widget.rect.x  += offset_x;
        Dot_Text5->widget.rect.x       += offset_x;

        // ================= 單位 =======================
        ituTextSetFontSize(Unit_Text4, 16);
        Unit_Text4->widget.rect.width = 113;
        Unit_Text4->widget.rect.x = 3;
        Unit_Text4->widget.rect.y = 70;

        if (sys_unit == 0) {         // Metric
            ituTextSetString(Unit_Text4, "km/h");
        } else if (sys_unit == 1) {  // Imperial
            ituTextSetString(Unit_Text4, "mph");
        }
    }

}

void set_RidingData_RemainRange(ITUContainer* rd_container, uint32_t dist_km, uint8_t sys_unit, uint8_t assist_level, uint8_t lang, uint8_t field_num, uint8_t f_idx){

    if (rd_container != NULL) {

        if (field_num == 4) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 175;
            }
            if (f_idx == 3) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 175;
            }
            set_RidingData_RemainRange_LV3(rd_container, dist_km, sys_unit, assist_level, lang);
        }

        if (field_num == 3) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 57;
                set_RidingData_RemainRange_LV2(rd_container, dist_km, sys_unit, assist_level, lang);
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 198;
                set_RidingData_RemainRange_LV3(rd_container, dist_km, sys_unit, assist_level, lang);
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 198;
                set_RidingData_RemainRange_LV3(rd_container, dist_km, sys_unit, assist_level, lang);
            }
        }

        if (field_num == 2) {

            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 39;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 171;
            }

            set_RidingData_RemainRange_LV2(rd_container, dist_km, sys_unit, assist_level, lang);
        }

        if (field_num == 1) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 0;
                set_RidingData_RemainRange_LV1(rd_container, dist_km, sys_unit, assist_level, lang);
            }
        }

    }

}

void set_RidingData_RemainRange_LV1(ITUContainer* rd_container, uint32_t dist_km, uint8_t sys_unit, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint32_t integerPart         = dist_km;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 310;

        if (sys_unit == 0) {        // 公制 顯示公里 km
            sprintf(integerPart_str, "%d", dist_km);
        } else if (sys_unit == 1) { //英制  顯示英里 mi
            uint16_t dist_mi;

            dist_mi = (dist_km * 6214) / 10000;
            sprintf(integerPart_str, "%d", dist_mi);
        }

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 25);
        ituTextSetFontSize(&Title_ScrollText1->text, 25);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("RANGE", lang));

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 56;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 56;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 ========================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        if (integerPart == 0xFFFF) {
            ituTextSetFontSize(MainValue_Text2, 80);
            sprintf(integerPart_str, "%s", "--");
        } else {
            if (integerPart >= 100000) {
                ituTextSetFontSize(MainValue_Text2, 60);
            } else if (integerPart >= 10000) {
                ituTextSetFontSize(MainValue_Text2, 70);
            } else if (integerPart >= 1000) {
                ituTextSetFontSize(MainValue_Text2, 80);
            } else {
                ituTextSetFontSize(MainValue_Text2, 110);
            }
        }
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 5;
        // ================= 主數據 ========================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =======================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
        if (sys_unit == 0) {         // Metric
            ituTextSetString(Unit_Text4, "km");
        } else if (sys_unit == 1) {  // Imperial
            ituTextSetString(Unit_Text4, "mi");
        }

    }

}

void set_RidingData_RemainRange_LV2(ITUContainer* rd_container, uint32_t dist_km, uint8_t sys_unit, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint32_t integerPart         = dist_km;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 140;

        if (sys_unit == 0) {        // 公制 顯示公里 km
            sprintf(integerPart_str, "%d", dist_km);
        } else if (sys_unit == 1) { //英制  顯示英里 mi
            uint16_t dist_mi;

            dist_mi = (dist_km * 6214) / 10000;
            sprintf(integerPart_str, "%d", dist_mi);
        }

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 18);
        ituTextSetFontSize(&Title_ScrollText1->text, 18);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("RANGE", lang));

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 0;


        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        Title_Text1->letterSpacing            = 3; // LV2
        Title_ScrollText1->text.letterSpacing = 3; // LV2

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }

            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) {
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
            ituWidgetSetVisible(Title_ScrollText1, false);
            ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 ========================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        if (integerPart == 0xFFFF) {
            ituTextSetFontSize(MainValue_Text2, 80);
            sprintf(integerPart_str, "%s", "--");
        } else {
            if (integerPart >= 100000) {
                ituTextSetFontSize(MainValue_Text2, 60);
            } else if (integerPart >= 10000) {
                ituTextSetFontSize(MainValue_Text2, 65);
            } else if (integerPart >= 1000) {
                ituTextSetFontSize(MainValue_Text2, 80);
            } else {
                ituTextSetFontSize(MainValue_Text2, 90);
            }
        }
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width = w_chk + 5;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 5;
        // ================= 主數據 ========================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =======================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
        ituTextSetFontSize(Unit_Text4, 17);
        Unit_Text4->widget.rect.y = 102;

        if (sys_unit == 0) {         // Metric
            ituTextSetString(Unit_Text4, "km");
        } else if (sys_unit == 1) {  // Imperial
            ituTextSetString(Unit_Text4, "mi");
        }

    }

}

void set_RidingData_RemainRange_LV3(ITUContainer* rd_container, uint32_t dist_km, uint8_t sys_unit, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint32_t integerPart         = dist_km;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.width  = 120;
        rd_container->widget.rect.height = 96;

        if (sys_unit == 0) {        // 公制 顯示公里 km
            sprintf(integerPart_str, "%d", dist_km);
        } else if (sys_unit == 1) { //英制  顯示英里 mi
            uint16_t dist_mi;

            dist_mi = (dist_km * 6214) / 10000;
            sprintf(integerPart_str, "%d", dist_mi);
        }

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 16);
        ituTextSetFontSize(&Title_ScrollText1->text, 16);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("RANGE", lang));

        Title_Text1->widget.rect.width = 113;
        Title_Text1->widget.rect.x     = 3;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 113;
        Title_ScrollText1->text.widget.rect.x     = 3;
        Title_ScrollText1->text.widget.rect.y     = 0;


        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        Title_Text1->letterSpacing            = 1; // LV3
        Title_ScrollText1->text.letterSpacing = 1; // LV3

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }

            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) {
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
            ituWidgetSetVisible(Title_ScrollText1, false);
            ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 ========================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        if (integerPart == 0xFFFF) {
            ituTextSetFontSize(MainValue_Text2, 80);
            sprintf(integerPart_str, "%s", "--");
        } else {
            if (integerPart >= 100000) {
                ituTextSetFontSize(MainValue_Text2, 30);
            } else if (integerPart >= 10000) {
                ituTextSetFontSize(MainValue_Text2, 32);
            } else if (integerPart >= 1000) {
                ituTextSetFontSize(MainValue_Text2, 40);
            } else {
                ituTextSetFontSize(MainValue_Text2, 50);
            }
        }
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width = w_chk + 5;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 20) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 5;
        // ================= 主數據 ========================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =======================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
        ituTextSetFontSize(Unit_Text4, 16);
        Unit_Text4->widget.rect.width = 113;
        Unit_Text4->widget.rect.x = 3;
        Unit_Text4->widget.rect.y = 70;

        if (sys_unit == 0) {         // Metric
            ituTextSetString(Unit_Text4, "km");
        } else if (sys_unit == 1) {  // Imperial
            ituTextSetString(Unit_Text4, "mi");
        }

    }

}

void set_RidingData_TripDistance(ITUContainer* rd_container, uint32_t dist_100m, uint8_t sys_unit, uint8_t assist_level, uint8_t lang, uint8_t field_num, uint8_t f_idx){

    if (rd_container != NULL) {

        if (field_num == 4) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 175;
            }
            if (f_idx == 3) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 175;
            }
            set_RidingData_TripDistance_LV3(rd_container, dist_100m, sys_unit, assist_level, lang);
        }

        if (field_num == 3) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 57;
                set_RidingData_TripDistance_LV2(rd_container, dist_100m, sys_unit, assist_level, lang);
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 198;
                set_RidingData_TripDistance_LV3(rd_container, dist_100m, sys_unit, assist_level, lang);
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 198;
                set_RidingData_TripDistance_LV3(rd_container, dist_100m, sys_unit, assist_level, lang);
            }
        }

        if (field_num == 2) {

            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 39;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 171;
            }

            set_RidingData_TripDistance_LV2(rd_container, dist_100m, sys_unit, assist_level, lang);
        }

        if (field_num == 1) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 0;
                set_RidingData_TripDistance_LV1(rd_container, dist_100m, sys_unit, assist_level, lang);
            }
        }

    }

}

void set_RidingData_TripDistance_LV1(ITUContainer* rd_container, uint32_t dist_100m, uint8_t sys_unit, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint32_t integerPart = 0;
    uint8_t  decimalPart = 0;

    uint8_t integerPart_str[6];
    uint8_t decimalPart_str[5];

    if (rd_container != NULL) {

        if (sys_unit == 0) {         // Metric    公制 顯示公里 km
            integerPart = dist_100m / 10;
            decimalPart = dist_100m % 10;
        } else if (sys_unit == 1) {  // Imperial  英制  顯示英里 mi
            uint32_t dist_mi_divBy10 = 0;

            dist_mi_divBy10 = (dist_100m * 6214) / 10000;
            integerPart = dist_mi_divBy10 / 10;
            decimalPart = dist_mi_divBy10 % 10;
        }

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 310;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 25);
        ituTextSetFontSize(&Title_ScrollText1->text, 25);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("DISTANCE", lang));

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 56;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 56;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 ========================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 55);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 65);
        } else if (integerPart >= 100) {
            ituTextSetFontSize(MainValue_Text2, 80);
        } else {
            ituTextSetFontSize(MainValue_Text2, 110);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 5 + 3;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 5;
        // ================= 主數據 ========================================

        // ================= 小數點 =======================
        Dot_Text5->layout = ITU_LAYOUT_CENTER;

        ituTextSetString(Dot_Text5, ".");

        if (integerPart >= 10000) {
            ituTextSetFontSize(Dot_Text5, 50);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(Dot_Text5, 60);
        } else if (integerPart >= 100) {
            ituTextSetFontSize(Dot_Text5, 60);
        } else {
            ituTextSetFontSize(Dot_Text5, 60);
        }

        // 計算字串渲染後的長度
        ituFtGetTextDimension(".", &w_chk, &h_chk);
        Dot_Text5->widget.rect.width  = w_chk;
        Dot_Text5->widget.rect.height = h_chk + 10;

        if (integerPart >= 10000) {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 5;
        }else if (integerPart >= 1000) {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 5;
        } else if (integerPart >= 100) {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 20;
        } else {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 49;
        }

        Dot_Text5->widget.rect.x = pos_x;
        pos_x += w_chk;

        ituWidgetSetVisible(Dot_Text5, true);
        // ================= 小數點 =======================

        // ================= 副數據 =======================
        Dot_Text5->layout = ITU_LAYOUT_CENTER;

        if (integerPart >= 10000) {
            ituTextSetFontSize(SubValue_Text3, 50);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(SubValue_Text3, 60);
        } else if (integerPart >= 100) {
            ituTextSetFontSize(SubValue_Text3, 60);
        } else {
            ituTextSetFontSize(SubValue_Text3, 60);
        }

        sprintf(decimalPart_str, "%d", decimalPart);
        ituTextSetString(SubValue_Text3, decimalPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(decimalPart_str, &w_chk, &h_chk);
        SubValue_Text3->widget.rect.width  = w_chk + 4;
        SubValue_Text3->widget.rect.height = h_chk + 10;

        if (integerPart >= 10000) {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y - 4;
        }else if (integerPart >= 1000) {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y - 4;  //6
        } else if (integerPart >= 100) {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 11;
        } else {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 40;
        }

        SubValue_Text3->widget.rect.x = pos_x;
        ituWidgetSetVisible(SubValue_Text3, true);

        pos_x += w_chk + 4;

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;
        SubValue_Text3->widget.rect.x  += offset_x;
        Dot_Text5->widget.rect.x       += offset_x;

        // ================= 單位 =======================
        Unit_Text4->widget.rect.y = 216;

        if (sys_unit == 0) {         // Metric
            ituTextSetString(Unit_Text4, "km");
        } else if (sys_unit == 1) {  // Imperial
            ituTextSetString(Unit_Text4, "mi");
        }

    }
}

void set_RidingData_TripDistance_LV2(ITUContainer* rd_container, uint32_t dist_100m, uint8_t sys_unit, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint32_t integerPart = 0;
    uint8_t  decimalPart = 0;

    uint8_t integerPart_str[6];
    uint8_t decimalPart_str[5];

    if (rd_container != NULL) {

        if (sys_unit == 0) {         // Metric    公制 顯示公里 km
            integerPart = dist_100m / 10;
            decimalPart = dist_100m % 10;
        } else if (sys_unit == 1) {  // Imperial  英制  顯示英里 mi
            uint32_t dist_mi_divBy10 = 0;

            dist_mi_divBy10 = (dist_100m * 6214) / 10000;
            integerPart = dist_mi_divBy10 / 10;
            decimalPart = dist_mi_divBy10 % 10;
        }

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 140;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 18);
        ituTextSetFontSize(&Title_ScrollText1->text, 18);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("DISTANCE", lang));

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 0;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        Title_Text1->letterSpacing            = 3; // LV2
        Title_ScrollText1->text.letterSpacing = 3; // LV2

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 ========================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 55);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 65);
        } else if (integerPart >= 100) {
            ituTextSetFontSize(MainValue_Text2, 80);
        } else {
            ituTextSetFontSize(MainValue_Text2, 90);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 5 + 2;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 5;
        // ================= 主數據 ========================================

        // ================= 小數點 =======================
        Dot_Text5->layout = ITU_LAYOUT_CENTER;

        ituTextSetString(Dot_Text5, ".");

        if (integerPart >= 10000) {
            ituTextSetFontSize(Dot_Text5, 50);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(Dot_Text5, 60);
        } else if (integerPart >= 100) {
            ituTextSetFontSize(Dot_Text5, 60);
        } else {
            ituTextSetFontSize(Dot_Text5, 60);
        }

        // 計算字串渲染後的長度
        ituFtGetTextDimension(".", &w_chk, &h_chk);
        Dot_Text5->widget.rect.width  = w_chk;
        Dot_Text5->widget.rect.height = h_chk + 10;

        if (integerPart >= 10000) {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 5;
        }else if (integerPart >= 1000) {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 5;
        } else if (integerPart >= 100) {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 20;
        } else {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 30;
        }

        Dot_Text5->widget.rect.x = pos_x;
        pos_x += w_chk;

        ituWidgetSetVisible(Dot_Text5, true);
        // ================= 小數點 =======================

        // ================= 副數據 =======================
        Dot_Text5->layout = ITU_LAYOUT_CENTER;

        if (integerPart >= 10000) {
            ituTextSetFontSize(SubValue_Text3, 50);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(SubValue_Text3, 60);
        } else if (integerPart >= 100) {
            ituTextSetFontSize(SubValue_Text3, 60);
        } else {
            ituTextSetFontSize(SubValue_Text3, 60);
        }

        sprintf(decimalPart_str, "%d", decimalPart);
        ituTextSetString(SubValue_Text3, decimalPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(decimalPart_str, &w_chk, &h_chk);
        SubValue_Text3->widget.rect.width  = w_chk + 4;
        SubValue_Text3->widget.rect.height = h_chk + 10;

        if (integerPart >= 10000) {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 5 - 9;
        }else if (integerPart >= 1000) {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 6 - 9;
        } else if (integerPart >= 100) {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 20 - 9;
        } else {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 30 - 9;
        }

        SubValue_Text3->widget.rect.x = pos_x;
        ituWidgetSetVisible(SubValue_Text3, true);

        pos_x += w_chk + 4;

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;
        SubValue_Text3->widget.rect.x  += offset_x;
        Dot_Text5->widget.rect.x       += offset_x;

        // ================= 單位 =======================
        ituTextSetFontSize(Unit_Text4, 17);

        Unit_Text4->widget.rect.y = 102;

        if (sys_unit == 0) {         // Metric
            ituTextSetString(Unit_Text4, "km");
        } else if (sys_unit == 1) {  // Imperial
            ituTextSetString(Unit_Text4, "mi");
        }

    }
}

void set_RidingData_TripDistance_LV3(ITUContainer* rd_container, uint32_t dist_100m, uint8_t sys_unit, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint32_t integerPart = 0;
    uint8_t  decimalPart = 0;

    uint8_t integerPart_str[6];
    uint8_t decimalPart_str[5];

    if (rd_container != NULL) {

        if (sys_unit == 0) {         // Metric    公制 顯示公里 km
            integerPart = dist_100m / 10;
            decimalPart = dist_100m % 10;
        } else if (sys_unit == 1) {  // Imperial  英制  顯示英里 mi
            uint32_t dist_mi_divBy10 = 0;

            dist_mi_divBy10 = (dist_100m * 6214) / 10000;
            integerPart = dist_mi_divBy10 / 10;
            decimalPart = dist_mi_divBy10 % 10;
        }

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.width  = 120;
        rd_container->widget.rect.height = 96;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 16);
        ituTextSetFontSize(&Title_ScrollText1->text, 16);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("DISTANCE", lang));

        Title_Text1->widget.rect.width = 113;
        Title_Text1->widget.rect.x     = 3;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 113;
        Title_ScrollText1->text.widget.rect.x     = 3;
        Title_ScrollText1->text.widget.rect.y     = 0;

        Title_Text1->letterSpacing            = 1; // LV3
        Title_ScrollText1->text.letterSpacing = 1; // LV3

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 ========================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 30);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 32);
        } else if (integerPart >= 100) {
            ituTextSetFontSize(MainValue_Text2, 40);
        } else {
            ituTextSetFontSize(MainValue_Text2, 50);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 5;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 20) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 5;
        // ================= 主數據 ========================================

        // ================= 小數點 =======================
        Dot_Text5->layout = ITU_LAYOUT_CENTER;

        ituTextSetString(Dot_Text5, ".");

        if (integerPart >= 10000) {
            ituTextSetFontSize(Dot_Text5, 25);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(Dot_Text5, 30);
        } else if (integerPart >= 100) {
            ituTextSetFontSize(Dot_Text5, 30);
        } else {
            ituTextSetFontSize(Dot_Text5, 30);
        }

        // 計算字串渲染後的長度
        ituFtGetTextDimension(".", &w_chk, &h_chk);
        Dot_Text5->widget.rect.width  = w_chk;
        Dot_Text5->widget.rect.height = h_chk + 10;

        if (integerPart >= 10000) {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 5;
        }else if (integerPart >= 1000) {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 2;
        } else if (integerPart >= 100) {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 10;
        } else {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 20;
        }

        Dot_Text5->widget.rect.x = pos_x;
        pos_x += w_chk;

        ituWidgetSetVisible(Dot_Text5, true);
        // ================= 小數點 =======================

        // ================= 副數據 =======================
        Dot_Text5->layout = ITU_LAYOUT_CENTER;

        if (integerPart >= 10000) {
            ituTextSetFontSize(SubValue_Text3, 25);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(SubValue_Text3, 30);
        } else if (integerPart >= 100) {
            ituTextSetFontSize(SubValue_Text3, 30);
        } else {
            ituTextSetFontSize(SubValue_Text3, 30);
        }

        sprintf(decimalPart_str, "%d", decimalPart);
        ituTextSetString(SubValue_Text3, decimalPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(decimalPart_str, &w_chk, &h_chk);
        SubValue_Text3->widget.rect.width  = w_chk + 4;
        SubValue_Text3->widget.rect.height = h_chk + 10;

        if (integerPart >= 10000) {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 5 - 9;
        }else if (integerPart >= 1000) {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 2 - 9;
        } else if (integerPart >= 100) {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 10 - 9;
        } else {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 20 - 9;
        }

        SubValue_Text3->widget.rect.x = pos_x;
        ituWidgetSetVisible(SubValue_Text3, true);

        pos_x += w_chk + 4;

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;
        SubValue_Text3->widget.rect.x  += offset_x;
        Dot_Text5->widget.rect.x       += offset_x;

        // ================= 單位 =======================
        ituTextSetFontSize(Unit_Text4, 16);
        Unit_Text4->widget.rect.width = 113;
        Unit_Text4->widget.rect.x = 3;
        Unit_Text4->widget.rect.y = 70;

        if (sys_unit == 0) {         // Metric
            ituTextSetString(Unit_Text4, "km");
        } else if (sys_unit == 1) {  // Imperial
            ituTextSetString(Unit_Text4, "mi");
        }

    }
}

void set_RidingData_TripTime(ITUContainer* rd_container, uint32_t time_minute, uint8_t assist_level, uint8_t lang, uint8_t field_num, uint8_t f_idx){

    if (rd_container != NULL) {

        if (field_num == 4) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 175;
            }
            if (f_idx == 3) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 175;
            }
            set_RidingData_TripTime_LV3(rd_container, time_minute, assist_level, lang);
        }

        if (field_num == 3) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 57;
                set_RidingData_TripTime_LV2(rd_container, time_minute, assist_level, lang);
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 198;
                set_RidingData_TripTime_LV3(rd_container, time_minute, assist_level, lang);
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 198;
                set_RidingData_TripTime_LV3(rd_container, time_minute, assist_level, lang);
            }
        }

        if (field_num == 2) {

            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 39;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 171;
            }

            set_RidingData_TripTime_LV2(rd_container, time_minute, assist_level, lang);
        }

        if (field_num == 1) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 0;
                set_RidingData_TripTime_LV1(rd_container, time_minute, assist_level, lang);
            }
        }

    }

}

void set_RidingData_TripTime_LV1(ITUContainer* rd_container, uint32_t time_minute, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t hourPart   = time_minute / 60;
    uint16_t minutePart = time_minute % 60;

    uint8_t tripTime_str[16];

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 310;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 25);
        ituTextSetFontSize(&Title_ScrollText1->text, 25);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("TRIP TIME", lang));

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 56;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 56;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 ========================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        if (time_minute >= 600000) {
            ituTextSetFontSize(MainValue_Text2, 50);
        } else if (time_minute >= 60000) {
            ituTextSetFontSize(MainValue_Text2, 58);
        } else if (time_minute >= 6000) {
            ituTextSetFontSize(MainValue_Text2, 65);
        } else {
            ituTextSetFontSize(MainValue_Text2, 75);
        }

        sprintf(tripTime_str, "%02d:%02d", hourPart, minutePart);
        ituTextSetString_SemiBold(MainValue_Text2, tripTime_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(tripTime_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 ========================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =======================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
        Unit_Text4->widget.rect.y = 216;
        ituTextSetString(Unit_Text4, "hours/minute");

    }
}

void set_RidingData_TripTime_LV2(ITUContainer* rd_container, uint32_t time_minute, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t hourPart   = time_minute / 60;
    uint16_t minutePart = time_minute % 60;

    uint8_t tripTime_str[16];

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 140;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 18);
        ituTextSetFontSize(&Title_ScrollText1->text, 18);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("TRIP TIME", lang));

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 0;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        Title_Text1->letterSpacing            = 3; // LV2
        Title_ScrollText1->text.letterSpacing = 3; // LV2

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 ========================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        if (time_minute >= 600000) {
            ituTextSetFontSize(MainValue_Text2, 50);
        } else if (time_minute >= 60000) {
            ituTextSetFontSize(MainValue_Text2, 58);
        } else if (time_minute >= 6000) {
            ituTextSetFontSize(MainValue_Text2, 65);
        } else {
            ituTextSetFontSize(MainValue_Text2, 75);
        }

        sprintf(tripTime_str, "%02d:%02d", hourPart, minutePart);
        ituTextSetString_SemiBold(MainValue_Text2, tripTime_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(tripTime_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 ========================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =======================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
        ituTextSetFontSize(Unit_Text4, 17);

        Unit_Text4->widget.rect.y = 102;
        ituTextSetString(Unit_Text4, "hours/minute");

    }
}

void set_RidingData_TripTime_LV3(ITUContainer* rd_container, uint32_t time_minute, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t hourPart   = time_minute / 60;
    uint16_t minutePart = time_minute % 60;

    uint8_t tripTime_str[16];

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.width  = 120;
        rd_container->widget.rect.height = 96;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 16);
        ituTextSetFontSize(&Title_ScrollText1->text, 16);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("TRIP TIME", lang));

        Title_Text1->widget.rect.width = 113;
        Title_Text1->widget.rect.x     = 3;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 113;
        Title_ScrollText1->text.widget.rect.x     = 3;
        Title_ScrollText1->text.widget.rect.y     = 0;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        Title_Text1->letterSpacing            = 1; // LV3
        Title_ScrollText1->text.letterSpacing = 1; // LV3

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 ========================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        if (time_minute >= 600000) {
            ituTextSetFontSize(MainValue_Text2, 25);
        } else if (time_minute >= 60000) {
            ituTextSetFontSize(MainValue_Text2, 28);
        } else if (time_minute >= 6000) {
            ituTextSetFontSize(MainValue_Text2, 33);
        } else {
            ituTextSetFontSize(MainValue_Text2, 38);
        }

        sprintf(tripTime_str, "%02d:%02d", hourPart, minutePart);
        ituTextSetString_SemiBold(MainValue_Text2, tripTime_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(tripTime_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 20) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 ========================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =======================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
        ituTextSetFontSize(Unit_Text4, 16);
        Unit_Text4->widget.rect.width = 113;
        Unit_Text4->widget.rect.x = 3;
        Unit_Text4->widget.rect.y = 70;

        ituTextSetString(Unit_Text4, "hours/minute");

    }
}

void set_RidingData_Cadence(ITUContainer* rd_container, uint16_t cadence, uint8_t assist_level, uint8_t lang, uint8_t field_num, uint8_t f_idx){

    if (rd_container != NULL) {

        if (field_num == 4) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 175;
            }
            if (f_idx == 3) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 175;
            }
            set_RidingData_Cadence_LV3(rd_container, cadence, assist_level, lang);
        }

        if (field_num == 3) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 57;
                set_RidingData_Cadence_LV2(rd_container, cadence, assist_level, lang);
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 198;
                set_RidingData_Cadence_LV3(rd_container, cadence, assist_level, lang);
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 198;
                set_RidingData_Cadence_LV3(rd_container, cadence, assist_level, lang);
            }
        }

        if (field_num == 2) {

            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 39;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 171;
            }

            set_RidingData_Cadence_LV2(rd_container, cadence, assist_level, lang);
        }

        if (field_num == 1) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 0;
                set_RidingData_Cadence_LV1(rd_container, cadence, assist_level, lang);
            }
        }

    }

}

void set_RidingData_Cadence_LV1(ITUContainer* rd_container, uint16_t cadence, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart         = cadence;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 310;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 25);
        ituTextSetFontSize(&Title_ScrollText1->text, 25);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("CADENCE", lang));

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 56;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 56;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        sprintf(integerPart_str, "%d", cadence);

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 60);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 70);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 80);
        } else {
            ituTextSetFontSize(MainValue_Text2, 110);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
        Unit_Text4->widget.rect.y = 216;

        ituTextSetString(Unit_Text4, "rpm");

    }
}

void set_RidingData_Cadence_LV2(ITUContainer* rd_container, uint16_t cadence, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart         = cadence;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 140;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 18);
        ituTextSetFontSize(&Title_ScrollText1->text, 18);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("CADENCE", lang));

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 0;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        Title_Text1->letterSpacing            = 3; // LV2
        Title_ScrollText1->text.letterSpacing = 3; // LV2

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        sprintf(integerPart_str, "%d", cadence);

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 60);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 65);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 80);
        } else {
            ituTextSetFontSize(MainValue_Text2, 90);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
       ituTextSetFontSize(Unit_Text4, 17);

        Unit_Text4->widget.rect.y = 102;

        ituTextSetString(Unit_Text4, "rpm");

    }
}

void set_RidingData_Cadence_LV3(ITUContainer* rd_container, uint16_t cadence, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart         = cadence;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.width  = 120;
        rd_container->widget.rect.height = 96;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 16);
        ituTextSetFontSize(&Title_ScrollText1->text, 16);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("CADENCE", lang));

        Title_Text1->widget.rect.width = 113;
        Title_Text1->widget.rect.x     = 3;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 113;
        Title_ScrollText1->text.widget.rect.x     = 3;
        Title_ScrollText1->text.widget.rect.y     = 0;

        Title_Text1->letterSpacing            = 1; // LV3
        Title_ScrollText1->text.letterSpacing = 1; // LV3

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        sprintf(integerPart_str, "%d", cadence);

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 30);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 32);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 40);
        } else {
            ituTextSetFontSize(MainValue_Text2, 50);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 20) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
        ituTextSetFontSize(Unit_Text4, 16);
        Unit_Text4->widget.rect.width = 113;
        Unit_Text4->widget.rect.x = 3;
        Unit_Text4->widget.rect.y = 70;

        ituTextSetString(Unit_Text4, "rpm");

    }
}

void set_RidingData_ODO(ITUContainer* rd_container, uint32_t dist_km, uint8_t sys_unit, uint8_t assist_level, uint8_t lang, uint8_t field_num, uint8_t f_idx){

    if (rd_container != NULL) {

        if (field_num == 4) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 175;
            }
            if (f_idx == 3) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 175;
            }
            set_RidingData_ODO_LV3(rd_container, dist_km, sys_unit, assist_level, lang);
        }

        if (field_num == 3) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 57;
                set_RidingData_ODO_LV2(rd_container, dist_km, sys_unit, assist_level, lang);
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 198;
                set_RidingData_ODO_LV3(rd_container, dist_km, sys_unit, assist_level, lang);
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 198;
                set_RidingData_ODO_LV3(rd_container, dist_km, sys_unit, assist_level, lang);
            }
        }

        if (field_num == 2) {

            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 39;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 171;
            }

            set_RidingData_ODO_LV2(rd_container, dist_km, sys_unit, assist_level, lang);
        }

        if (field_num == 1) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 0;
                set_RidingData_ODO_LV1(rd_container, dist_km, sys_unit, assist_level, lang);
            }
        }

    }

}

void set_RidingData_ODO_LV1(ITUContainer* rd_container, uint32_t dist_km, uint8_t sys_unit, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint32_t integerPart         = dist_km;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 310;

        if (sys_unit == 0) {        // 公制 顯示公里 km
            sprintf(integerPart_str, "%d", dist_km);
        } else if (sys_unit == 1) { //英制  顯示英里 mi
            uint32_t dist_mi;

            dist_mi = (dist_km * 6214) / 10000;
            sprintf(integerPart_str, "%d", dist_mi);
        }

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 25);
        ituTextSetFontSize(&Title_ScrollText1->text, 25);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("ODO ", lang));

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 56;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 56;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 60);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 70);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 80);
        } else {
            ituTextSetFontSize(MainValue_Text2, 110);
        }

        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
        Unit_Text4->widget.rect.y = 216;

        if (sys_unit == 0) {         // Metric
            ituTextSetString(Unit_Text4, "km");
        } else if (sys_unit == 1) {  // Imperial
            ituTextSetString(Unit_Text4, "mi");
        }

    }
}

void set_RidingData_ODO_LV2(ITUContainer* rd_container, uint32_t dist_km, uint8_t sys_unit, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint32_t integerPart         = dist_km;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 140;

        if (sys_unit == 0) {        // 公制 顯示公里 km
            sprintf(integerPart_str, "%d", dist_km);
        } else if (sys_unit == 1) { //英制  顯示英里 mi
            uint32_t dist_mi;

            dist_mi = (dist_km * 6214) / 10000;
            sprintf(integerPart_str, "%d", dist_mi);
        }

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 18);
        ituTextSetFontSize(&Title_ScrollText1->text, 18);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("ODO ", lang));

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 0;

        Title_Text1->letterSpacing            = 3; // LV2
        Title_ScrollText1->text.letterSpacing = 3; // LV2

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 60);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 65);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 80);
        } else {
            ituTextSetFontSize(MainValue_Text2, 90);
        }

        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
        ituTextSetFontSize(Unit_Text4, 17);

        Unit_Text4->widget.rect.y = 102;

        if (sys_unit == 0) {         // Metric
            ituTextSetString(Unit_Text4, "km");
        } else if (sys_unit == 1) {  // Imperial
            ituTextSetString(Unit_Text4, "mi");
        }

    }
}

void set_RidingData_ODO_LV3(ITUContainer* rd_container, uint32_t dist_km, uint8_t sys_unit, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint32_t integerPart         = dist_km;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.width  = 120;
        rd_container->widget.rect.height = 96;

        if (sys_unit == 0) {        // 公制 顯示公里 km
            sprintf(integerPart_str, "%d", dist_km);
        } else if (sys_unit == 1) { //英制  顯示英里 mi
            uint32_t dist_mi;

            dist_mi = (dist_km * 6214) / 10000;
            sprintf(integerPart_str, "%d", dist_mi);
        }

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 16);
        ituTextSetFontSize(&Title_ScrollText1->text, 16);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("ODO ", lang));

        Title_Text1->widget.rect.width = 113;
        Title_Text1->widget.rect.x     = 3;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 113;
        Title_ScrollText1->text.widget.rect.x     = 3;
        Title_ScrollText1->text.widget.rect.y     = 0;

        Title_Text1->letterSpacing            = 1; // LV3
        Title_ScrollText1->text.letterSpacing = 1; // LV3

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 30);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 32);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 40);
        } else {
            ituTextSetFontSize(MainValue_Text2, 50);
        }

        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 20) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
        ituTextSetFontSize(Unit_Text4, 16);
        Unit_Text4->widget.rect.width = 113;
        Unit_Text4->widget.rect.x = 3;
        Unit_Text4->widget.rect.y = 70;

        if (sys_unit == 0) {         // Metric
            ituTextSetString(Unit_Text4, "km");
        } else if (sys_unit == 1) {  // Imperial
            ituTextSetString(Unit_Text4, "mi");
        }

    }
}

// xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx new xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
void set_RidingData_Time(ITUContainer* rd_container, uint32_t time_minute, uint8_t assist_level, uint8_t lang, uint8_t field_num, uint8_t f_idx){

    if (rd_container != NULL) {

        if (field_num == 4) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 175;
            }
            if (f_idx == 3) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 175;
            }
            set_RidingData_Time_LV3(rd_container, time_minute, assist_level, lang);
        }

        if (field_num == 3) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 57;
                set_RidingData_Time_LV2(rd_container, time_minute, assist_level, lang);
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 198;
                set_RidingData_Time_LV3(rd_container, time_minute, assist_level, lang);
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 198;
                set_RidingData_Time_LV3(rd_container, time_minute, assist_level, lang);
            }
        }

        if (field_num == 2) {

            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 39;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 171;
            }

            set_RidingData_Time_LV2(rd_container, time_minute, assist_level, lang);
        }

        if (field_num == 1) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 0;
                set_RidingData_Time_LV1(rd_container, time_minute, assist_level, lang);
            }
        }

    }

}

void set_RidingData_Time_LV1(ITUContainer* rd_container, uint32_t time_minute, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t hourPart   = time_minute / 60;
    uint16_t minutePart = time_minute % 60;

    uint8_t tripTime_str[16];

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 310;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 25);
        ituTextSetFontSize(&Title_ScrollText1->text, 25);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("TIME", lang));

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 56;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 56;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 ========================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        if (time_minute >= 600000) {
            ituTextSetFontSize(MainValue_Text2, 50);
        } else if (time_minute >= 60000) {
            ituTextSetFontSize(MainValue_Text2, 58);
        } else if (time_minute >= 6000) {
            ituTextSetFontSize(MainValue_Text2, 65);
        } else {
            ituTextSetFontSize(MainValue_Text2, 75);
        }

        sprintf(tripTime_str, "%02d:%02d", hourPart, minutePart);
        ituTextSetString_SemiBold(MainValue_Text2, tripTime_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(tripTime_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 ========================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =======================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
        Unit_Text4->widget.rect.y = 216;
        ituTextSetString(Unit_Text4, "hours/minute");

    }
}

void set_RidingData_Time_LV2(ITUContainer* rd_container, uint32_t time_minute, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t hourPart   = time_minute / 60;
    uint16_t minutePart = time_minute % 60;

    uint8_t tripTime_str[16];

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 140;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 18);
        ituTextSetFontSize(&Title_ScrollText1->text, 18);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("TIME", lang));

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 0;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        Title_Text1->letterSpacing            = 3; // LV2
        Title_ScrollText1->text.letterSpacing = 3; // LV2

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 ========================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        if (time_minute >= 600000) {
            ituTextSetFontSize(MainValue_Text2, 50);
        } else if (time_minute >= 60000) {
            ituTextSetFontSize(MainValue_Text2, 58);
        } else if (time_minute >= 6000) {
            ituTextSetFontSize(MainValue_Text2, 65);
        } else {
            ituTextSetFontSize(MainValue_Text2, 75);
        }

        sprintf(tripTime_str, "%02d:%02d", hourPart, minutePart);
        ituTextSetString_SemiBold(MainValue_Text2, tripTime_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(tripTime_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 ========================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =======================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
        ituTextSetFontSize(Unit_Text4, 17);

        Unit_Text4->widget.rect.y = 102;
        ituTextSetString(Unit_Text4, "hours/minute");

    }
}

void set_RidingData_Time_LV3(ITUContainer* rd_container, uint32_t time_minute, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t hourPart   = time_minute / 60;
    uint16_t minutePart = time_minute % 60;

    uint8_t tripTime_str[16];

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.width  = 120;
        rd_container->widget.rect.height = 96;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 16);
        ituTextSetFontSize(&Title_ScrollText1->text, 16);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("TIME", lang));

        Title_Text1->widget.rect.width = 113;
        Title_Text1->widget.rect.x     = 3;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 113;
        Title_ScrollText1->text.widget.rect.x     = 3;
        Title_ScrollText1->text.widget.rect.y     = 0;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        Title_Text1->letterSpacing            = 1; // LV3
        Title_ScrollText1->text.letterSpacing = 1; // LV3

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 ========================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        if (time_minute >= 600000) {
            ituTextSetFontSize(MainValue_Text2, 25);
        } else if (time_minute >= 60000) {
            ituTextSetFontSize(MainValue_Text2, 28);
        } else if (time_minute >= 6000) {
            ituTextSetFontSize(MainValue_Text2, 33);
        } else {
            ituTextSetFontSize(MainValue_Text2, 38);
        }

        sprintf(tripTime_str, "%02d:%02d", hourPart, minutePart);
        ituTextSetString_SemiBold(MainValue_Text2, tripTime_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(tripTime_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 20) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 ========================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =======================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
        ituTextSetFontSize(Unit_Text4, 16);
        Unit_Text4->widget.rect.width = 113;
        Unit_Text4->widget.rect.x = 3;
        Unit_Text4->widget.rect.y = 70;

        ituTextSetString(Unit_Text4, "hours/minute");

    }
}

void set_RidingData_Calories(ITUContainer* rd_container, uint32_t kcal, uint8_t assist_level, uint8_t lang, uint8_t field_num, uint8_t f_idx){

    if (rd_container != NULL) {

        if (field_num == 4) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 175;
            }
            if (f_idx == 3) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 175;
            }
            set_RidingData_Calories_LV3(rd_container, kcal, assist_level, lang);
        }

        if (field_num == 3) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 57;
                set_RidingData_Calories_LV2(rd_container, kcal, assist_level, lang);
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 198;
                set_RidingData_Calories_LV3(rd_container, kcal, assist_level, lang);
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 198;
                set_RidingData_Calories_LV3(rd_container, kcal, assist_level, lang);
            }
        }

        if (field_num == 2) {

            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 39;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 171;
            }

            set_RidingData_Calories_LV2(rd_container, kcal, assist_level, lang);
        }

        if (field_num == 1) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 0;
                set_RidingData_Calories_LV1(rd_container, kcal, assist_level, lang);
            }
        }

    }

}

void set_RidingData_Calories_LV1(ITUContainer* rd_container, uint32_t kcal, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart         = kcal;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 310;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 25);
        ituTextSetFontSize(&Title_ScrollText1->text, 25);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("CALORIES", lang));

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 56;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 56;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        sprintf(integerPart_str, "%d", kcal);

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 60);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 70);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 80);
        } else {
            ituTextSetFontSize(MainValue_Text2, 110);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
        Unit_Text4->widget.rect.y = 216;

        ituTextSetString(Unit_Text4, "kcal");

    }
}

void set_RidingData_Calories_LV2(ITUContainer* rd_container, uint32_t kcal, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart         = kcal;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 140;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 18);
        ituTextSetFontSize(&Title_ScrollText1->text, 18);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("CALORIES", lang));

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 0;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        Title_Text1->letterSpacing            = 3; // LV2
        Title_ScrollText1->text.letterSpacing = 3; // LV2

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        sprintf(integerPart_str, "%d", kcal);

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 60);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 65);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 80);
        } else {
            ituTextSetFontSize(MainValue_Text2, 90);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
       ituTextSetFontSize(Unit_Text4, 17);

        Unit_Text4->widget.rect.y = 102;

        ituTextSetString(Unit_Text4, "kcal");

    }
}

void set_RidingData_Calories_LV3(ITUContainer* rd_container, uint32_t kcal, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart         = kcal;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.width  = 120;
        rd_container->widget.rect.height = 96;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 16);
        ituTextSetFontSize(&Title_ScrollText1->text, 16);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("CALORIES", lang));

        Title_Text1->widget.rect.width = 113;
        Title_Text1->widget.rect.x     = 3;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 113;
        Title_ScrollText1->text.widget.rect.x     = 3;
        Title_ScrollText1->text.widget.rect.y     = 0;

        Title_Text1->letterSpacing            = 1; // LV3
        Title_ScrollText1->text.letterSpacing = 1; // LV3

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        sprintf(integerPart_str, "%d", kcal);

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 30);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 32);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 40);
        } else {
            ituTextSetFontSize(MainValue_Text2, 50);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 20) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
        ituTextSetFontSize(Unit_Text4, 16);
        Unit_Text4->widget.rect.width = 113;
        Unit_Text4->widget.rect.x = 3;
        Unit_Text4->widget.rect.y = 70;

        ituTextSetString(Unit_Text4, "kcal");

    }
}

void set_RidingData_Elevation(ITUContainer* rd_container, uint32_t elevation_m, uint8_t sys_unit, uint8_t assist_level, uint8_t lang, uint8_t field_num, uint8_t f_idx){

    if (rd_container != NULL) {

        if (field_num == 4) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 175;
            }
            if (f_idx == 3) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 175;
            }
            set_RidingData_Elevation_LV3(rd_container, elevation_m, sys_unit, assist_level, lang);
        }

        if (field_num == 3) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 57;
                set_RidingData_Elevation_LV2(rd_container, elevation_m, sys_unit, assist_level, lang);
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 198;
                set_RidingData_Elevation_LV3(rd_container, elevation_m, sys_unit, assist_level, lang);
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 198;
                set_RidingData_Elevation_LV3(rd_container, elevation_m, sys_unit, assist_level, lang);
            }
        }

        if (field_num == 2) {

            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 39;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 171;
            }

            set_RidingData_Elevation_LV2(rd_container, elevation_m, sys_unit, assist_level, lang);
        }

        if (field_num == 1) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 0;
                set_RidingData_Elevation_LV1(rd_container, elevation_m, sys_unit, assist_level, lang);
            }
        }

    }

}

void set_RidingData_Elevation_LV1(ITUContainer* rd_container, uint32_t elevation_m, uint8_t sys_unit, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint32_t integerPart         = elevation_m;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 310;

        if (sys_unit == 0) {        // 公制 顯示公里 km
            sprintf(integerPart_str, "%d", elevation_m);
        } else if (sys_unit == 1) { //英制  顯示英里 mi
            uint32_t elevation_ft;

            elevation_ft = (elevation_m * 3048) / 10000;
            sprintf(integerPart_str, "%d", elevation_ft);
        }

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 25);
        ituTextSetFontSize(&Title_ScrollText1->text, 25);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("ELEVATION", lang));

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 56;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 56;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 60);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 70);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 80);
        } else {
            ituTextSetFontSize(MainValue_Text2, 110);
        }

        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
        Unit_Text4->widget.rect.y = 216;

        if (sys_unit == 0) {         // Metric
            ituTextSetString(Unit_Text4, "m");
        } else if (sys_unit == 1) {  // Imperial
            ituTextSetString(Unit_Text4, "ft");
        }

    }
}

void set_RidingData_Elevation_LV2(ITUContainer* rd_container, uint32_t elevation_m, uint8_t sys_unit, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint32_t integerPart         = elevation_m;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 140;

        if (sys_unit == 0) {        // 公制 顯示公里 km
            sprintf(integerPart_str, "%d", elevation_m);
        } else if (sys_unit == 1) { //英制  顯示英里 mi
            uint32_t elevation_ft;

            elevation_ft = (elevation_m * 3048) / 10000;
            sprintf(integerPart_str, "%d", elevation_ft);
        }

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 18);
        ituTextSetFontSize(&Title_ScrollText1->text, 18);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("ELEVATION", lang));

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 0;

        Title_Text1->letterSpacing            = 3; // LV2
        Title_ScrollText1->text.letterSpacing = 3; // LV2

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 60);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 65);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 80);
        } else {
            ituTextSetFontSize(MainValue_Text2, 90);
        }

        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
        ituTextSetFontSize(Unit_Text4, 17);

        Unit_Text4->widget.rect.y = 102;

        if (sys_unit == 0) {         // Metric
            ituTextSetString(Unit_Text4, "m");
        } else if (sys_unit == 1) {  // Imperial
            ituTextSetString(Unit_Text4, "ft");
        }

    }
}

void set_RidingData_Elevation_LV3(ITUContainer* rd_container, uint32_t elevation_m, uint8_t sys_unit, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint32_t integerPart         = elevation_m;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.width  = 120;
        rd_container->widget.rect.height = 96;

        if (sys_unit == 0) {        // 公制 顯示公里 km
            sprintf(integerPart_str, "%d", elevation_m);
        } else if (sys_unit == 1) { //英制  顯示英里 mi
            uint32_t elevation_ft;

            elevation_ft = (elevation_m * 3048) / 10000;
            sprintf(integerPart_str, "%d", elevation_ft);
        }

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 16);
        ituTextSetFontSize(&Title_ScrollText1->text, 16);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("ELEVATION", lang));

        Title_Text1->widget.rect.width = 113;
        Title_Text1->widget.rect.x     = 3;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 113;
        Title_ScrollText1->text.widget.rect.x     = 3;
        Title_ScrollText1->text.widget.rect.y     = 0;

        Title_Text1->letterSpacing            = 1; // LV3
        Title_ScrollText1->text.letterSpacing = 1; // LV3

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 30);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 32);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 40);
        } else {
            ituTextSetFontSize(MainValue_Text2, 50);
        }

        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 20) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
        ituTextSetFontSize(Unit_Text4, 16);
        Unit_Text4->widget.rect.width = 113;
        Unit_Text4->widget.rect.x = 3;
        Unit_Text4->widget.rect.y = 70;

        if (sys_unit == 0) {         // Metric
            ituTextSetString(Unit_Text4, "m");
        } else if (sys_unit == 1) {  // Imperial
            ituTextSetString(Unit_Text4, "ft");
        }

    }
}

void set_RidingData_Phonebattery(ITUContainer* rd_container, uint16_t batteryLevel, uint8_t assist_level, uint8_t lang, uint8_t field_num, uint8_t f_idx){

    if (rd_container != NULL) {

        if (field_num == 4) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 175;
            }
            if (f_idx == 3) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 175;
            }
            set_RidingData_Phonebattery_LV3(rd_container, batteryLevel, assist_level, lang);
        }

        if (field_num == 3) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 57;
                set_RidingData_Phonebattery_LV2(rd_container, batteryLevel, assist_level, lang);
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 198;
                set_RidingData_Phonebattery_LV3(rd_container, batteryLevel, assist_level, lang);
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 198;
                set_RidingData_Phonebattery_LV3(rd_container, batteryLevel, assist_level, lang);
            }
        }

        if (field_num == 2) {

            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 39;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 171;
            }

            set_RidingData_Phonebattery_LV2(rd_container, batteryLevel, assist_level, lang);
        }

        if (field_num == 1) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 0;
                set_RidingData_Phonebattery_LV1(rd_container, batteryLevel, assist_level, lang);
            }
        }

    }

}

void set_RidingData_Phonebattery_LV1(ITUContainer* rd_container, uint16_t batteryLevel, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart         = batteryLevel;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 310;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 25);
        ituTextSetFontSize(&Title_ScrollText1->text, 25);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("PHONE BATTERY", lang));

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 56;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 56;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        sprintf(integerPart_str, "%d", batteryLevel);

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 60);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 70);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 80);
        } else {
            ituTextSetFontSize(MainValue_Text2, 110);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
        Unit_Text4->widget.rect.y = 216;

        ituTextSetString(Unit_Text4, "%");

    }
}

void set_RidingData_Phonebattery_LV2(ITUContainer* rd_container, uint16_t batteryLevel, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart         = batteryLevel;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 140;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 18);
        ituTextSetFontSize(&Title_ScrollText1->text, 18);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("PHONE BATTERY", lang));

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 0;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        Title_Text1->letterSpacing            = 3; // LV2
        Title_ScrollText1->text.letterSpacing = 3; // LV2

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        sprintf(integerPart_str, "%d", batteryLevel);

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 60);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 65);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 80);
        } else {
            ituTextSetFontSize(MainValue_Text2, 90);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
       ituTextSetFontSize(Unit_Text4, 17);

        Unit_Text4->widget.rect.y = 102;

        ituTextSetString(Unit_Text4, "%");

    }
}

void set_RidingData_Phonebattery_LV3(ITUContainer* rd_container, uint16_t batteryLevel, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart         = batteryLevel;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.width  = 120;
        rd_container->widget.rect.height = 96;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 16);
        ituTextSetFontSize(&Title_ScrollText1->text, 16);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("PHONE BATTERY", lang));

        Title_Text1->widget.rect.width = 113;
        Title_Text1->widget.rect.x     = 3;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 113;
        Title_ScrollText1->text.widget.rect.x     = 3;
        Title_ScrollText1->text.widget.rect.y     = 0;

        Title_Text1->letterSpacing            = 1; // LV3
        Title_ScrollText1->text.letterSpacing = 1; // LV3

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        sprintf(integerPart_str, "%d", batteryLevel);

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 30);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 32);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 40);
        } else {
            ituTextSetFontSize(MainValue_Text2, 50);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 20) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
        ituTextSetFontSize(Unit_Text4, 16);
        Unit_Text4->widget.rect.width = 113;
        Unit_Text4->widget.rect.x = 3;
        Unit_Text4->widget.rect.y = 70;

        ituTextSetString(Unit_Text4, "%");

    }
}

void set_RidingData_AvgSpeed(ITUContainer* rd_container, uint16_t spd_kph, uint8_t sys_unit, uint8_t assist_level, uint8_t lang, uint8_t field_num, uint8_t f_idx){

    if (rd_container != NULL) {

        if (field_num == 4) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 175;
            }
            if (f_idx == 3) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 175;
            }
            set_RidingData_AvgSpeed_LV3(rd_container, spd_kph, sys_unit, assist_level, lang);
        }

        if (field_num == 3) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 57;
                set_RidingData_AvgSpeed_LV2(rd_container, spd_kph, sys_unit, assist_level, lang);
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 198;
                set_RidingData_AvgSpeed_LV3(rd_container, spd_kph, sys_unit, assist_level, lang);
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 198;
                set_RidingData_AvgSpeed_LV3(rd_container, spd_kph, sys_unit, assist_level, lang);
            }
        }

        if (field_num == 2) {

            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 39;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 171;
            }

            set_RidingData_AvgSpeed_LV2(rd_container, spd_kph, sys_unit, assist_level, lang);
        }

        if (field_num == 1) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 0;
                set_RidingData_AvgSpeed_LV1(rd_container, spd_kph, sys_unit, assist_level, lang);
            }
        }

    }

}

void set_RidingData_AvgSpeed_LV1(ITUContainer* rd_container, uint16_t spd_kph, uint8_t sys_unit, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart = 0;
    uint8_t  decimalPart = 0;

    uint8_t integerPart_str[5];
    uint8_t decimalPart_str[5];

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 310;  //295 ------------------------------------

        if (sys_unit == 0) {         // Metric
            integerPart = spd_kph / 10;
            decimalPart = spd_kph % 10;
        } else if (sys_unit == 1) {  // Imperial
            uint16_t spd_mph = 0;
            spd_mph = (spd_kph * 6214) / 10000;
            integerPart = spd_mph / 10;
            decimalPart = spd_mph % 10;
        }

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 25);
        ituTextSetFontSize(&Title_ScrollText1->text, 25);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("AVG SPEED", lang));  // LANG_DE  lang

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 56;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 56;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 ===============================================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 65);
        } else if (integerPart >= 100) {
            ituTextSetFontSize(MainValue_Text2, 80);
        } else {
            ituTextSetFontSize(MainValue_Text2, 110);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 5;
        MainValue_Text2->widget.rect.height = h_chk + 10; //h_chk ------------------------------------

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 5;
        // ================= 主數據 ======================================

        // ================= 小數點 =======================
        Dot_Text5->layout = ITU_LAYOUT_CENTER;

        ituTextSetFontSize(Dot_Text5, 60);
        ituTextSetString(Dot_Text5, ".");

        // 計算字串渲染後的長度
        ituFtGetTextDimension(".", &w_chk, &h_chk);
        Dot_Text5->widget.rect.width  = w_chk;
        Dot_Text5->widget.rect.height = h_chk + 10; //h_chk


        if (integerPart >= 1000) {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 4;
        } else if (integerPart >= 100) {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 20;
        } else {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 51;
        }

        Dot_Text5->widget.rect.x = pos_x;
        pos_x += w_chk;

        ituWidgetSetVisible(Dot_Text5, true);
        // ================= 小數點 =======================

        // ================= 副數據 =======================
        SubValue_Text3->layout = ITU_LAYOUT_CENTER;

        ituTextSetFontSize(SubValue_Text3, 60);
        sprintf(decimalPart_str, "%d", decimalPart);
        ituTextSetString(SubValue_Text3, decimalPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(decimalPart_str, &w_chk, &h_chk);
        SubValue_Text3->widget.rect.width  = w_chk + 4;
        SubValue_Text3->widget.rect.height = h_chk + 10; //h_chk ------------------------------------


        if (integerPart >= 1000) {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 4;
        } else if (integerPart >= 100) {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 20;
        } else {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 51;
        }

        SubValue_Text3->widget.rect.x = pos_x;
        ituWidgetSetVisible(SubValue_Text3, true);

        pos_x += w_chk + 4;

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;
        SubValue_Text3->widget.rect.x  += offset_x;
        Dot_Text5->widget.rect.x       += offset_x;



        // ================= 單位 =======================
        Unit_Text4->widget.rect.y = 216;

        if (sys_unit == 0) {         // Metric
            ituTextSetString(Unit_Text4, "km/h");
        } else if (sys_unit == 1) {  // Imperial
            ituTextSetString(Unit_Text4, "mph");
        }
    }

}

void set_RidingData_AvgSpeed_LV2(ITUContainer* rd_container ,uint16_t spd_kph, uint8_t sys_unit, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart = 0;
    uint8_t  decimalPart = 0;

    uint8_t integerPart_str[5];
    uint8_t decimalPart_str[5];

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 140;

        if (sys_unit == 0) {         // Metric

            integerPart = spd_kph / 10;
            decimalPart = spd_kph % 10;
        } else if (sys_unit == 1) {  // Imperial
            uint16_t spd_mph = 0;

            spd_mph = (spd_kph * 6214) / 10000;
            integerPart = spd_mph / 10;
            decimalPart = spd_mph % 10;
        }

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 18);
        ituTextSetFontSize(&Title_ScrollText1->text, 18);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("AVG SPEED", lang));  // LANG_DE  lang

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 0;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        Title_Text1->letterSpacing            = 3; // LV2
        Title_ScrollText1->text.letterSpacing = 3; // LV2

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }

            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 ===============================================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 65);
        } else if (integerPart >= 100) {
            ituTextSetFontSize(MainValue_Text2, 80);
        } else {
            ituTextSetFontSize(MainValue_Text2, 90);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 5;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 5;
        // ================= 主數據 ======================================

        // ================= 小數點 =======================
        Dot_Text5->layout = ITU_LAYOUT_CENTER;

        ituTextSetFontSize(Dot_Text5, 60);
        ituTextSetString(Dot_Text5, ".");

        // 計算字串渲染後的長度
        ituFtGetTextDimension(".", &w_chk, &h_chk);
        Dot_Text5->widget.rect.width  = w_chk;
        Dot_Text5->widget.rect.height = h_chk + 10;


        if (integerPart >= 1000) {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 4;
        } else if (integerPart >= 100) {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 20;
        } else {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 30;
        }

        Dot_Text5->widget.rect.x = pos_x;
        pos_x += w_chk;

        ituWidgetSetVisible(Dot_Text5, true);
        // ================= 小數點 =======================

        // ================= 副數據 =======================
        SubValue_Text3->layout = ITU_LAYOUT_CENTER;

        ituTextSetFontSize(SubValue_Text3, 60);
        sprintf(decimalPart_str, "%d", decimalPart);
        ituTextSetString(SubValue_Text3, decimalPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(decimalPart_str, &w_chk, &h_chk);
        SubValue_Text3->widget.rect.width  = w_chk + 4;
        SubValue_Text3->widget.rect.height = h_chk;


        if (integerPart >= 1000) {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 4;
        } else if (integerPart >= 100) {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 20;
        } else {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 30;
        }

        SubValue_Text3->widget.rect.x = pos_x;
        ituWidgetSetVisible(SubValue_Text3, true);

        pos_x += w_chk + 4;

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;
        SubValue_Text3->widget.rect.x  += offset_x;
        Dot_Text5->widget.rect.x       += offset_x;

        // ================= 單位 =======================
        ituTextSetFontSize(Unit_Text4, 17);

        Unit_Text4->widget.rect.y = 102;

        if (sys_unit == 0) {         // Metric
            ituTextSetString(Unit_Text4, "km/h");
        } else if (sys_unit == 1) {  // Imperial
            ituTextSetString(Unit_Text4, "mph");
        }
    }

}

void set_RidingData_AvgSpeed_LV3(ITUContainer* rd_container ,uint16_t spd_kph, uint8_t sys_unit, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart = 0;
    uint8_t  decimalPart = 0;

    uint8_t integerPart_str[5];
    uint8_t decimalPart_str[5];

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.width  = 120;
        rd_container->widget.rect.height = 96;

        if (sys_unit == 0) {         // Metric

            integerPart = spd_kph / 10;
            decimalPart = spd_kph % 10;
        } else if (sys_unit == 1) {  // Imperial
            uint16_t spd_mph = 0;

            spd_mph = (spd_kph * 6214) / 10000;
            integerPart = spd_mph / 10;
            decimalPart = spd_mph % 10;
        }

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 16);
        ituTextSetFontSize(&Title_ScrollText1->text, 16);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("AVG SPEED", lang));  // LANG_DE  lang

        Title_Text1->widget.rect.width = 113;
        Title_Text1->widget.rect.x     = 3;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 113;
        Title_ScrollText1->text.widget.rect.x     = 3;
        Title_ScrollText1->text.widget.rect.y     = 0;

        Title_Text1->letterSpacing            = 1; // LV3
        Title_ScrollText1->text.letterSpacing = 1; // LV3

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }

            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 ===============================================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 32);
        } else if (integerPart >= 100) {
            ituTextSetFontSize(MainValue_Text2, 40);
        } else {
            ituTextSetFontSize(MainValue_Text2, 50);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 5;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 20) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 5;
        // ================= 主數據 ======================================

        // ================= 小數點 =======================
        Dot_Text5->layout = ITU_LAYOUT_CENTER;

        ituTextSetFontSize(Dot_Text5, 30);
        ituTextSetString(Dot_Text5, ".");

        // 計算字串渲染後的長度
        ituFtGetTextDimension(".", &w_chk, &h_chk);
        Dot_Text5->widget.rect.width  = w_chk;
        Dot_Text5->widget.rect.height = h_chk + 10;

        if (integerPart >= 1000) {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 2;
        } else if (integerPart >= 100) {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 10;
        } else {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 20;
        }

        Dot_Text5->widget.rect.x = pos_x;
        pos_x += w_chk;

        ituWidgetSetVisible(Dot_Text5, true);
        // ================= 小數點 =======================

        // ================= 副數據 =======================
        SubValue_Text3->layout = ITU_LAYOUT_CENTER;

        ituTextSetFontSize(SubValue_Text3, 30);
        sprintf(decimalPart_str, "%d", decimalPart);
        ituTextSetString(SubValue_Text3, decimalPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(decimalPart_str, &w_chk, &h_chk);
        SubValue_Text3->widget.rect.width  = w_chk + 4;
        SubValue_Text3->widget.rect.height = h_chk + 10;


        if (integerPart >= 1000) {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 2;
        } else if (integerPart >= 100) {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 10;
        } else {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 20;
        }

        SubValue_Text3->widget.rect.x = pos_x;
        ituWidgetSetVisible(SubValue_Text3, true);

        pos_x += w_chk + 4;

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;
        SubValue_Text3->widget.rect.x  += offset_x;
        Dot_Text5->widget.rect.x       += offset_x;

        // ================= 單位 =======================
        ituTextSetFontSize(Unit_Text4, 16);
        Unit_Text4->widget.rect.width = 113;
        Unit_Text4->widget.rect.x = 3;
        Unit_Text4->widget.rect.y = 70;

        if (sys_unit == 0) {         // Metric
            ituTextSetString(Unit_Text4, "km/h");
        } else if (sys_unit == 1) {  // Imperial
            ituTextSetString(Unit_Text4, "mph");
        }
    }

}

void set_RidingData_AvgCadence(ITUContainer* rd_container, uint16_t cadence, uint8_t assist_level, uint8_t lang, uint8_t field_num, uint8_t f_idx){

    if (rd_container != NULL) {

        if (field_num == 4) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 175;
            }
            if (f_idx == 3) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 175;
            }
            set_RidingData_AvgCadence_LV3(rd_container, cadence, assist_level, lang);
        }

        if (field_num == 3) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 57;
                set_RidingData_AvgCadence_LV2(rd_container, cadence, assist_level, lang);
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 198;
                set_RidingData_AvgCadence_LV3(rd_container, cadence, assist_level, lang);
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 198;
                set_RidingData_AvgCadence_LV3(rd_container, cadence, assist_level, lang);
            }
        }

        if (field_num == 2) {

            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 39;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 171;
            }

            set_RidingData_AvgCadence_LV2(rd_container, cadence, assist_level, lang);
        }

        if (field_num == 1) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 0;
                set_RidingData_AvgCadence_LV1(rd_container, cadence, assist_level, lang);
            }
        }

    }

}

void set_RidingData_AvgCadence_LV1(ITUContainer* rd_container, uint16_t cadence, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart         = cadence;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 310;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 25);
        ituTextSetFontSize(&Title_ScrollText1->text, 25);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("AVG CADENCE", lang));

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 56;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 56;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        sprintf(integerPart_str, "%d", cadence);

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 60);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 70);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 80);
        } else {
            ituTextSetFontSize(MainValue_Text2, 110);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
        Unit_Text4->widget.rect.y = 216;

        ituTextSetString(Unit_Text4, "rpm");

    }
}

void set_RidingData_AvgCadence_LV2(ITUContainer* rd_container, uint16_t cadence, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart         = cadence;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 140;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 18);
        ituTextSetFontSize(&Title_ScrollText1->text, 18);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("AVG CADENCE", lang));

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 0;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        Title_Text1->letterSpacing            = 3; // LV2
        Title_ScrollText1->text.letterSpacing = 3; // LV2

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        sprintf(integerPart_str, "%d", cadence);

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 60);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 65);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 80);
        } else {
            ituTextSetFontSize(MainValue_Text2, 90);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
       ituTextSetFontSize(Unit_Text4, 17);

        Unit_Text4->widget.rect.y = 102;

        ituTextSetString(Unit_Text4, "rpm");

    }
}

void set_RidingData_AvgCadence_LV3(ITUContainer* rd_container, uint16_t cadence, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart         = cadence;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.width  = 120;
        rd_container->widget.rect.height = 96;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 16);
        ituTextSetFontSize(&Title_ScrollText1->text, 16);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("AVG CADENCE", lang));

        Title_Text1->widget.rect.width = 113;
        Title_Text1->widget.rect.x     = 3;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 113;
        Title_ScrollText1->text.widget.rect.x     = 3;
        Title_ScrollText1->text.widget.rect.y     = 0;

        Title_Text1->letterSpacing            = 1; // LV3
        Title_ScrollText1->text.letterSpacing = 1; // LV3

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        sprintf(integerPart_str, "%d", cadence);

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 30);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 32);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 40);
        } else {
            ituTextSetFontSize(MainValue_Text2, 50);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 20) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
        ituTextSetFontSize(Unit_Text4, 16);
        Unit_Text4->widget.rect.width = 113;
        Unit_Text4->widget.rect.x = 3;
        Unit_Text4->widget.rect.y = 70;

        ituTextSetString(Unit_Text4, "rpm");

    }
}

void set_RidingData_Power(ITUContainer* rd_container, uint16_t power, uint8_t assist_level, uint8_t lang, uint8_t field_num, uint8_t f_idx){

    if (rd_container != NULL) {

        if (field_num == 4) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 175;
            }
            if (f_idx == 3) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 175;
            }
            set_RidingData_Power_LV3(rd_container, power, assist_level, lang);
        }

        if (field_num == 3) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 57;
                set_RidingData_Power_LV2(rd_container, power, assist_level, lang);
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 198;
                set_RidingData_Power_LV3(rd_container, power, assist_level, lang);
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 198;
                set_RidingData_Power_LV3(rd_container, power, assist_level, lang);
            }
        }

        if (field_num == 2) {

            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 39;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 171;
            }

            set_RidingData_Power_LV2(rd_container, power, assist_level, lang);
        }

        if (field_num == 1) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 0;
                set_RidingData_Power_LV1(rd_container, power, assist_level, lang);
            }
        }

    }

}

void set_RidingData_Power_LV1(ITUContainer* rd_container, uint16_t power, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart         = power;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 310;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 25);
        ituTextSetFontSize(&Title_ScrollText1->text, 25);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("POWER", lang));

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 56;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 56;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        sprintf(integerPart_str, "%d", power);

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 60);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 70);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 80);
        } else {
            ituTextSetFontSize(MainValue_Text2, 110);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
        Unit_Text4->widget.rect.y = 216;

        ituTextSetString(Unit_Text4, "watt");

    }
}

void set_RidingData_Power_LV2(ITUContainer* rd_container, uint16_t power, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart         = power;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 140;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 18);
        ituTextSetFontSize(&Title_ScrollText1->text, 18);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("POWER", lang));

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 0;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        Title_Text1->letterSpacing            = 3; // LV2
        Title_ScrollText1->text.letterSpacing = 3; // LV2

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        sprintf(integerPart_str, "%d", power);

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 60);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 65);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 80);
        } else {
            ituTextSetFontSize(MainValue_Text2, 90);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
       ituTextSetFontSize(Unit_Text4, 17);

        Unit_Text4->widget.rect.y = 102;

        ituTextSetString(Unit_Text4, "watt");

    }
}

void set_RidingData_Power_LV3(ITUContainer* rd_container, uint16_t power, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart         = power;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.width  = 120;
        rd_container->widget.rect.height = 96;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 16);
        ituTextSetFontSize(&Title_ScrollText1->text, 16);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("POWER", lang));

        Title_Text1->widget.rect.width = 113;
        Title_Text1->widget.rect.x     = 3;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 113;
        Title_ScrollText1->text.widget.rect.x     = 3;
        Title_ScrollText1->text.widget.rect.y     = 0;

        Title_Text1->letterSpacing            = 1; // LV3
        Title_ScrollText1->text.letterSpacing = 1; // LV3

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        sprintf(integerPart_str, "%d", power);

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 30);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 32);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 40);
        } else {
            ituTextSetFontSize(MainValue_Text2, 50);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 20) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
        ituTextSetFontSize(Unit_Text4, 16);
        Unit_Text4->widget.rect.width = 113;
        Unit_Text4->widget.rect.x = 3;
        Unit_Text4->widget.rect.y = 70;

        ituTextSetString(Unit_Text4, "watt");

    }
}

void set_RidingData_AvgPower(ITUContainer* rd_container, uint16_t power, uint8_t assist_level, uint8_t lang, uint8_t field_num, uint8_t f_idx){

    if (rd_container != NULL) {

        if (field_num == 4) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 175;
            }
            if (f_idx == 3) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 175;
            }
            set_RidingData_AvgPower_LV3(rd_container, power, assist_level, lang);
        }

        if (field_num == 3) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 57;
                set_RidingData_AvgPower_LV2(rd_container, power, assist_level, lang);
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 198;
                set_RidingData_AvgPower_LV3(rd_container, power, assist_level, lang);
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 198;
                set_RidingData_AvgPower_LV3(rd_container, power, assist_level, lang);
            }
        }

        if (field_num == 2) {

            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 39;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 171;
            }

            set_RidingData_AvgPower_LV2(rd_container, power, assist_level, lang);
        }

        if (field_num == 1) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 0;
                set_RidingData_AvgPower_LV1(rd_container, power, assist_level, lang);
            }
        }

    }

}

void set_RidingData_AvgPower_LV1(ITUContainer* rd_container, uint16_t power, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart         = power;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 310;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 25);
        ituTextSetFontSize(&Title_ScrollText1->text, 25);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("AVG POWER", lang));

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 56;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 56;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        sprintf(integerPart_str, "%d", power);

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 60);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 70);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 80);
        } else {
            ituTextSetFontSize(MainValue_Text2, 110);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
        Unit_Text4->widget.rect.y = 216;

        ituTextSetString(Unit_Text4, "watt");

    }
}

void set_RidingData_AvgPower_LV2(ITUContainer* rd_container, uint16_t power, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart         = power;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 140;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 18);
        ituTextSetFontSize(&Title_ScrollText1->text, 18);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("AVG POWER", lang));

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 0;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        Title_Text1->letterSpacing            = 3; // LV2
        Title_ScrollText1->text.letterSpacing = 3; // LV2

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        sprintf(integerPart_str, "%d", power);

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 60);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 65);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 80);
        } else {
            ituTextSetFontSize(MainValue_Text2, 90);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
       ituTextSetFontSize(Unit_Text4, 17);

        Unit_Text4->widget.rect.y = 102;

        ituTextSetString(Unit_Text4, "watt");

    }
}

void set_RidingData_AvgPower_LV3(ITUContainer* rd_container, uint16_t power, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart         = power;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.width  = 120;
        rd_container->widget.rect.height = 96;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 16);
        ituTextSetFontSize(&Title_ScrollText1->text, 16);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("AVG POWER", lang));

        Title_Text1->widget.rect.width = 113;
        Title_Text1->widget.rect.x     = 3;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 113;
        Title_ScrollText1->text.widget.rect.x     = 3;
        Title_ScrollText1->text.widget.rect.y     = 0;

        Title_Text1->letterSpacing            = 1; // LV3
        Title_ScrollText1->text.letterSpacing = 1; // LV3

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        sprintf(integerPart_str, "%d", power);

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 30);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 32);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 40);
        } else {
            ituTextSetFontSize(MainValue_Text2, 50);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 20) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
        ituTextSetFontSize(Unit_Text4, 16);
        Unit_Text4->widget.rect.width = 113;
        Unit_Text4->widget.rect.x = 3;
        Unit_Text4->widget.rect.y = 70;

        ituTextSetString(Unit_Text4, "watt");

    }
}

void set_RidingData_Batterylevel(ITUContainer* rd_container, uint16_t batteryLevel, uint8_t assist_level, uint8_t lang, uint8_t field_num, uint8_t f_idx){

    if (rd_container != NULL) {

        if (field_num == 4) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 175;
            }
            if (f_idx == 3) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 175;
            }
            set_RidingData_Batterylevel_LV3(rd_container, batteryLevel, assist_level, lang);
        }

        if (field_num == 3) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 57;
                set_RidingData_Batterylevel_LV2(rd_container, batteryLevel, assist_level, lang);
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 198;
                set_RidingData_Batterylevel_LV3(rd_container, batteryLevel, assist_level, lang);
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 198;
                set_RidingData_Batterylevel_LV3(rd_container, batteryLevel, assist_level, lang);
            }
        }

        if (field_num == 2) {

            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 39;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 171;
            }

            set_RidingData_Batterylevel_LV2(rd_container, batteryLevel, assist_level, lang);
        }

        if (field_num == 1) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 0;
                set_RidingData_Batterylevel_LV1(rd_container, batteryLevel, assist_level, lang);
            }
        }

    }

}

void set_RidingData_Batterylevel_LV1(ITUContainer* rd_container, uint16_t batteryLevel, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart         = batteryLevel;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 310;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 25);
        ituTextSetFontSize(&Title_ScrollText1->text, 25);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("TOTAL BATTERY LEVEL", lang));

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 56;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 56;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        sprintf(integerPart_str, "%d", batteryLevel);

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 60);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 70);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 80);
        } else {
            ituTextSetFontSize(MainValue_Text2, 110);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
        Unit_Text4->widget.rect.y = 216;

        ituTextSetString(Unit_Text4, "%");

    }
}

void set_RidingData_Batterylevel_LV2(ITUContainer* rd_container, uint16_t batteryLevel, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart         = batteryLevel;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 140;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 18);
        ituTextSetFontSize(&Title_ScrollText1->text, 18);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("TOTAL BATTERY LEVEL", lang));

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 0;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        Title_Text1->letterSpacing            = 3; // LV2
        Title_ScrollText1->text.letterSpacing = 3; // LV2

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        sprintf(integerPart_str, "%d", batteryLevel);

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 60);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 65);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 80);
        } else {
            ituTextSetFontSize(MainValue_Text2, 90);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
       ituTextSetFontSize(Unit_Text4, 17);

        Unit_Text4->widget.rect.y = 102;

        ituTextSetString(Unit_Text4, "%");

    }
}

void set_RidingData_Batterylevel_LV3(ITUContainer* rd_container, uint16_t batteryLevel, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart         = batteryLevel;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.width  = 120;
        rd_container->widget.rect.height = 96;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 16);
        ituTextSetFontSize(&Title_ScrollText1->text, 16);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("TOTAL BATTERY LEVEL", lang));

        Title_Text1->widget.rect.width = 113;
        Title_Text1->widget.rect.x     = 3;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 113;
        Title_ScrollText1->text.widget.rect.x     = 3;
        Title_ScrollText1->text.widget.rect.y     = 0;

        Title_Text1->letterSpacing            = 1; // LV3
        Title_ScrollText1->text.letterSpacing = 1; // LV3

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        sprintf(integerPart_str, "%d", batteryLevel);

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 30);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 32);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 40);
        } else {
            ituTextSetFontSize(MainValue_Text2, 50);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 20) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
        ituTextSetFontSize(Unit_Text4, 16);
        Unit_Text4->widget.rect.width = 113;
        Unit_Text4->widget.rect.x = 3;
        Unit_Text4->widget.rect.y = 70;

        ituTextSetString(Unit_Text4, "%");

    }
}

void set_RidingData_MainBattery(ITUContainer* rd_container, uint16_t batteryLevel, uint8_t assist_level, uint8_t lang, uint8_t field_num, uint8_t f_idx){

    if (rd_container != NULL) {

        if (field_num == 4) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 175;
            }
            if (f_idx == 3) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 175;
            }
            set_RidingData_MainBattery_LV3(rd_container, batteryLevel, assist_level, lang);
        }

        if (field_num == 3) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 57;
                set_RidingData_MainBattery_LV2(rd_container, batteryLevel, assist_level, lang);
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 198;
                set_RidingData_MainBattery_LV3(rd_container, batteryLevel, assist_level, lang);
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 198;
                set_RidingData_MainBattery_LV3(rd_container, batteryLevel, assist_level, lang);
            }
        }

        if (field_num == 2) {

            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 39;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 171;
            }

            set_RidingData_MainBattery_LV2(rd_container, batteryLevel, assist_level, lang);
        }

        if (field_num == 1) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 0;
                set_RidingData_MainBattery_LV1(rd_container, batteryLevel, assist_level, lang);
            }
        }

    }

}

void set_RidingData_MainBattery_LV1(ITUContainer* rd_container, uint16_t batteryLevel, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart         = batteryLevel;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 310;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 25);
        ituTextSetFontSize(&Title_ScrollText1->text, 25);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("MAIN BATTERY LEVEL", lang));

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 56;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 56;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        sprintf(integerPart_str, "%d", batteryLevel);

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 60);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 70);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 80);
        } else {
            ituTextSetFontSize(MainValue_Text2, 110);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
        Unit_Text4->widget.rect.y = 216;

        ituTextSetString(Unit_Text4, "%");

    }
}

void set_RidingData_MainBattery_LV2(ITUContainer* rd_container, uint16_t batteryLevel, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart         = batteryLevel;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 140;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 18);
        ituTextSetFontSize(&Title_ScrollText1->text, 18);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("MAIN BATTERY LEVEL", lang));

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 0;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        Title_Text1->letterSpacing            = 3; // LV2
        Title_ScrollText1->text.letterSpacing = 3; // LV2

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        sprintf(integerPart_str, "%d", batteryLevel);

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 60);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 65);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 80);
        } else {
            ituTextSetFontSize(MainValue_Text2, 90);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
       ituTextSetFontSize(Unit_Text4, 17);

        Unit_Text4->widget.rect.y = 102;

        ituTextSetString(Unit_Text4, "%");

    }
}

void set_RidingData_MainBattery_LV3(ITUContainer* rd_container, uint16_t batteryLevel, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart         = batteryLevel;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.width  = 120;
        rd_container->widget.rect.height = 96;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 16);
        ituTextSetFontSize(&Title_ScrollText1->text, 16);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("MAIN BATTERY LEVEL", lang));

        Title_Text1->widget.rect.width = 113;
        Title_Text1->widget.rect.x     = 3;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 113;
        Title_ScrollText1->text.widget.rect.x     = 3;
        Title_ScrollText1->text.widget.rect.y     = 0;

        Title_Text1->letterSpacing            = 1; // LV3
        Title_ScrollText1->text.letterSpacing = 1; // LV3

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        sprintf(integerPart_str, "%d", batteryLevel);

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 30);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 32);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 40);
        } else {
            ituTextSetFontSize(MainValue_Text2, 50);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 20) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
        ituTextSetFontSize(Unit_Text4, 16);
        Unit_Text4->widget.rect.width = 113;
        Unit_Text4->widget.rect.x = 3;
        Unit_Text4->widget.rect.y = 70;

        ituTextSetString(Unit_Text4, "%");

    }
}

void set_RidingData_SubBattery(ITUContainer* rd_container, uint16_t batteryLevel, uint8_t assist_level, uint8_t lang, uint8_t field_num, uint8_t f_idx){

    if (rd_container != NULL) {

        if (field_num == 4) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 175;
            }
            if (f_idx == 3) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 175;
            }
            set_RidingData_SubBattery_LV3(rd_container, batteryLevel, assist_level, lang);
        }

        if (field_num == 3) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 57;
                set_RidingData_SubBattery_LV2(rd_container, batteryLevel, assist_level, lang);
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 198;
                set_RidingData_SubBattery_LV3(rd_container, batteryLevel, assist_level, lang);
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 198;
                set_RidingData_SubBattery_LV3(rd_container, batteryLevel, assist_level, lang);
            }
        }

        if (field_num == 2) {

            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 39;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 171;
            }

            set_RidingData_SubBattery_LV2(rd_container, batteryLevel, assist_level, lang);
        }

        if (field_num == 1) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 0;
                set_RidingData_SubBattery_LV1(rd_container, batteryLevel, assist_level, lang);
            }
        }

    }

}

void set_RidingData_SubBattery_LV1(ITUContainer* rd_container, uint16_t batteryLevel, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart         = batteryLevel;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 310;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 25);
        ituTextSetFontSize(&Title_ScrollText1->text, 25);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("SECOND BATTERY LEVEL", lang));

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 56;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 56;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        sprintf(integerPart_str, "%d", batteryLevel);

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 60);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 70);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 80);
        } else {
            ituTextSetFontSize(MainValue_Text2, 110);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
        Unit_Text4->widget.rect.y = 216;

        ituTextSetString(Unit_Text4, "%");

    }
}

void set_RidingData_SubBattery_LV2(ITUContainer* rd_container, uint16_t batteryLevel, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart         = batteryLevel;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 140;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 18);
        ituTextSetFontSize(&Title_ScrollText1->text, 18);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("SECOND BATTERY LEVEL", lang));

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 0;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        Title_Text1->letterSpacing            = 3; // LV2
        Title_ScrollText1->text.letterSpacing = 3; // LV2

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        sprintf(integerPart_str, "%d", batteryLevel);

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 60);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 65);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 80);
        } else {
            ituTextSetFontSize(MainValue_Text2, 90);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
       ituTextSetFontSize(Unit_Text4, 17);

        Unit_Text4->widget.rect.y = 102;

        ituTextSetString(Unit_Text4, "%");

    }
}

void set_RidingData_SubBattery_LV3(ITUContainer* rd_container, uint16_t batteryLevel, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart         = batteryLevel;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.width  = 120;
        rd_container->widget.rect.height = 96;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 16);
        ituTextSetFontSize(&Title_ScrollText1->text, 16);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("SECOND BATTERY LEVEL", lang));

        Title_Text1->widget.rect.width = 113;
        Title_Text1->widget.rect.x     = 3;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 113;
        Title_ScrollText1->text.widget.rect.x     = 3;
        Title_ScrollText1->text.widget.rect.y     = 0;

        Title_Text1->letterSpacing            = 1; // LV3
        Title_ScrollText1->text.letterSpacing = 1; // LV3

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        sprintf(integerPart_str, "%d", batteryLevel);

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 30);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 32);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 40);
        } else {
            ituTextSetFontSize(MainValue_Text2, 50);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 20) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
        ituTextSetFontSize(Unit_Text4, 16);
        Unit_Text4->widget.rect.width = 113;
        Unit_Text4->widget.rect.x = 3;
        Unit_Text4->widget.rect.y = 70;

        ituTextSetString(Unit_Text4, "%");

    }
}

void set_RidingData_HeartRate(ITUContainer* rd_container, uint16_t heartRate, uint8_t assist_level, uint8_t lang, uint8_t field_num, uint8_t f_idx){

    if (rd_container != NULL) {

        if (field_num == 4) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 175;
            }
            if (f_idx == 3) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 175;
            }
            set_RidingData_HeartRate_LV3(rd_container, heartRate, assist_level, lang);
        }

        if (field_num == 3) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 57;
                set_RidingData_HeartRate_LV2(rd_container, heartRate, assist_level, lang);
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 198;
                set_RidingData_HeartRate_LV3(rd_container, heartRate, assist_level, lang);
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 198;
                set_RidingData_HeartRate_LV3(rd_container, heartRate, assist_level, lang);
            }
        }

        if (field_num == 2) {

            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 39;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 171;
            }

            set_RidingData_HeartRate_LV2(rd_container, heartRate, assist_level, lang);
        }

        if (field_num == 1) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 0;
                set_RidingData_HeartRate_LV1(rd_container, heartRate, assist_level, lang);
            }
        }

    }

}

void set_RidingData_HeartRate_LV1(ITUContainer* rd_container, uint16_t heartRate, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart         = heartRate;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 310;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 25);
        ituTextSetFontSize(&Title_ScrollText1->text, 25);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("HEART RATE", lang));

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 56;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 56;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        sprintf(integerPart_str, "%d", heartRate);

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 60);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 70);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 80);
        } else {
            ituTextSetFontSize(MainValue_Text2, 110);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
        Unit_Text4->widget.rect.y = 216;

        ituTextSetString(Unit_Text4, "bpm");

    }
}

void set_RidingData_HeartRate_LV2(ITUContainer* rd_container, uint16_t heartRate, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart         = heartRate;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 140;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 18);
        ituTextSetFontSize(&Title_ScrollText1->text, 18);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("HEART RATE", lang));

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 0;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        Title_Text1->letterSpacing            = 3; // LV2
        Title_ScrollText1->text.letterSpacing = 3; // LV2

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        sprintf(integerPart_str, "%d", heartRate);

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 60);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 65);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 80);
        } else {
            ituTextSetFontSize(MainValue_Text2, 90);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
       ituTextSetFontSize(Unit_Text4, 17);

        Unit_Text4->widget.rect.y = 102;

        ituTextSetString(Unit_Text4, "bpm");

    }
}

void set_RidingData_HeartRate_LV3(ITUContainer* rd_container, uint16_t heartRate, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart         = heartRate;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.width  = 120;
        rd_container->widget.rect.height = 96;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 16);
        ituTextSetFontSize(&Title_ScrollText1->text, 16);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("HEART RATE", lang));

        Title_Text1->widget.rect.width = 113;
        Title_Text1->widget.rect.x     = 3;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 113;
        Title_ScrollText1->text.widget.rect.x     = 3;
        Title_ScrollText1->text.widget.rect.y     = 0;

        Title_Text1->letterSpacing            = 1; // LV3
        Title_ScrollText1->text.letterSpacing = 1; // LV3

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        sprintf(integerPart_str, "%d", heartRate);

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 30);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 32);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 40);
        } else {
            ituTextSetFontSize(MainValue_Text2, 50);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 20) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
        ituTextSetFontSize(Unit_Text4, 16);
        Unit_Text4->widget.rect.width = 113;
        Unit_Text4->widget.rect.x = 3;
        Unit_Text4->widget.rect.y = 70;

        ituTextSetString(Unit_Text4, "bpm");

    }
}

void set_RidingData_MaxSpeed(ITUContainer* rd_container, uint16_t spd_kph, uint8_t sys_unit, uint8_t assist_level, uint8_t lang, uint8_t field_num, uint8_t f_idx){

    if (rd_container != NULL) {

        if (field_num == 4) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 175;
            }
            if (f_idx == 3) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 175;
            }
            set_RidingData_MaxSpeed_LV3(rd_container, spd_kph, sys_unit, assist_level, lang);
        }

        if (field_num == 3) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 57;
                set_RidingData_MaxSpeed_LV2(rd_container, spd_kph, sys_unit, assist_level, lang);
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 198;
                set_RidingData_MaxSpeed_LV3(rd_container, spd_kph, sys_unit, assist_level, lang);
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 198;
                set_RidingData_MaxSpeed_LV3(rd_container, spd_kph, sys_unit, assist_level, lang);
            }
        }

        if (field_num == 2) {

            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 39;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 171;
            }

            set_RidingData_MaxSpeed_LV2(rd_container, spd_kph, sys_unit, assist_level, lang);
        }

        if (field_num == 1) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 0;
                set_RidingData_MaxSpeed_LV1(rd_container, spd_kph, sys_unit, assist_level, lang);
            }
        }

    }

}

void set_RidingData_MaxSpeed_LV1(ITUContainer* rd_container, uint16_t spd_kph, uint8_t sys_unit, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart = 0;
    uint8_t  decimalPart = 0;

    uint8_t integerPart_str[5];
    uint8_t decimalPart_str[5];

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 310;  //295 ------------------------------------

        if (sys_unit == 0) {         // Metric
            integerPart = spd_kph / 10;
            decimalPart = spd_kph % 10;
        } else if (sys_unit == 1) {  // Imperial
            uint16_t spd_mph = 0;
            spd_mph = (spd_kph * 6214) / 10000;
            integerPart = spd_mph / 10;
            decimalPart = spd_mph % 10;
        }

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 25);
        ituTextSetFontSize(&Title_ScrollText1->text, 25);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("MAX SPEED", lang));  // LANG_DE  lang

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 56;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 56;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 ===============================================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 65);
        } else if (integerPart >= 100) {
            ituTextSetFontSize(MainValue_Text2, 80);
        } else {
            ituTextSetFontSize(MainValue_Text2, 110);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 5;
        MainValue_Text2->widget.rect.height = h_chk + 10; //h_chk ------------------------------------

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 5;
        // ================= 主數據 ======================================

        // ================= 小數點 =======================
        Dot_Text5->layout = ITU_LAYOUT_CENTER;

        ituTextSetFontSize(Dot_Text5, 60);
        ituTextSetString(Dot_Text5, ".");

        // 計算字串渲染後的長度
        ituFtGetTextDimension(".", &w_chk, &h_chk);
        Dot_Text5->widget.rect.width  = w_chk;
        Dot_Text5->widget.rect.height = h_chk + 10; //h_chk


        if (integerPart >= 1000) {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 4;
        } else if (integerPart >= 100) {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 20;
        } else {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 51;
        }

        Dot_Text5->widget.rect.x = pos_x;
        pos_x += w_chk;

        ituWidgetSetVisible(Dot_Text5, true);
        // ================= 小數點 =======================

        // ================= 副數據 =======================
        SubValue_Text3->layout = ITU_LAYOUT_CENTER;

        ituTextSetFontSize(SubValue_Text3, 60);
        sprintf(decimalPart_str, "%d", decimalPart);
        ituTextSetString(SubValue_Text3, decimalPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(decimalPart_str, &w_chk, &h_chk);
        SubValue_Text3->widget.rect.width  = w_chk + 4;
        SubValue_Text3->widget.rect.height = h_chk + 10; //h_chk ------------------------------------


        if (integerPart >= 1000) {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 4;
        } else if (integerPart >= 100) {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 20;
        } else {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 51;
        }

        SubValue_Text3->widget.rect.x = pos_x;
        ituWidgetSetVisible(SubValue_Text3, true);

        pos_x += w_chk + 4;

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;
        SubValue_Text3->widget.rect.x  += offset_x;
        Dot_Text5->widget.rect.x       += offset_x;



        // ================= 單位 =======================
        Unit_Text4->widget.rect.y = 216;

        if (sys_unit == 0) {         // Metric
            ituTextSetString(Unit_Text4, "km/h");
        } else if (sys_unit == 1) {  // Imperial
            ituTextSetString(Unit_Text4, "mph");
        }
    }

}

void set_RidingData_MaxSpeed_LV2(ITUContainer* rd_container ,uint16_t spd_kph, uint8_t sys_unit, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart = 0;
    uint8_t  decimalPart = 0;

    uint8_t integerPart_str[5];
    uint8_t decimalPart_str[5];

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 140;

        if (sys_unit == 0) {         // Metric

            integerPart = spd_kph / 10;
            decimalPart = spd_kph % 10;
        } else if (sys_unit == 1) {  // Imperial
            uint16_t spd_mph = 0;

            spd_mph = (spd_kph * 6214) / 10000;
            integerPart = spd_mph / 10;
            decimalPart = spd_mph % 10;
        }

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 18);
        ituTextSetFontSize(&Title_ScrollText1->text, 18);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("MAX SPEED", lang));  // LANG_DE  lang

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 0;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        Title_Text1->letterSpacing            = 3; // LV2
        Title_ScrollText1->text.letterSpacing = 3; // LV2

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }

            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 ===============================================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 65);
        } else if (integerPart >= 100) {
            ituTextSetFontSize(MainValue_Text2, 80);
        } else {
            ituTextSetFontSize(MainValue_Text2, 90);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 5;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 5;
        // ================= 主數據 ======================================

        // ================= 小數點 =======================
        Dot_Text5->layout = ITU_LAYOUT_CENTER;

        ituTextSetFontSize(Dot_Text5, 60);
        ituTextSetString(Dot_Text5, ".");

        // 計算字串渲染後的長度
        ituFtGetTextDimension(".", &w_chk, &h_chk);
        Dot_Text5->widget.rect.width  = w_chk;
        Dot_Text5->widget.rect.height = h_chk + 10;


        if (integerPart >= 1000) {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 4;
        } else if (integerPart >= 100) {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 20;
        } else {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 30;
        }

        Dot_Text5->widget.rect.x = pos_x;
        pos_x += w_chk;

        ituWidgetSetVisible(Dot_Text5, true);
        // ================= 小數點 =======================

        // ================= 副數據 =======================
        SubValue_Text3->layout = ITU_LAYOUT_CENTER;

        ituTextSetFontSize(SubValue_Text3, 60);
        sprintf(decimalPart_str, "%d", decimalPart);
        ituTextSetString(SubValue_Text3, decimalPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(decimalPart_str, &w_chk, &h_chk);
        SubValue_Text3->widget.rect.width  = w_chk + 4;
        SubValue_Text3->widget.rect.height = h_chk;


        if (integerPart >= 1000) {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 4;
        } else if (integerPart >= 100) {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 20;
        } else {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 30;
        }

        SubValue_Text3->widget.rect.x = pos_x;
        ituWidgetSetVisible(SubValue_Text3, true);

        pos_x += w_chk + 4;

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;
        SubValue_Text3->widget.rect.x  += offset_x;
        Dot_Text5->widget.rect.x       += offset_x;

        // ================= 單位 =======================
        ituTextSetFontSize(Unit_Text4, 17);

        Unit_Text4->widget.rect.y = 102;

        if (sys_unit == 0) {         // Metric
            ituTextSetString(Unit_Text4, "km/h");
        } else if (sys_unit == 1) {  // Imperial
            ituTextSetString(Unit_Text4, "mph");
        }
    }

}

void set_RidingData_MaxSpeed_LV3(ITUContainer* rd_container ,uint16_t spd_kph, uint8_t sys_unit, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart = 0;
    uint8_t  decimalPart = 0;

    uint8_t integerPart_str[5];
    uint8_t decimalPart_str[5];

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.width  = 120;
        rd_container->widget.rect.height = 96;

        if (sys_unit == 0) {         // Metric

            integerPart = spd_kph / 10;
            decimalPart = spd_kph % 10;
        } else if (sys_unit == 1) {  // Imperial
            uint16_t spd_mph = 0;

            spd_mph = (spd_kph * 6214) / 10000;
            integerPart = spd_mph / 10;
            decimalPart = spd_mph % 10;
        }

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 16);
        ituTextSetFontSize(&Title_ScrollText1->text, 16);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("MAX SPEED", lang));  // LANG_DE  lang

        Title_Text1->widget.rect.width = 113;
        Title_Text1->widget.rect.x     = 3;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 113;
        Title_ScrollText1->text.widget.rect.x     = 3;
        Title_ScrollText1->text.widget.rect.y     = 0;

        Title_Text1->letterSpacing            = 1; // LV3
        Title_ScrollText1->text.letterSpacing = 1; // LV3

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }

            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 ===============================================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 32);
        } else if (integerPart >= 100) {
            ituTextSetFontSize(MainValue_Text2, 40);
        } else {
            ituTextSetFontSize(MainValue_Text2, 50);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 5;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 20) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 5;
        // ================= 主數據 ======================================

        // ================= 小數點 =======================
        Dot_Text5->layout = ITU_LAYOUT_CENTER;

        ituTextSetFontSize(Dot_Text5, 30);
        ituTextSetString(Dot_Text5, ".");

        // 計算字串渲染後的長度
        ituFtGetTextDimension(".", &w_chk, &h_chk);
        Dot_Text5->widget.rect.width  = w_chk;
        Dot_Text5->widget.rect.height = h_chk + 10;

        if (integerPart >= 1000) {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 2;
        } else if (integerPart >= 100) {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 10;
        } else {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 20;
        }

        Dot_Text5->widget.rect.x = pos_x;
        pos_x += w_chk;

        ituWidgetSetVisible(Dot_Text5, true);
        // ================= 小數點 =======================

        // ================= 副數據 =======================
        SubValue_Text3->layout = ITU_LAYOUT_CENTER;

        ituTextSetFontSize(SubValue_Text3, 30);
        sprintf(decimalPart_str, "%d", decimalPart);
        ituTextSetString(SubValue_Text3, decimalPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(decimalPart_str, &w_chk, &h_chk);
        SubValue_Text3->widget.rect.width  = w_chk + 4;
        SubValue_Text3->widget.rect.height = h_chk + 10;


        if (integerPart >= 1000) {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 2;
        } else if (integerPart >= 100) {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 10;
        } else {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 20;
        }

        SubValue_Text3->widget.rect.x = pos_x;
        ituWidgetSetVisible(SubValue_Text3, true);

        pos_x += w_chk + 4;

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;
        SubValue_Text3->widget.rect.x  += offset_x;
        Dot_Text5->widget.rect.x       += offset_x;

        // ================= 單位 =======================
        ituTextSetFontSize(Unit_Text4, 16);
        Unit_Text4->widget.rect.width = 113;
        Unit_Text4->widget.rect.x = 3;
        Unit_Text4->widget.rect.y = 70;

        if (sys_unit == 0) {         // Metric
            ituTextSetString(Unit_Text4, "km/h");
        } else if (sys_unit == 1) {  // Imperial
            ituTextSetString(Unit_Text4, "mph");
        }
    }

}

void set_RidingData_MaxPower(ITUContainer* rd_container, uint16_t power, uint8_t assist_level, uint8_t lang, uint8_t field_num, uint8_t f_idx){

    if (rd_container != NULL) {

        if (field_num == 4) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 175;
            }
            if (f_idx == 3) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 175;
            }
            set_RidingData_MaxPower_LV3(rd_container, power, assist_level, lang);
        }

        if (field_num == 3) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 57;
                set_RidingData_MaxPower_LV2(rd_container, power, assist_level, lang);
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 198;
                set_RidingData_MaxPower_LV3(rd_container, power, assist_level, lang);
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 198;
                set_RidingData_MaxPower_LV3(rd_container, power, assist_level, lang);
            }
        }

        if (field_num == 2) {

            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 39;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 171;
            }

            set_RidingData_MaxPower_LV2(rd_container, power, assist_level, lang);
        }

        if (field_num == 1) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 0;
                set_RidingData_MaxPower_LV1(rd_container, power, assist_level, lang);
            }
        }

    }

}

void set_RidingData_MaxPower_LV1(ITUContainer* rd_container, uint16_t power, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart         = power;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 310;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 25);
        ituTextSetFontSize(&Title_ScrollText1->text, 25);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("MAX POWER", lang));

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 56;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 56;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        sprintf(integerPart_str, "%d", power);

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 60);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 70);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 80);
        } else {
            ituTextSetFontSize(MainValue_Text2, 110);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
        Unit_Text4->widget.rect.y = 216;

        ituTextSetString(Unit_Text4, "watt");

    }
}

void set_RidingData_MaxPower_LV2(ITUContainer* rd_container, uint16_t power, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart         = power;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 140;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 18);
        ituTextSetFontSize(&Title_ScrollText1->text, 18);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("MAX POWER", lang));

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 0;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        Title_Text1->letterSpacing            = 3; // LV2
        Title_ScrollText1->text.letterSpacing = 3; // LV2

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        sprintf(integerPart_str, "%d", power);

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 60);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 65);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 80);
        } else {
            ituTextSetFontSize(MainValue_Text2, 90);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
       ituTextSetFontSize(Unit_Text4, 17);

        Unit_Text4->widget.rect.y = 102;

        ituTextSetString(Unit_Text4, "watt");

    }
}

void set_RidingData_MaxPower_LV3(ITUContainer* rd_container, uint16_t power, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart         = power;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.width  = 120;
        rd_container->widget.rect.height = 96;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 16);
        ituTextSetFontSize(&Title_ScrollText1->text, 16);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("MAX POWER", lang));

        Title_Text1->widget.rect.width = 113;
        Title_Text1->widget.rect.x     = 3;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 113;
        Title_ScrollText1->text.widget.rect.x     = 3;
        Title_ScrollText1->text.widget.rect.y     = 0;

        Title_Text1->letterSpacing            = 1; // LV3
        Title_ScrollText1->text.letterSpacing = 1; // LV3

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        sprintf(integerPart_str, "%d", power);

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 30);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 32);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 40);
        } else {
            ituTextSetFontSize(MainValue_Text2, 50);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 20) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
        ituTextSetFontSize(Unit_Text4, 16);
        Unit_Text4->widget.rect.width = 113;
        Unit_Text4->widget.rect.x = 3;
        Unit_Text4->widget.rect.y = 70;

        ituTextSetString(Unit_Text4, "watt");

    }
}

void set_RidingData_MaxCadence(ITUContainer* rd_container, uint16_t cadence, uint8_t assist_level, uint8_t lang, uint8_t field_num, uint8_t f_idx){

    if (rd_container != NULL) {

        if (field_num == 4) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 58;
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 175;
            }
            if (f_idx == 3) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 175;
            }
            set_RidingData_MaxCadence_LV3(rd_container, cadence, assist_level, lang);
        }

        if (field_num == 3) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 57;
                set_RidingData_MaxCadence_LV2(rd_container, cadence, assist_level, lang);
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 198;
                set_RidingData_MaxCadence_LV3(rd_container, cadence, assist_level, lang);
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 198;
                set_RidingData_MaxCadence_LV3(rd_container, cadence, assist_level, lang);
            }
        }

        if (field_num == 2) {

            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 39;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 171;
            }

            set_RidingData_MaxCadence_LV2(rd_container, cadence, assist_level, lang);
        }

        if (field_num == 1) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 0;
                set_RidingData_MaxCadence_LV1(rd_container, cadence, assist_level, lang);
            }
        }

    }

}

void set_RidingData_MaxCadence_LV1(ITUContainer* rd_container, uint16_t cadence, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart         = cadence;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 310;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 25);
        ituTextSetFontSize(&Title_ScrollText1->text, 25);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("MAX CADENCE", lang));

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 56;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 56;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        sprintf(integerPart_str, "%d", cadence);

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 60);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 70);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 80);
        } else {
            ituTextSetFontSize(MainValue_Text2, 110);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
        Unit_Text4->widget.rect.y = 216;

        ituTextSetString(Unit_Text4, "rpm");

    }
}

void set_RidingData_MaxCadence_LV2(ITUContainer* rd_container, uint16_t cadence, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart         = cadence;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 140;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 18);
        ituTextSetFontSize(&Title_ScrollText1->text, 18);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("MAX CADENCE", lang));

        Title_Text1->widget.rect.width = 226;
        Title_Text1->widget.rect.x     = 7;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 226;
        Title_ScrollText1->text.widget.rect.x     = 7;
        Title_ScrollText1->text.widget.rect.y     = 0;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        Title_Text1->letterSpacing            = 3; // LV2
        Title_ScrollText1->text.letterSpacing = 3; // LV2

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        sprintf(integerPart_str, "%d", cadence);

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 60);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 65);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 80);
        } else {
            ituTextSetFontSize(MainValue_Text2, 90);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
       ituTextSetFontSize(Unit_Text4, 17);

        Unit_Text4->widget.rect.y = 102;

        ituTextSetString(Unit_Text4, "rpm");

    }
}

void set_RidingData_MaxCadence_LV3(ITUContainer* rd_container, uint16_t cadence, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t integerPart         = cadence;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.width  = 120;
        rd_container->widget.rect.height = 96;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 16);
        ituTextSetFontSize(&Title_ScrollText1->text, 16);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("MAX CADENCE", lang));

        Title_Text1->widget.rect.width = 113;
        Title_Text1->widget.rect.x     = 3;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 113;
        Title_ScrollText1->text.widget.rect.x     = 3;
        Title_ScrollText1->text.widget.rect.y     = 0;

        Title_Text1->letterSpacing            = 1; // LV3
        Title_ScrollText1->text.letterSpacing = 1; // LV3

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        sprintf(integerPart_str, "%d", cadence);

        if (integerPart >= 100000) {
            ituTextSetFontSize(MainValue_Text2, 30);
        } else if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 32);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 40);
        } else {
            ituTextSetFontSize(MainValue_Text2, 50);
        }

        sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 20) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
        ituTextSetFontSize(Unit_Text4, 16);
        Unit_Text4->widget.rect.width = 113;
        Unit_Text4->widget.rect.x = 3;
        Unit_Text4->widget.rect.y = 70;

        ituTextSetString(Unit_Text4, "rpm");

    }
}
// xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx new xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

// ============ Riding Data ==========================================
void set_RidingData_FrontTPMS(ITUContainer* rd_container, uint8_t conn, uint8_t alarm, uint32_t psi, uint8_t sys_unit, uint8_t assist_level, uint8_t lang, uint8_t field_num, uint8_t f_idx){

    if (rd_container != NULL) {

        if (field_num == 4) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 39;
                set_RidingData_FrontTPMS_LV2(rd_container, conn, alarm, psi, sys_unit, assist_level, lang);
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 171;
                set_RidingData_FrontTPMS_LV2(rd_container, conn, alarm, psi, sys_unit, assist_level, lang);
            }
        }

        if (field_num == 3) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 39;
                set_RidingData_FrontTPMS_LV2(rd_container, conn, alarm, psi, sys_unit, assist_level, lang);
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 171;
                set_RidingData_FrontTPMS_LV2(rd_container, conn, alarm, psi, sys_unit, assist_level, lang);
            }
        }

        if (field_num == 2) {

            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 39;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 171;
            }

            set_RidingData_FrontTPMS_LV2(rd_container, conn, alarm, psi, sys_unit, assist_level, lang);
        }

        if (field_num == 1) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 39;
                set_RidingData_FrontTPMS_LV2(rd_container, conn, alarm, psi, sys_unit, assist_level, lang);
            }
        }

    }

}

void set_RidingData_FrontTPMS_LV2(ITUContainer* rd_container, uint8_t conn, uint8_t alarm, uint32_t psi, uint8_t sys_unit, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;
    ITUContainer *icon64px_Container;

    uint16_t integerPart         = psi;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;
        icon64px_Container = (ITUContainer*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 140;

        // ======================= icon64px 大Icon ===========================================================================
        ituWidgetSetPosition(icon64px_Container,10,30); //21,30

        if (alarm == 0) {
            extract_InternalIcon_toContainer_fromSprite_byIndex(icon64px_Container, icon64px, 0); // 0: icon64px_01-tirePressure.png
        } else if (alarm == 1) {
            extract_InternalIcon_toContainer_fromSprite_byIndex(icon64px_Container, icon64px, alarm_state);
        }
        // ======================= icon64px 大Icon ============================================================================

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 22);
        ituTextSetFontSize(&Title_ScrollText1->text, 22);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("FRONT", lang));

        Title_Text1->widget.rect.width = 122; //226
        Title_Text1->widget.rect.x     = 7 + 15 + 43;
        Title_Text1->widget.rect.y     = 29;

        Title_ScrollText1->text.widget.rect.width = 122; //226
        Title_ScrollText1->text.widget.rect.x     = 7+ 15 + 43;
        Title_ScrollText1->text.widget.rect.y     = 29;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        Title_Text1->letterSpacing            = 3; // LV2
        Title_ScrollText1->text.letterSpacing = 3; // LV2

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        uint16_t tp_10m_bar = round_div((psi * 10000 * 100), 145038);  // psi -> 0.01 bar
        uint16_t Bar_integer_part = tp_10m_bar / 100;
        uint16_t Bar_decimal_part = (tp_10m_bar % 100);

        if (conn == 0x2) {  // 0x2 Connected
            if (sys_unit == 1) {
                sprintf(integerPart_str, "%d", psi);
            } else if (sys_unit == 0) {
                sprintf(integerPart_str, "%d.%02d", Bar_integer_part, Bar_decimal_part);
            }
        } else {
            sprintf(integerPart_str, "%s", "--");
        }

        ituTextSetFontSize(MainValue_Text2, 30);

        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset + 20;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x - 7;

        // ================= 單位 =======================
       ituTextSetFontSize(Unit_Text4, 22);

       if (sys_unit == 1) {
           Unit_Text4->widget.rect.y = 102 - 37;
           Unit_Text4->widget.rect.x = 46;
       } else if (sys_unit == 0) {
           Unit_Text4->widget.rect.y = 102 - 37;
           Unit_Text4->widget.rect.x = 46 + 7;
       }

        if (sys_unit == 1) {
            ituTextSetString(Unit_Text4, "psi");
        } else if(sys_unit == 0) {
            ituTextSetString(Unit_Text4, "bar");
        }

    }
}

void set_RidingData_RearTPMS(ITUContainer* rd_container, uint8_t conn, uint8_t alarm, uint32_t psi, uint8_t sys_unit, uint8_t assist_level, uint8_t lang, uint8_t field_num, uint8_t f_idx){

    if (rd_container != NULL) {

        if (field_num == 4) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 39;
                set_RidingData_RearTPMS_LV2(rd_container, conn, alarm, psi, sys_unit, assist_level, lang);
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 171;
                set_RidingData_RearTPMS_LV2(rd_container, conn, alarm, psi, sys_unit, assist_level, lang);
            }
        }

        if (field_num == 3) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 39;
                set_RidingData_RearTPMS_LV2(rd_container, conn, alarm, psi, sys_unit, assist_level, lang);
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 171;
                set_RidingData_RearTPMS_LV2(rd_container, conn, alarm, psi, sys_unit, assist_level, lang);
            }
        }

        if (field_num == 2) {

            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 39;
            }
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 171;
            }

            set_RidingData_RearTPMS_LV2(rd_container, conn, alarm, psi, sys_unit, assist_level, lang);
        }

        if (field_num == 1) {
            if (f_idx == 0) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 39;
                set_RidingData_RearTPMS_LV2(rd_container, conn, alarm, psi, sys_unit, assist_level, lang);
            }
        }

    }

}

void set_RidingData_RearTPMS_LV2(ITUContainer* rd_container, uint8_t conn, uint8_t alarm, uint32_t psi, uint8_t sys_unit, uint8_t assist_level, uint8_t lang){

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;
    ITUContainer *icon64px_Container;

    uint16_t integerPart = psi;
    uint8_t  integerPart_str[10] = {0};

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;
        icon64px_Container = (ITUContainer*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.height = 140;

        // ======================= icon64px 大Icon ===========================================================================
        ituWidgetSetPosition(icon64px_Container, 10, 30); //21,30

        if (alarm == 0) {
            extract_InternalIcon_toContainer_fromSprite_byIndex(icon64px_Container, icon64px, 0); // 0: icon64px_01-tirePressure.png
        } else if (alarm == 1) {
            extract_InternalIcon_toContainer_fromSprite_byIndex(icon64px_Container, icon64px, alarm_state);
        }
        // ======================= icon64px 大Icon ============================================================================

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 22);
        ituTextSetFontSize(&Title_ScrollText1->text, 22);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("REAR", lang));

        Title_Text1->widget.rect.width = 122; //226
        Title_Text1->widget.rect.x = 7 + 15 + 43;
        Title_Text1->widget.rect.y = 29;

        Title_ScrollText1->text.widget.rect.width = 122; //226
        Title_ScrollText1->text.widget.rect.x = 7 + 15 + 43;
        Title_ScrollText1->text.widget.rect.y = 29;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        Title_Text1->letterSpacing = 3; // LV2
        Title_ScrollText1->text.letterSpacing = 3; // LV2

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }

            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) {
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
            ituWidgetSetVisible(Title_ScrollText1, false);
            ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 =================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        uint16_t tp_10m_bar = round_div((psi * 10000 * 100), 145038);  // psi -> 0.01 bar
        uint16_t Bar_integer_part = tp_10m_bar / 100;
        uint16_t Bar_decimal_part = (tp_10m_bar % 100);

        if (conn == 0x2) {  // 0x2 Connected
            if (sys_unit == 1) {
                sprintf(integerPart_str, "%d", psi);
            } else if (sys_unit == 0) {
                sprintf(integerPart_str, "%d.%02d", Bar_integer_part, Bar_decimal_part);
            }
        } else {
            sprintf(integerPart_str, "%s", "--");
        }

        ituTextSetFontSize(MainValue_Text2, 30);

        //sprintf(integerPart_str, "%d", integerPart);
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 40) / 2;
        MainValue_Text2->widget.rect.y = y_offset + 20;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 =================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =====================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x - 7;

        // ================= 單位 =======================
        ituTextSetFontSize(Unit_Text4, 22);

        if (sys_unit == 1) {
            Unit_Text4->widget.rect.y = 102 - 37;
            Unit_Text4->widget.rect.x = 46;
        } else if (sys_unit == 0) {
            Unit_Text4->widget.rect.y = 102 - 37;
            Unit_Text4->widget.rect.x = 46 + 7;
        }

        if (sys_unit == 1) {
            ituTextSetString(Unit_Text4, "psi");
        } else if (sys_unit == 0) {
            ituTextSetString(Unit_Text4, "bar");
        }

    }
}

void set_RidingData_Navigation_LV1(ITUContainer* rd_container, uint16_t dist_m, uint8_t ins_first, uint8_t ins_next, uint8_t sys_unit, uint8_t assist_level, uint8_t lang, uint8_t nav_en) {

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5; 

    ITUContainer *icon64px_Container;
    ITUContainer *icon32px_Container;
    ITUContainer *icon96px_Container;

    ITUText *Description_Texts[MAX_LINES];

    uint16_t integerPart = 0;
    uint16_t decimalPart = 0;

    uint8_t integerPart_str[5];
    uint8_t decimalPart_str[5];

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        icon64px_Container = (ITUContainer*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling;
        icon32px_Container = (ITUContainer*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling;
        icon96px_Container = (ITUContainer*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling;

        // 定位 Description_Texts 
        ITUWidget* node = (ITUWidget*)rd_container->widget.tree.child;
        for (int i = 0; i < MAX_LINES; i++) {
            // 走到第 i 個 sibling
            for (int j = 0; j < 9 + i; j++)
                node = (ITUWidget*)node->tree.sibling;
            Description_Texts[i] = (ITUText*)node;
            node = (ITUWidget*)rd_container->widget.tree.child;
        }

        if (nav_en == 1){
            const char* navigation_string;
            if (ins_first > 0 && ins_first <= 0x25) {
                navigation_string = get_navigation_strings(ins_first - 1)[lang]; // ins_first lang
                Rd_showMultiLinesText(Description_Texts, (char*)navigation_string, 222, 16, 13, 136, 1, ITU_LAYOUT_CENTER);
            }
        }
        else if (nav_en == 0){
            Rd_showMultiLinesText(Description_Texts, (char*)get_str_by_lang("Waiting for navigation...", lang), 222, 16, 13, 136, 1, ITU_LAYOUT_CENTER);
        }

        if (nav_en == 0){ // 導航未啟用 顯示預設圖示 開始 & 結束
            // ======================= Navigation icon96px 大Icon ===================================================
            ituWidgetSetPosition(icon96px_Container, 72, 40);
            extract_InternalIcon_toContainer_fromSprite_byIndex(icon96px_Container, icon96px_navigation, 2); //  2: navigation_icons_03_startRoute.png
            // ======================= Navigation icon96px 大Icon ===================================================

            // ======================= Navigation icon32px 小Icon ===================================================
            ituWidgetSetPosition(icon32px_Container, 194, 253);
            extract_InternalIcon_toContainer_fromSprite_byIndex(icon32px_Container, icon32px_navigation, 3); //  3: navigation_icons_04_routeFinished_mini.png
            icon32px_Container->widget.alpha = 127;
            // ======================= Navigation icon32px 小Icon ===================================================
        }
        else if (nav_en == 1) {
            // ======================= Navigation icon96px 大Icon ===================================================
            if (ins_first > 0 && ins_first <= 0x25) {
                ituWidgetSetPosition(icon96px_Container, 72, 40);
                extract_InternalIcon_toContainer_fromSprite_byIndex(icon96px_Container, icon96px_navigation, (ins_first - 1));
            }
            // ======================= Navigation icon96px 大Icon ===================================================

            // ======================= Navigation icon32px 小Icon ===================================================
            if (ins_next > 0 && ins_next <= 0x25) {
                ituWidgetSetPosition(icon32px_Container, 194, 253);
                extract_InternalIcon_toContainer_fromSprite_byIndex(icon32px_Container, icon32px_navigation, (ins_next - 1));
                icon32px_Container->widget.alpha = 127;
            }
            // ======================= Navigation icon32px 小Icon ===================================================
        }

        rd_container->widget.rect.height = 310;  //295 ------------------------------------

        ituWidgetSetVisible(Title_ScrollText1, false);

        // ----------- Then ---------------------
        ituWidgetSetVisible(Title_Text1, true);
        Title_Text1->widget.color = (ITUColor){ 127, 255, 255, 255 };
        ituTextSetFontSize(Title_Text1, 16);
        Title_Text1->widget.rect.height = 20;
        Title_Text1->widget.rect.width = 190;
        Title_Text1->letterSpacing = 0;
        Title_Text1->widget.rect.x = 0;
        Title_Text1->widget.rect.y = 262;
        Title_Text1->layout = ITU_LAYOUT_RIGHT;
        ituTextSetString(Title_Text1, get_str_by_lang("Then", lang));

        // 導航指令距離距離
        if (dist_m < 1000) {
            integerPart = dist_m;
            decimalPart = 0;
        }
        else if (dist_m >= 1000){
            integerPart = dist_m / 1000;
            decimalPart = dist_m % 1000;
        }

        // ================= 主數據 =========================================
        MainValue_Text2->layout = ITU_LAYOUT_LEFT;
        MainValue_Text2->widget.rect.y = 187;
        ituTextSetFontSize(MainValue_Text2, 60);

        // ================= 單位 ====================================
        Unit_Text4->widget.color = (ITUColor){ 255, 255, 255, 255 };
        ituTextSetFontSize(Unit_Text4, 40);
        Unit_Text4->widget.rect.height = 45;
        Unit_Text4->widget.rect.y = 206;
        Unit_Text4->layout = ITU_LAYOUT_LEFT;

        if (dist_m < 1000 || nav_en == 0) {
            ituTextSetString(Unit_Text4, "m");
        }
        else if (dist_m >= 1000){
            ituTextSetString(Unit_Text4, "km");
        }
        // w_unit = 單位 字串 寬度
        int w_unit = 0; 
        int h_unit = 0; 
        ituFtGetTextDimension(Unit_Text4->string, &w_unit, &h_unit);
        // ================= 單位 ====================================

        // ================= 小數點 & 小數點後之數字 =======================
        // w_dot = 小數 寬度
        int w_dot = 0;
        int h_dot = 0;

        // w_sub = 小數點後數字 寬度
        int w_sub = 0;
        int h_sub = 0;

        if (dist_m < 1000) { // 小於 1公里 直接隱藏 小數點跟小數點後的數字物件
            ituWidgetSetVisible(Dot_Text5, false);
            ituWidgetSetVisible(SubValue_Text3, false);
        }
        else if (dist_m >= 1000){
            if (nav_en == 0){   // 導航未啟用  不顯示小數點 & 後面的小數
                ituWidgetSetVisible(Dot_Text5, false);
                ituWidgetSetVisible(SubValue_Text3, false);
            } else if (nav_en == 1){
                // ================= 小數點 =======================
                Dot_Text5->layout = ITU_LAYOUT_LEFT;
                ituTextSetFontSize(Dot_Text5, 40);
                ituTextSetString(Dot_Text5, ".");
                // 計算字串渲染後的長度
                ituFtGetTextDimension(".", &w_dot, &h_dot);
                Dot_Text5->widget.rect.width  = w_dot;
                Dot_Text5->widget.rect.height = h_dot + 10; //h_dot
                Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 19;
                ituWidgetSetVisible(Dot_Text5, true);
                // ================= 小數點 =======================

                // ================= 副數據 =======================
                SubValue_Text3->layout = ITU_LAYOUT_LEFT;
                ituTextSetFontSize(SubValue_Text3, 40);
                sprintf(decimalPart_str, "%03d", decimalPart);
                for (int i = 4; i > 0; i--){
                    decimalPart_str[i] = 0x00;
                }
                ituTextSetString(SubValue_Text3, decimalPart_str);
                // 計算字串渲染後的長度
                ituFtGetTextDimension(decimalPart_str, &w_sub, &h_sub);
                SubValue_Text3->widget.rect.width  = w_sub + 4;
                SubValue_Text3->widget.rect.height = h_sub + 10; //h_sub ------------------------------------
                SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 19;
                ituWidgetSetVisible(SubValue_Text3, true);
                // ================= 副數據 =======================
            }
        }

        if (nav_en == 0){
            sprintf(integerPart_str, "%s", "--");  // 導航未啟用 顯示 "--"
        } else if (nav_en == 1){
            sprintf(integerPart_str, "%d", integerPart);
        }

        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        int w_main, h_main;
        ituFtGetTextDimension(integerPart_str, &w_main, &h_main);

        MainValue_Text2->widget.rect.width  = 240;
        MainValue_Text2->widget.rect.height = h_main + 10; 
        MainValue_Text2->bgColor.alpha = 1; // 解顯示雜訊 BUG

        // ================= 位置調整 ====================================
        int pos_x = 0;
        pos_x = (rd_container->widget.rect.width - (w_main + w_dot + w_sub + w_unit + 11 + 2)) / 2;

        // ================= 主數據 ======================================
        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_main;
        // ================= 主數據 ======================================

        if (dist_m >= 1000){
            // ================= 小數點 =======================
            pos_x += 2;
            Dot_Text5->widget.rect.x = pos_x;
            pos_x += w_dot;
            // ================= 小數點 =======================

            // ================= 副數據 =======================
            SubValue_Text3->widget.rect.x = pos_x;
            pos_x += w_sub;
            // ================= 副數據 =======================
        }

        // ================= 單位 =======================
        pos_x += 11;
        Unit_Text4->widget.rect.x = pos_x;
        // ================= 單位 =======================
    }
}

void set_RidingData_Navigation_LV2(ITUContainer* rd_container, uint16_t dist_m, uint8_t ins_first, uint8_t ins_next, uint8_t sys_unit, uint8_t assist_level, uint8_t lang, uint8_t nav_en) {

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5; 

    ITUContainer *icon64px_Container;
    ITUContainer *icon32px_Container;
    ITUContainer *icon96px_Container;

    ITUText *Description_Texts[MAX_LINES];

    uint16_t integerPart = 0;
    uint16_t decimalPart = 0;

    uint8_t integerPart_str[5];
    uint8_t decimalPart_str[5];

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        icon64px_Container = (ITUContainer*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling;
        icon32px_Container = (ITUContainer*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling;
        icon96px_Container = (ITUContainer*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling;

        // 定位 Description_Texts 
        ITUWidget* node = (ITUWidget*)rd_container->widget.tree.child;
        for (int i = 0; i < MAX_LINES; i++) {
            // 走到第 i 個 sibling
            for (int j = 0; j < 9 + i; j++)
                node = (ITUWidget*)node->tree.sibling;
            Description_Texts[i] = (ITUText*)node;
            node = (ITUWidget*)rd_container->widget.tree.child;
        }

        if (nav_en == 1){
            const char* navigation_string;
            if (ins_first > 0 && ins_first <= 0x25) {
                navigation_string = get_navigation_strings(ins_first - 1)[lang]; // ins_first lang
                Rd_showMultiLinesText(Description_Texts, (char*)navigation_string, 128, 16, 107, 59, 1, ITU_LAYOUT_LEFT);
            }
        }
        else if (nav_en == 0){
            Rd_showMultiLinesText(Description_Texts, (char*)get_str_by_lang("Waiting for navigation...", lang), 128, 16, 107, 59, 1, ITU_LAYOUT_LEFT);
        }

        if (nav_en == 0){ // 導航未啟用 顯示預設圖示 開始 & 結束
            // ======================= Navigation icon96px 大Icon ===================================================
            ituWidgetSetPosition(icon96px_Container, 12 - 5, 64);
            extract_InternalIcon_toContainer_fromSprite_byIndex(icon96px_Container, icon96px_navigation, 2); //  2: navigation_icons_03_startRoute.png
            // ======================= Navigation icon96px 大Icon ===================================================

            // ======================= Navigation icon32px 小Icon ===================================================
             ituWidgetSetPosition(icon32px_Container, 194, 158);
             extract_InternalIcon_toContainer_fromSprite_byIndex(icon32px_Container, icon32px_navigation, 3); //  3: navigation_icons_04_routeFinished_mini.png
             icon32px_Container->widget.alpha = 127;
            // ======================= Navigation icon32px 小Icon ===================================================
        }
        else if (nav_en == 1) {
            // ======================= Navigation icon96px 大Icon ===================================================
            if (ins_first > 0 && ins_first <= 0x25) {
                ituWidgetSetPosition(icon96px_Container, 12 - 5, 64);
                extract_InternalIcon_toContainer_fromSprite_byIndex(icon96px_Container, icon96px_navigation, (ins_first - 1));
            }
            // ======================= Navigation icon96px 大Icon ===================================================

            // ======================= Navigation icon32px 小Icon ===================================================
            if (ins_next > 0 && ins_next <= 0x25) {
                ituWidgetSetPosition(icon32px_Container, 194, 158);
                extract_InternalIcon_toContainer_fromSprite_byIndex(icon32px_Container, icon32px_navigation, (ins_next - 1));
                icon32px_Container->widget.alpha = 127;
            }
            // ======================= Navigation icon32px 小Icon ===================================================
        }

        rd_container->widget.rect.height = 190;  //310 ------------------------------------

        ituWidgetSetVisible(Title_ScrollText1, false);

        // ----------- Then ---------------------
        ituWidgetSetVisible(Title_Text1, true);
        Title_Text1->widget.color = (ITUColor){ 127, 255, 255, 255 };
        ituTextSetFontSize(Title_Text1, 16);
        Title_Text1->widget.rect.height = 20;
        Title_Text1->widget.rect.width = 190;
        Title_Text1->letterSpacing = 0;
        Title_Text1->widget.rect.x = 0;
        Title_Text1->widget.rect.y = 167;
        Title_Text1->layout = ITU_LAYOUT_RIGHT;
        ituTextSetString(Title_Text1, get_str_by_lang("Then", lang));

        // 導航指令距離距離
        if (dist_m < 1000) {
            integerPart = dist_m;
            decimalPart = 0;
        }
        else if (dist_m >= 1000){
            integerPart = dist_m / 1000;
            decimalPart = dist_m % 1000;
        }

        // ================= 主數據 =========================================
        MainValue_Text2->layout = ITU_LAYOUT_LEFT;
        MainValue_Text2->widget.rect.y = 110;
        ituTextSetFontSize(MainValue_Text2, 40);

        // ================= 單位 ====================================
        Unit_Text4->widget.color = (ITUColor){ 255, 255, 255, 255 };
        ituTextSetFontSize(Unit_Text4, 30);
        Unit_Text4->widget.rect.height = 45;
        Unit_Text4->widget.rect.y = 197 - 77;
        Unit_Text4->layout = ITU_LAYOUT_LEFT;

        if (dist_m < 1000 || nav_en == 0) {
            ituTextSetString(Unit_Text4, "m");
        }
        else if (dist_m >= 1000){
            ituTextSetString(Unit_Text4, "km");
        }
        // w_unit = 單位 字串 寬度
        int w_unit = 0; 
        int h_unit = 0; 
        ituFtGetTextDimension(Unit_Text4->string, &w_unit, &h_unit);
        // ================= 單位 ====================================

        // ================= 小數點 & 小數點後之數字 =======================
        // w_dot = 小數 寬度
        int w_dot = 0;
        int h_dot = 0;

        // w_sub = 小數點後數字 寬度
        int w_sub = 0;
        int h_sub = 0;

        if (dist_m < 1000) { // 小於 1公里 直接隱藏 小數點跟小數點後的數字物件
            ituWidgetSetVisible(Dot_Text5, false);
            ituWidgetSetVisible(SubValue_Text3, false);
        }
        else if (dist_m >= 1000){
            if (nav_en == 0){   // 導航未啟用  不顯示小數點 & 後面的小數
                ituWidgetSetVisible(Dot_Text5, false);
                ituWidgetSetVisible(SubValue_Text3, false);
            }
            else if (nav_en == 1){
                // ================= 小數點 =======================
                Dot_Text5->layout = ITU_LAYOUT_LEFT;
                ituTextSetFontSize(Dot_Text5, 30);
                ituTextSetString(Dot_Text5, ".");
                // 計算字串渲染後的長度
                ituFtGetTextDimension(".", &w_dot, &h_dot);
                Dot_Text5->widget.rect.width = w_dot;
                Dot_Text5->widget.rect.height = h_dot + 10; //h_dot
                Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 10;
                ituWidgetSetVisible(Dot_Text5, true);
                // ================= 小數點 =======================

                // ================= 副數據 =======================
                SubValue_Text3->layout = ITU_LAYOUT_LEFT;
                ituTextSetFontSize(SubValue_Text3, 30);
                sprintf(decimalPart_str, "%03d", decimalPart);
                for (int i = 4; i > 0; i--){
                    decimalPart_str[i] = 0x00;
                }
                ituTextSetString(SubValue_Text3, decimalPart_str);
                // 計算字串渲染後的長度
                ituFtGetTextDimension(decimalPart_str, &w_sub, &h_sub);
                SubValue_Text3->widget.rect.width = w_sub + 4;
                SubValue_Text3->widget.rect.height = h_sub + 10; //h_sub ------------------------------------
                SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 10;
                ituWidgetSetVisible(SubValue_Text3, true);
                // ================= 副數據 =======================
            }
        }

        if (nav_en == 0){
            sprintf(integerPart_str, "%s", "--");  // 導航未啟用 顯示 "--"
        } else if (nav_en == 1){
            sprintf(integerPart_str, "%d", integerPart);
        }

        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        int w_main, h_main;
        ituFtGetTextDimension(integerPart_str, &w_main, &h_main);

        MainValue_Text2->widget.rect.width  = 240;
        MainValue_Text2->widget.rect.height = h_main + 10; 
        MainValue_Text2->bgColor.alpha = 1; // 解顯示雜訊 BUG

        // ================= 位置調整 ====================================
        int pos_x = 0;
        int offset = 37;
        pos_x = (rd_container->widget.rect.width - (w_main + w_dot + w_sub + w_unit + 11 + 1)) / 2 + offset;  //置中位置計算

        // ================= 主數據 ======================================
        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_main;
        // ================= 主數據 ======================================

        if (dist_m >= 1000){
            // ================= 小數點 =======================
            pos_x += 1;
            Dot_Text5->widget.rect.x = pos_x;
            pos_x += w_dot;
            // ================= 小數點 =======================

            // ================= 副數據 =======================
            SubValue_Text3->widget.rect.x = pos_x;
            pos_x += w_sub;
            // ================= 副數據 =======================
        }

        // ================= 單位 =======================
        if (nav_en == 0) pos_x += 5;
        if (dist_m < 1000) pos_x += 7;
        Unit_Text4->widget.rect.x = pos_x;
        // ================= 單位 =======================
    }
}

void set_RidingData_Estimated_Distance_of_Arrival(ITUContainer* rd_container, uint32_t dist_100m, uint8_t sys_unit, uint8_t assist_level, uint8_t lang, uint8_t field_num, uint8_t f_idx, uint8_t nav_en) {

    if (rd_container != NULL) {

        if (field_num == 3) {

            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 198;
                set_RidingData_Estimated_Distance_of_Arrival_LV3(rd_container, dist_100m, sys_unit, assist_level, lang, nav_en);
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 198;
                set_RidingData_Estimated_Distance_of_Arrival_LV3(rd_container, dist_100m, sys_unit, assist_level, lang, nav_en);
            }
        }
    }

}


void set_RidingData_Estimated_Distance_of_Arrival_LV3(ITUContainer* rd_container, uint32_t dist_100m, uint8_t sys_unit, uint8_t assist_level, uint8_t lang, uint8_t nav_en) {

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint32_t integerPart = 0;
    uint8_t  decimalPart = 0;

    uint8_t integerPart_str[6];
    uint8_t decimalPart_str[5];

    if (rd_container != NULL) {

        if (sys_unit == 0) {         // Metric    公制 顯示公里 km
            integerPart = dist_100m / 10;
            decimalPart = dist_100m % 10;
        } else if (sys_unit == 1) {  // Imperial  英制  顯示英里 mi
            uint32_t dist_mi_divBy10 = 0;

            dist_mi_divBy10 = (dist_100m * 6214) / 10000;
            integerPart = dist_mi_divBy10 / 10;
            decimalPart = dist_mi_divBy10 % 10;
        }

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.width  = 120;
        rd_container->widget.rect.height = 96;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 16);
        ituTextSetFontSize(&Title_ScrollText1->text, 16);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("EDA", lang));

        Title_Text1->widget.rect.width = 113;
        Title_Text1->widget.rect.x     = 3;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 113;
        Title_ScrollText1->text.widget.rect.x     = 3;
        Title_ScrollText1->text.widget.rect.y     = 0;

        Title_Text1->letterSpacing            = 1; // LV3
        Title_ScrollText1->text.letterSpacing = 1; // LV3

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 ========================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        if (integerPart >= 10000) {
            ituTextSetFontSize(MainValue_Text2, 30);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(MainValue_Text2, 32);
        } else if (integerPart >= 100) {
            ituTextSetFontSize(MainValue_Text2, 40);
        } else {
            ituTextSetFontSize(MainValue_Text2, 50);
        }

        if (nav_en == 0){
            sprintf(integerPart_str, "%s", "--");  // 導航未啟用 顯示 "-"
        } else if (nav_en == 1){
            sprintf(integerPart_str, "%d", integerPart);
        }
        ituTextSetString_SemiBold(MainValue_Text2, integerPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(integerPart_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 5;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 20) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        if (nav_en == 0) pos_x = 27;   // 導航未啟用 顯示 "--" 置中
        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 5;
        // ================= 主數據 ========================================

        // ================= 小數點 =======================
        Dot_Text5->layout = ITU_LAYOUT_CENTER;

        ituTextSetString(Dot_Text5, ".");

        if (integerPart >= 10000) {
            ituTextSetFontSize(Dot_Text5, 25);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(Dot_Text5, 30);
        } else if (integerPart >= 100) {
            ituTextSetFontSize(Dot_Text5, 30);
        } else {
            ituTextSetFontSize(Dot_Text5, 30);
        }

        // 計算字串渲染後的長度
        ituFtGetTextDimension(".", &w_chk, &h_chk);
        Dot_Text5->widget.rect.width  = w_chk;
        Dot_Text5->widget.rect.height = h_chk + 10;

        if (integerPart >= 10000) {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 5;
        }else if (integerPart >= 1000) {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 2;
        } else if (integerPart >= 100) {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 10;
        } else {
            Dot_Text5->widget.rect.y = MainValue_Text2->widget.rect.y + 20;
        }

        Dot_Text5->widget.rect.x = pos_x;
        pos_x += w_chk;

        ituWidgetSetVisible(Dot_Text5, true);

        if (nav_en == 0){
            ituWidgetSetVisible(Dot_Text5, false);  // 導航未啟用 顯示 "--" 不顯示小數點
        }
        // ================= 小數點 =======================

        // ================= 副數據 =======================
        Dot_Text5->layout = ITU_LAYOUT_CENTER;

        if (integerPart >= 10000) {
            ituTextSetFontSize(SubValue_Text3, 25);
        } else if (integerPart >= 1000) {
            ituTextSetFontSize(SubValue_Text3, 30);
        } else if (integerPart >= 100) {
            ituTextSetFontSize(SubValue_Text3, 30);
        } else {
            ituTextSetFontSize(SubValue_Text3, 30);
        }

        sprintf(decimalPart_str, "%d", decimalPart);

        ituTextSetString(SubValue_Text3, decimalPart_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(decimalPart_str, &w_chk, &h_chk);
        SubValue_Text3->widget.rect.width  = w_chk + 4;
        SubValue_Text3->widget.rect.height = h_chk + 10;

        if (integerPart >= 10000) {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 5 - 9;
        }else if (integerPart >= 1000) {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 2 - 9;
        } else if (integerPart >= 100) {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 10 - 9;
        } else {
            SubValue_Text3->widget.rect.y = MainValue_Text2->widget.rect.y + 20 - 9;
        }

        SubValue_Text3->widget.rect.x = pos_x;

        ituWidgetSetVisible(SubValue_Text3, true);

        if (nav_en == 0){
            ituWidgetSetVisible(SubValue_Text3, false);  // 導航未啟用 顯示 "--"  不顯示小數點後面的數字
        }

        pos_x += w_chk + 4;

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;
        SubValue_Text3->widget.rect.x  += offset_x;
        Dot_Text5->widget.rect.x       += offset_x;

        // ================= 單位 =======================
        ituTextSetFontSize(Unit_Text4, 16);
        Unit_Text4->widget.rect.width = 113;
        Unit_Text4->widget.rect.x = 3;
        Unit_Text4->widget.rect.y = 70;

        if (sys_unit == 0) {         // Metric
            ituTextSetString(Unit_Text4, "km");
        } else if (sys_unit == 1) {  // Imperial
            ituTextSetString(Unit_Text4, "mi");
        }

    }
}

void set_RidingData_Estimated_Time_of_Arrival(ITUContainer* rd_container, uint32_t time_minute, uint8_t assist_level, uint8_t lang, uint8_t field_num, uint8_t f_idx, uint8_t nav_en) {

    if (rd_container != NULL) {

        if (field_num == 3) {
            if (f_idx == 1) {
                rd_container->widget.rect.x = 0;
                rd_container->widget.rect.y = 198;
                set_RidingData_Estimated_Time_of_Arrival_LV3(rd_container, time_minute, assist_level, lang, nav_en);
            }
            if (f_idx == 2) {
                rd_container->widget.rect.x = 120;
                rd_container->widget.rect.y = 198;
                set_RidingData_Estimated_Time_of_Arrival_LV3(rd_container, time_minute, assist_level, lang, nav_en);
            }
        }
    }
}



void set_RidingData_Estimated_Time_of_Arrival_LV3(ITUContainer* rd_container, uint32_t time_minute, uint8_t assist_level, uint8_t lang, uint8_t nav_en) {

    ITUScrollText *Title_ScrollText1;

    ITUText *Title_Text1;
    ITUText *MainValue_Text2;
    ITUText *SubValue_Text3;
    ITUText *Unit_Text4;
    ITUText *Dot_Text5;

    uint16_t hourPart   = time_minute / 60;
    uint16_t minutePart = time_minute % 60;

    uint8_t tripTime_str[16];

    if (rd_container != NULL) {

        Title_ScrollText1 = (ITUScrollText*)rd_container->widget.tree.child;

        Title_Text1     = (ITUText*)rd_container->widget.tree.child->sibling;
        MainValue_Text2 = (ITUText*)rd_container->widget.tree.child->sibling->sibling;
        SubValue_Text3  = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling;
        Unit_Text4      = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling;
        Dot_Text5       = (ITUText*)rd_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        rd_container->widget.rect.width  = 120;
        rd_container->widget.rect.height = 96;

        // ================= 標題 =================================================================
        ituTextSetFontSize(Title_Text1, 16);
        ituTextSetFontSize(&Title_ScrollText1->text, 16);

        char text[256];
        sprintf(text, "%s", get_str_by_lang("ETA", lang));

        Title_Text1->widget.rect.width = 113;
        Title_Text1->widget.rect.x     = 3;
        Title_Text1->widget.rect.y     = 0;

        Title_ScrollText1->text.widget.rect.width = 113;
        Title_ScrollText1->text.widget.rect.x     = 3;
        Title_ScrollText1->text.widget.rect.y     = 0;

        // Change Menu Title
        ituTextSetString(Title_Text1, text);
        ituScrollTextSetString(Title_ScrollText1, text);

        Title_Text1->letterSpacing            = 1; // LV3
        Title_ScrollText1->text.letterSpacing = 1; // LV3

        // 計算字串渲染後的長度
        int w_chk, h_chk;
        ituFtGetTextDimension(text, &w_chk, &h_chk);

        if (Title_ScrollText1->text.letterSpacing > 0) {
            // letterSpacing 需要自己補算 加上去
            wchar_t buf[512];
            uint8_t len = mbstowcs(buf, text, strlen(text));     // 計算字元長度 EX: 速度 len = 2
            w_chk += len * Title_ScrollText1->text.letterSpacing;
        }

        Title_Text1->widget.color            = *color_assist[assist_level];
        Title_ScrollText1->text.widget.color = *color_assist[assist_level];

        // 確認標題長度是否過長,如果過長需要啟動 ScrollText
        if (w_chk >= Title_ScrollText1->text.widget.rect.width) { // Show ScrollText

            if (Title_ScrollText1->text.letterSpacing > 0) {  // 如果 letterSpacing > 0,  offsetWidth 需要重新計算
                Title_ScrollText1->offsetWidth = w_chk - Title_ScrollText1->text.widget.rect.width;
            }
            
            Title_ScrollText1->text.layout = ITU_LAYOUT_TOP_LEFT;
            ituWidgetSetVisible(Title_ScrollText1, true);
            ituWidgetSetVisible(Title_Text1, false);

            if (Title_ScrollText1->state == 0) { 
                ituScrollTextSetDelay(Title_ScrollText1, 2, 50);
                Title_ScrollText1->state = 5; //Set SCROLL_RIGHT
            }

        } else {
          ituWidgetSetVisible(Title_ScrollText1, false);
          ituWidgetSetVisible(Title_Text1, true);
        }

        int pos_x = 0;
        // ================= 主數據 ========================================
        MainValue_Text2->layout = ITU_LAYOUT_CENTER;

        if (time_minute >= 600000) {
            ituTextSetFontSize(MainValue_Text2, 25);
        } else if (time_minute >= 60000) {
            ituTextSetFontSize(MainValue_Text2, 28);
        } else if (time_minute >= 6000) {
            ituTextSetFontSize(MainValue_Text2, 33);
        } else {
            ituTextSetFontSize(MainValue_Text2, 38);
        }

        if (nav_en == 0){
            sprintf(tripTime_str, "%s", "--:--");  // 導航未啟用 顯示 "--:--"
        } else if (nav_en == 1){
            sprintf(tripTime_str, "%02d:%02d", hourPart, minutePart);
        }

        ituTextSetString_SemiBold(MainValue_Text2, tripTime_str);

        // 計算字串渲染後的長度
        ituFtGetTextDimension(tripTime_str, &w_chk, &h_chk);
        MainValue_Text2->widget.rect.width  = w_chk + 10;
        MainValue_Text2->widget.rect.height = h_chk + 10;

        // y_pos 置中
        int y_offset = (rd_container->widget.rect.height - h_chk - 20) / 2;
        MainValue_Text2->widget.rect.y = y_offset;

        MainValue_Text2->widget.rect.x = pos_x;
        pos_x += w_chk + 10;
        // ================= 主數據 ========================================

        // ================= 小數點 =======================
        ituWidgetSetVisible(Dot_Text5, false);
        // ================= 小數點 =======================

        // ================= 副數據 =======================
        ituWidgetSetVisible(SubValue_Text3, false);

        // After calculating the total length, align and center the offset X position
        int offset_x = (rd_container->widget.rect.width - pos_x) / 2;
        MainValue_Text2->widget.rect.x += offset_x;

        // ================= 單位 =======================
        ituTextSetFontSize(Unit_Text4, 16);
        Unit_Text4->widget.rect.width = 113;
        Unit_Text4->widget.rect.x = 3;
        Unit_Text4->widget.rect.y = 70;

        ituTextSetString(Unit_Text4, "hours/minute");
    }
}
// ============ Riding Data ==========================================
