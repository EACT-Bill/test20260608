#include <assert.h>
#include "scene.h"

typedef struct{

    ITUContainer  *Pup_Container1;
    ITUBackground *Pup_SubBackground1;
    ITUText       *Pup_Main_Text1;
    ITUText       *Pup_Sub_Text2;
    ITUContainer  *Pup_icon36px_Container;
    ITUScrollText *Pup_Sub_ScrollText2;

    ITUContainer  *Pup_Top_Gradient_Container;
    ITUContainer  *Pup_Down_Gradient_Container;
    ITUText       *Pup_Description_Texts[MAX_LINES];

} Pup_Background_Struct_t;

ITULayer      *Elok_Layer16;
ITUBackground *Elok_Background1;

ITUBackground *Elok_Pup_Background2; // LV1
ITUBackground *Elok_Pup_Background3; // LV2

ITUBackground *Elok_Pup_SubBackground1;

ITUText       *Elok_Pup_Sub_Text2;
ITUText       *Elok_Pup_Main_Text1;
ITUScrollText *Elok_Pup_Sub_ScrollText2;
  
ITUContainer  *Elok_icon128px_Container;     // 用來顯示 Lock
ITUContainer  *Elok_icon128px_Container2;    // 用來顯示 Unlock

ITUContainer  *Elok_Pup_Container1;
ITUContainer  *Elok_Pup_icon36px_Container;
ITUContainer  *Elok_Pup_icon36px_offset_Container;
ITUIcon       *Elok_Pup_icon36px_icon;

ITUContainer *Elok_Pup_Top_Gradient_Container;
ITUContainer *Elok_Pup_Down_Gradient_Container;

ITUContainer  *Elok_Pup_Container2;

static ITUText *Elok_Pup_Description_Texts[MAX_LINES];

static uint8_t elok_hide_delay_cnt = 0;

void get_Pup_Background_struct(ITUBackground *background, Pup_Background_Struct_t* background_struct){

    background_struct->Pup_Container1              = (ITUContainer *)background->icon.widget.tree.child;                                                                       // Elok_Pup_Container1
    background_struct->Pup_SubBackground1          = (ITUBackground*)background->icon.widget.tree.child->child;                                                                //   Elok_Pup_SubBackground1
    background_struct->Pup_Main_Text1              = (ITUText      *)background->icon.widget.tree.child->child->sibling;                                                       //   Elok_Pup_Main_Text1
    background_struct->Pup_Sub_Text2               = (ITUText      *)background->icon.widget.tree.child->child->sibling->sibling;                                              //   Elok_Pup_Sub_Text2
    background_struct->Pup_icon36px_Container      = (ITUContainer *)background->icon.widget.tree.child->child->sibling->sibling->sibling;                                     //   Elok_Pup_icon36px_Container
    background_struct->Pup_Sub_ScrollText2         = (ITUScrollText*)background->icon.widget.tree.child->child->sibling->sibling->sibling->sibling;                            //   Elok_Pup_Sub_ScrollText2
                                                                                                                                                            
    background_struct->Pup_Top_Gradient_Container  = (ITUContainer *)background->icon.widget.tree.child->child->sibling->sibling->sibling->sibling->sibling;                   //   Elok_Pup_Top_Gradient_Container
    background_struct->Pup_Down_Gradient_Container = (ITUContainer *)background->icon.widget.tree.child->child->sibling->sibling->sibling->sibling->sibling->sibling;          //   Elok_Pup_Down_Gradient_Container

    background_struct->Pup_Description_Texts[0]    = (ITUText      *)background->icon.widget.tree.child->child->sibling->sibling->sibling->sibling->sibling->sibling->sibling; //   Elok_Pup_Description_Texts[0]

    for (int i = 1; i < MAX_LINES; i++) {
        background_struct->Pup_Description_Texts[i] = (ITUText*)background_struct->Pup_Description_Texts[i-1]->widget.tree.sibling;
    }
}

static void Elok_Pup_hideMultiLinesText(ITUBackground *background){

    Pup_Background_Struct_t background_struct;
    get_Pup_Background_struct(background, &background_struct);

    // 先把MAX_LINES 個 Text 移動到畫面外
    for (int i = 0; i < MAX_LINES; i++) {
        if (background_struct.Pup_Description_Texts[i]) {
            ituWidgetSetPosition(background_struct.Pup_Description_Texts[i], 240, 320);
        }
    }
}

// ============================ Elok show delay =====================================
uint32_t elok_show_delay_cnt;

uint32_t get_elok_show_delay_cnt(){
    return elok_show_delay_cnt;
}

void set_elok_show_delay_cnt(uint32_t cnt){
    elok_show_delay_cnt = cnt;
    ituWidgetSetPosition(Elok_Background1    , 240, 0); // 先移到畫面外載入外部圖檔
    ituWidgetSetPosition(Elok_Pup_Background2, 240, 0); // 先移到畫面外載入外部圖檔
    ituWidgetSetPosition(Elok_Pup_Background3, 240, 0); // 先移到畫面外載入外部圖檔
}
// ============================ Elok show delay =====================================

void Pup_Background_Release(ITUBackground *background){

    Pup_Background_Struct_t background_struct;
    get_Pup_Background_struct(background, &background_struct);

    destroy_container_icon(background_struct.Pup_Top_Gradient_Container);
    destroy_container_icon(background_struct.Pup_Down_Gradient_Container);
    destroy_container_icon(background_struct.Pup_icon36px_Container);
}

static void Elock_init(){

    if (!Elok_Layer16) {
        Elok_Layer16 = ituSceneFindWidget(&theScene, "Elok_Layer16");
        assert(Elok_Layer16);
    }

    if (!Elok_Background1) {
        Elok_Background1 = ituSceneFindWidget(&theScene, "Elok_Background1");
        assert(Elok_Background1);

        Elok_Background1->icon.widget.color.alpha = 0;   // 將黑色背景設成透明
    }

    if (!Elok_icon128px_Container) {
        Elok_icon128px_Container = ituSceneFindWidget(&theScene, "Elok_icon128px_Container");               // 用來載入 Lock
        assert(Elok_icon128px_Container);
        ituWidgetSetPosition(Elok_icon128px_Container, 240, 320);


        ituContainerClone((ITUWidget*)Elok_icon128px_Container, (ITUWidget**)&Elok_icon128px_Container2);  // 用來載入 Unlock
        ituWidgetSetName(Elok_icon128px_Container2, "Elok_icon128px_Container2");
        ituWidgetAdd(Elok_Background1, Elok_icon128px_Container2);

        ituWidgetSetPosition(Elok_icon128px_Container2, 240, 320);
    }

    if (!Elok_Pup_Main_Text1) {
        Elok_Pup_Main_Text1 = ituSceneFindWidget(&theScene, "Elok_Pup_Main_Text1");
        assert(Elok_Pup_Main_Text1);
    }

    if (!Elok_Pup_Container1) {
        Elok_Pup_Container1 = ituSceneFindWidget(&theScene, "Elok_Pup_Container1");
        assert(Elok_Pup_Container1);
    }

    if (!Elok_Pup_icon36px_Container) {
        Elok_Pup_icon36px_Container = ituSceneFindWidget(&theScene, "Elok_Pup_icon36px_Container");
        assert(Elok_Pup_icon36px_Container);
    }

    if (!Elok_Pup_Background2) {
        Elok_Pup_Background2 = ituSceneFindWidget(&theScene, "Elok_Pup_Background2");
        assert(Elok_Pup_Background2);

        Elok_Pup_Background2->icon.widget.color.alpha = 0;   // 將黑色背景設成透明

        if (!Elok_Pup_Top_Gradient_Container) {
            ituContainerClone((ITUWidget*)Elok_Pup_icon36px_Container, (ITUWidget**)&Elok_Pup_Top_Gradient_Container);
            ituWidgetSetName(Elok_Pup_Top_Gradient_Container, "Elok_Pup_Top_Gradient_Container");
            ituWidgetAdd(Elok_Pup_Container1, Elok_Pup_Top_Gradient_Container);
        }

        if (!Elok_Pup_Down_Gradient_Container) {
            ituContainerClone((ITUWidget*)Elok_Pup_icon36px_Container, (ITUWidget**)&Elok_Pup_Down_Gradient_Container);
            ituWidgetSetName(Elok_Pup_Down_Gradient_Container, "Elok_Pup_Down_Gradient_Container");
            ituWidgetAdd(Elok_Pup_Container1, Elok_Pup_Down_Gradient_Container);
        }

        if (Elok_Pup_Main_Text1) {
            // 先複製 MAX_LINES 個 Text 移動到畫面外
            for (int i = 0; i < MAX_LINES; i++) {
                if (!Elok_Pup_Description_Texts[i]) {
                    uint8_t name[50];
                    sprintf(name, "Elok_Pup_Description_Texts_%d", i);
                    ituTextClone((ITUWidget*)Elok_Pup_Main_Text1, (ITUWidget**)&Elok_Pup_Description_Texts[i]);
                    ituWidgetSetName(Elok_Pup_Description_Texts[i], name);
                    ituWidgetAdd(Elok_Pup_Container1, Elok_Pup_Description_Texts[i]);
                    ituWidgetSetPosition(Elok_Pup_Description_Texts[i], 240, 320);
                    Elok_Pup_Description_Texts[i]->widget.rect.width = 240;
                    ituTextSetFontSize(Elok_Pup_Description_Texts[i],18);
                    Elok_Pup_Description_Texts[i]->layout = ITU_LAYOUT_TOP_LEFT;
                }
            }
        }

        Pup_Background_Struct_t background_struct;
        get_Pup_Background_struct(Elok_Pup_Background2, &background_struct);  // LV1
        ituWidgetSetPosition(background_struct.Pup_Container1, 240, 320);
    }

    if (!Elok_Pup_Background3) {
        ituBackgroundClone((ITUWidget*)Elok_Pup_Background2, (ITUWidget**)&Elok_Pup_Background3);
        ituWidgetSetName(Elok_Pup_Background3, "Elok_Pup_Background3");
        ituWidgetAdd(Elok_Layer16, Elok_Pup_Background3);

        Pup_Background_Struct_t background_struct;
        get_Pup_Background_struct(Elok_Pup_Background3, &background_struct);  // LV2
        ituWidgetSetPosition(background_struct.Pup_Container1, 240, 320);
    }

}

uint16_t Elok_Pup_showMultiLinesText(ITUText** Description_Texts,char* string, uint16_t frame_width, uint8_t font_size, uint8_t pos_x, uint8_t pos_y, uint8_t letterSpacing, ITULayout align) {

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

static void set_fullscreen_elok_popup_description(char* string, ITUBackground *background){

    Pup_Background_Struct_t background_struct;
    get_Pup_Background_struct(background, &background_struct);

    uint8_t font_size = 20;
    uint16_t y_pos    = 224;

    switch (sys_lang) {
    case LANG_PL:
    case LANG_DE:
    case LANG_FR:
    case LANG_ES:
    case LANG_IT:
    case LANG_NL:
    case LANG_JA:
        y_pos = 210;
        break;
    default:
        y_pos = 224;
        break;
    }

    if (sys_lang == LANG_NL) font_size = 17;

    Elok_Pup_showMultiLinesText(background_struct.Pup_Description_Texts, string, 200, font_size, 20, y_pos, 1, ITU_LAYOUT_CENTER);

    ituWidgetSetVisible(background_struct.Pup_Sub_Text2, false);
    ituWidgetSetVisible(background_struct.Pup_Sub_ScrollText2,false);
}

static void set_LV1_elok_layout(ITUBackground *background){

    Elock_init();

    Pup_Background_Struct_t background_struct;
    get_Pup_Background_struct(background, &background_struct);

    destroy_container_icon(background_struct.Pup_Top_Gradient_Container);
    destroy_container_icon(background_struct.Pup_Down_Gradient_Container);
    destroy_container_icon(background_struct.Pup_icon36px_Container);

    background_struct.Pup_Container1->widget.effects[1] = ITU_EFFECT_NONE;
    background_struct.Pup_Container1->widget.effects[2] = ITU_EFFECT_NONE;

    background_struct.Pup_Container1->widget.rect.width  = 240;
    background_struct.Pup_Container1->widget.rect.height = 320;

    background->icon.widget.color.alpha = 0;                  // 將黑色背景設成透明
    background_struct.Pup_Container1->widget.rect.x  = 240;   // 移動到畫面外隱藏
    background_struct.Pup_Container1->widget.rect.y  = 0;

    ituWidgetSetVisible(background_struct.Pup_SubBackground1, false);

    // 主標題
    background_struct.Pup_Main_Text1->widget.rect.y     = 65;
    background_struct.Pup_Main_Text1->widget.rect.x     = 0;
    background_struct.Pup_Main_Text1->widget.rect.width = 240;
    background_struct.Pup_Main_Text1->letterSpacing     = 1;
    background_struct.Pup_Main_Text1->layout = ITU_LAYOUT_CENTER;
    
    ituTextSetString(background_struct.Pup_Main_Text1, get_str_by_lang("WARNING", sys_lang));

    background_struct.Pup_Main_Text1->widget.color = *color_assist[5];
    ituTextSetFontSize(background_struct.Pup_Main_Text1, 20);
    ituWidgetSetVisible(background_struct.Pup_Main_Text1, true);

    // 錯誤內容 layout (短)
    background_struct.Pup_Sub_Text2->widget.rect.y     = 224;
    background_struct.Pup_Sub_Text2->widget.rect.x     = 0;
    background_struct.Pup_Sub_Text2->widget.rect.width = 240;
    background_struct.Pup_Sub_Text2->letterSpacing     = 1;
    background_struct.Pup_Sub_Text2->layout = ITU_LAYOUT_CENTER;

    background_struct.Pup_Sub_Text2->widget.color = (ITUColor){ 0xFF, 255, 255, 255 };
    ituTextSetFontSize(background_struct.Pup_Sub_Text2, 20);
    ituWidgetSetVisible(background_struct.Pup_Sub_Text2, true);

    // 錯誤內容 layout (長)  
    ituWidgetSetPosition(background_struct.Pup_Sub_ScrollText2, 240, 320);
    ituWidgetSetVisible(background_struct.Pup_Sub_ScrollText2, false);

    Elok_Pup_hideMultiLinesText(background);

    // 中間大圖
    background_struct.Pup_icon36px_Container->widget.rect.x = 56;
    background_struct.Pup_icon36px_Container->widget.rect.y = 96;

    //===== 上漸層 =====
    extractIcon_toContainer_fromSprite_byIndex(background_struct.Pup_Top_Gradient_Container, icon_basic, 4);
    background_struct.Pup_Top_Gradient_Container->widget.rect.x = 0;
    background_struct.Pup_Top_Gradient_Container->widget.rect.y = 0;
    background_struct.Pup_Top_Gradient_Container->widget.rect.width = 240;
    background_struct.Pup_Top_Gradient_Container->widget.rect.height = 96;

    //===== 下漸層 =====
    extractIcon_toContainer_fromSprite_byIndex(background_struct.Pup_Down_Gradient_Container, icon_basic, 2);
    background_struct.Pup_Down_Gradient_Container->widget.rect.x = 0;
    background_struct.Pup_Down_Gradient_Container->widget.rect.y = 224;
    background_struct.Pup_Down_Gradient_Container->widget.rect.width = 240;
    background_struct.Pup_Down_Gradient_Container->widget.rect.height = 96;
}

void set_pup_LV1_MotionAlarm_Warning(ITUBackground *background){

    Pup_Background_Struct_t background_struct;
    get_Pup_Background_struct(background, &background_struct);

    set_LV1_elok_layout(background);

    // 中間大圖
    extractIcon_toContainer_fromSprite_byIndex(background_struct.Pup_icon36px_Container, icon128px, 12); //12: icon128px_13-errorLock.png

    // 錯誤內容
    set_fullscreen_elok_popup_description((char*)get_str_by_lang("This eBike is locked. Please unlock before use.", sys_lang), background);
}

void set_pup_LV1_hide(ITUBackground *background){

    Pup_Background_Struct_t background_struct;
    get_Pup_Background_struct(background, &background_struct);

    background->icon.widget.color.alpha = 0;   // 將黑色背景設成透明
    ituWidgetSetPosition(background_struct.Pup_Container1, 240, 0);  // LV1
}

void set_pup_LV1_show(ITUBackground *background){

    Pup_Background_Struct_t background_struct;
    get_Pup_Background_struct(background, &background_struct);

    background->icon.widget.color.alpha = 255;   // 將黑色背景設成透明
    ituWidgetSetPosition(background_struct.Pup_Container1, 0, 0);  // LV1
}

static void set_elok_pup_Description(char* string, ITUBackground *background){

    Pup_Background_Struct_t background_struct;
    get_Pup_Background_struct(background, &background_struct);

    uint16_t textsBottomY;
    uint16_t container_height = 110;
    // 靠左對齊 自動換行
    textsBottomY     = Elok_Pup_showMultiLinesText(background_struct.Pup_Description_Texts, string, 223, 20, 10, 48, 1, ITU_LAYOUT_TOP_LEFT);
    container_height = textsBottomY;

    // 灰色小外框
    //background_struct.Pup_Container1->widget.rect.width           = 240;
    background_struct.Pup_Container1->widget.rect.height          = container_height - 3;
    background_struct.Pup_SubBackground1->icon.widget.rect.height = container_height;
    background_struct.Pup_SubBackground1->icon.widget.flags |= ITU_STRETCH;

    ituWidgetSetVisible(background_struct.Pup_Sub_Text2, false);
    ituWidgetSetVisible(background_struct.Pup_Sub_ScrollText2,false);
}

void set_LV2_elok_layout(ITUBackground *background){

    Elock_init();

    Pup_Background_Struct_t background_struct;
    get_Pup_Background_struct(background, &background_struct);

    destroy_container_icon(background_struct.Pup_Top_Gradient_Container);
    destroy_container_icon(background_struct.Pup_Down_Gradient_Container);
    destroy_container_icon(background_struct.Pup_icon36px_Container);

    background_struct.Pup_Container1->widget.effects[1] = ITU_EFFECT_SCROLL_DOWN_FADE;
    background_struct.Pup_Container1->widget.effects[2] = ITU_EFFECT_SCROLL_UP_FADE;
    background_struct.Pup_Container1->widget.effectSteps = 20;

    background->icon.widget.color.alpha = 0;  // 透明

    ituWidgetSetVisible(background_struct.Pup_SubBackground1, true);

    // 主標題
    background_struct.Pup_Main_Text1->widget.rect.y = 10;
    background_struct.Pup_Main_Text1->widget.rect.x = 48;
    background_struct.Pup_Main_Text1->widget.rect.width = 200;
    background_struct.Pup_Main_Text1->letterSpacing = 1;
    background_struct.Pup_Main_Text1->layout = ITU_LAYOUT_LEFT;

    ituTextSetString(background_struct.Pup_Main_Text1, get_str_by_lang("Incorrect Code", sys_lang));

    background_struct.Pup_Main_Text1->widget.color = (ITUColor){ 0xFF, 0xFF, 0xFF, 0xFF };
    ituTextSetFontSize(background_struct.Pup_Main_Text1, 23);
    ituWidgetSetVisible(background_struct.Pup_Main_Text1, true);

    // 左上角小圖
    background_struct.Pup_icon36px_Container->widget.rect.x = 9;
    background_struct.Pup_icon36px_Container->widget.rect.y = 8;

    background_struct.Pup_Container1->widget.rect.width = 240;
}

void set_pup_LV2_IncorrectCode_Warning(ITUBackground *background){

    Pup_Background_Struct_t background_struct;
    get_Pup_Background_struct(background, &background_struct);

    set_LV2_elok_layout(background);

    // 左上角小圖
    extractIcon_toContainer_fromSprite_byIndex(background_struct.Pup_icon36px_Container, icon36px, 10); // 10: icon36px_11-sys_info.png

    set_elok_pup_Description((char*)get_str_by_lang("After three incorrect unlock attempts, please wait one minute before trying again.", sys_lang), background);
}

void set_pup_LV2_show(ITUBackground *background){

    background->icon.widget.rect.x = 0;

    Pup_Background_Struct_t background_struct;
    get_Pup_Background_struct(background, &background_struct);

    // 移動 至 畫面上方
    uint16_t height = background_struct.Pup_Container1->widget.rect.height;
    ituWidgetSetPosition(background_struct.Pup_Container1, 0, -height);

    background_struct.Pup_Container1->widget.rect.width = 241; // 開始顯示記號
}

void set_pup_LV2_hide(ITUBackground *background){

    Pup_Background_Struct_t background_struct;
    get_Pup_Background_struct(background, &background_struct);

    if (background_struct.Pup_Container1->widget.rect.width == 241)
        background_struct.Pup_Container1->widget.rect.width = 242; // 隱藏記號
}

void set_pup_LV2_reset(ITUBackground *background){

    Pup_Background_Struct_t background_struct;
    get_Pup_Background_struct(background, &background_struct);

    background_struct.Pup_Container1->widget.rect.width = 240;
    ituWidgetSetPosition(background_struct.Pup_Container1, 240, 320);
}

uint8_t Is_Elock_ui_show(){

    Elock_init();
    return ituWidgetIsVisible(Elok_Layer16);
}

void Elok_hide(){

    if (Is_Elock_ui_show() == true) {

        set_pup_LV2_reset(Elok_Pup_Background3); // 移到畫面外

        destroy_container_icon(Elok_icon128px_Container);  // 上鎖
        destroy_container_icon(Elok_icon128px_Container2); // 解鎖
        Pup_Background_Release(Elok_Pup_Background2);      // LV1
        Pup_Background_Release(Elok_Pup_Background3);      // LV2
        ituWidgetSetVisible(Elok_Layer16, false);
    }
}

void Elok_show(){

    if (Is_Elock_ui_show() == false) {
        ituWidgetSetVisible(Elok_Layer16, true);

        destroy_container_icon(Elok_icon128px_Container);  // 上鎖
        destroy_container_icon(Elok_icon128px_Container2); // 解鎖

        // 載入 上鎖Icon & 解鎖Icon
        extractIcon_toContainer_fromSprite_byIndex(Elok_icon128px_Container , icon128px, 1); //  1: icon128px_02-lock.png
        extractIcon_toContainer_fromSprite_byIndex(Elok_icon128px_Container2, icon128px, 2); //  2: icon128px_03-unlock.png 

        // LV1 載入
        Pup_Background_Release(Elok_Pup_Background2);
        set_pup_LV1_MotionAlarm_Warning(Elok_Pup_Background2);

        // LV2 載入
        Pup_Background_Release(Elok_Pup_Background3);
        set_pup_LV2_IncorrectCode_Warning(Elok_Pup_Background3);

        // 預設顯示上鎖
        Elok_Locked_Show();

        set_elok_show_delay_cnt(20);

        elok_hide_delay_cnt = 0; // 呼叫 Elok_show()時, 必須清除hide delay， 否則可能會顯示異常
    }
}

static ITUText *TmplText = NULL;

void Elok_pup_LV2_display_process(ITUBackground *background){

    Pup_Background_Struct_t background_struct;
    get_Pup_Background_struct(background, &background_struct);

    // Pup_Container1 滑下來
    // ----------------------------------------------------------------------
    if (elok_show_delay_cnt == 0) { // 確認外部圖已經載入完成
        if (background_struct.Pup_Container1->widget.rect.width == 241) {
            uint16_t height = background_struct.Pup_Container1->widget.rect.height;
            uint16_t step = background_struct.Pup_Container1->widget.effectSteps;
            int16_t  pos_y = background_struct.Pup_Container1->widget.rect.y;

            if (pos_y < 0) {
                pos_y += (height / step);
                if (pos_y > 0) pos_y = 0;
                ituWidgetSetPosition(background_struct.Pup_Container1, 0, pos_y);
            }
        }
    }
    // ----------------------------------------------------------------------

    // Pup_Container1 滑上去
    // ----------------------------------------------------------------------
    if (background_struct.Pup_Container1->widget.rect.width == 242) {
        uint16_t height = background_struct.Pup_Container1->widget.rect.height;
        uint16_t step   = background_struct.Pup_Container1->widget.effectSteps;
        int16_t  pos_y  = background_struct.Pup_Container1->widget.rect.y;
        
        if (pos_y > -height) {
            pos_y -= (height / step);
            if (pos_y < -height) pos_y = -height;
            ituWidgetSetPosition(background_struct.Pup_Container1, 0, pos_y);
        }
    }
    // ----------------------------------------------------------------------

    // ================= 標題過長改用  Pup_Sub_ScrollText2 ========================
    int w_chk, h_chk;
    char* current_string   = background_struct.Pup_Main_Text1->string;
    if (current_string != NULL) {

        wchar_t current_string_w[512];    // current_string 的 wchar_t容器
        uint8_t letterSpacing = background_struct.Pup_Main_Text1->letterSpacing;

        size_t len = mbstowcs(current_string_w, current_string, strlen(current_string)); // char -> wchar

        // ================== 告知ituFtGetTextDimension()字型大小 ======================
        if (!TmplText) {
            TmplText = malloc(sizeof(ITUText));
            ituTextInit(TmplText);
        }
        
        if (TmplText) {
            ituTextSetFontSize(TmplText, background_struct.Pup_Main_Text1->fontHeight);
            ituTextSetString(TmplText, "-"); 
        }
        // ================== 告知ituFtGetTextDimension()字型大小 ======================

        ituFtGetTextDimension(current_string, &w_chk, &h_chk);

        // xxxxxxxxxxx 加上 letterSpacing 渲染後的寬度 xxxxxxxxxxxxxxx
        if (letterSpacing) {
            for (int i = 0; current_string_w[i] != L'\0'; i++) {
                if (current_string_w[i] == L' ') {
                    w_chk += letterSpacing * 2;
                } else {
                    w_chk += letterSpacing;
                }
            }
        }
        // xxxxxxxxxxx 加上 letterSpacing 渲染後的寬度 xxxxxxxxxxxxxxx
        if (w_chk >= 185) {
            ituWidgetSetVisible(background_struct.Pup_Main_Text1, false);

            background_struct.Pup_Sub_ScrollText2->text.widget.rect.y = 10;
            background_struct.Pup_Sub_ScrollText2->text.widget.rect.x = 48;
            background_struct.Pup_Sub_ScrollText2->text.widget.rect.width = 190;
            background_struct.Pup_Sub_ScrollText2->text.letterSpacing = 0;
            background_struct.Pup_Sub_ScrollText2->text.layout = ITU_LAYOUT_LEFT;

            ituTextSetString(&background_struct.Pup_Sub_ScrollText2->text, current_string);
            ituWidgetSetVisible(background_struct.Pup_Sub_ScrollText2, true);
        }
    }
}

void Elok_Locked_Show(){
    ituWidgetSetPosition(Elok_icon128px_Container , 56, 96);   // Lock
    ituWidgetSetPosition(Elok_icon128px_Container2, 240, 320); // Unlock
}

void Elok_Unlock_Show(){
    ituWidgetSetPosition(Elok_icon128px_Container , 240, 320);  // Lock
    ituWidgetSetPosition(Elok_icon128px_Container2, 56, 96);    // Unlock
}

void Elok_Motion_Alarm_Show(){
    set_pup_LV1_show(Elok_Pup_Background2);
}

void Elok_Motion_Alarm_Hide(){
    set_pup_LV1_hide(Elok_Pup_Background2);
}

void Elok_Incorrect_PIN_Show(){
    set_pup_LV2_show(Elok_Pup_Background3);
}

void Elok_Incorrect_PIN_Hide(){
    set_pup_LV2_hide(Elok_Pup_Background3);
}

void Elok_Incorrect_PIN_Reset(){
    set_pup_LV2_reset(Elok_Pup_Background3); // 直接移到畫面外
}

void Elok_hide_with_delay(uint8_t delay){

    if (delay > 0) elok_hide_delay_cnt = delay;
    else { 
        Elok_hide(); 
        elok_hide_delay_cnt = 0;
    }
}

void Elok_hide_delay_process(){

    if (elok_hide_delay_cnt > 0){
        if (elok_hide_delay_cnt == 1) {
            if (Is_Elock_ui_show()) Elok_hide();
        }
        elok_hide_delay_cnt--;
    }
}

void Elok_ui_process(){

    if (Is_Elock_ui_show() == true) {

        Elok_pup_LV2_display_process(Elok_Pup_Background3);

        // 延遲顯示 等待外部圖檔載入
        if (elok_show_delay_cnt > 0) {
            if (elok_show_delay_cnt == 1) {
                ituWidgetSetPosition(Elok_Background1, 0, 0);
                ituWidgetSetPosition(Elok_Pup_Background2, 0, 0);  // LV1
                ituWidgetSetPosition(Elok_Pup_Background3, 0, 0);  // LV2
            }
            elok_show_delay_cnt--;
        }
    }
}
