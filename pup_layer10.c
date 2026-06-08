#include <assert.h>
#include "scene.h"
#include <pthread.h>

// ============ Pop Up ================================================
ITULayer      *Pup_Layer10;
ITUBackground *Pup_Background1;

ITUContainer  *Pup_Container;
ITUBackground *Pup_SubBackground1;

ITUContainer *Pup_icon36px_Container;
ITUContainer *Pup_icon36px_offset_Container;
ITUIcon      *Pup_icon36px_icon;

ITUContainer *Pup_Top_Gradient_Container;
ITUContainer *Pup_Down_Gradient_Container;

ITUText *Pup_Sub_Text2;
ITUText *Pup_Main_Text1;
ITUText *Pup_Sub_Text3;

ITUTextBox *Pup_TextBox1;

ITUScrollText *Pup_Sub_ScrollText2;

ITUText      *Pup_Description_Texts[MAX_LINES];

uint8_t p_lang = LANG_EN; // LANG_ZH

uint8_t pup_show;
uint8_t pup_show_delay;

void popup_ui_show_timeout_reset(uint16_t time);

uint8_t Is_Pup_Container_ui_show(){ // 確認 Pop up畫面顯示中

    if (!Pup_Container) {
        Pup_Container = ituSceneFindWidget(&theScene, "Pup_Container");
        assert(Pup_Container);
    }

    return ituWidgetIsVisible(Pup_Container);
}

void Hide_Pup_TextBox1_DescriptionBlock(){

    // ==================  文字敘述區塊 =============================================
    ituWidgetSetPosition(Pup_TextBox1, 240, 320);
    // ==================  文字敘述區塊 =============================================
}

uint16_t Pup_showMultiLinesText(ITUText** Description_Texts,char* string, uint16_t frame_width, uint8_t font_size, uint8_t pos_x, uint8_t pos_y, uint8_t letterSpacing, ITULayout align) {

    MultiTextBuffer_t multi_textbuf;
    uint16_t textsBottomY;

    splitTextStringToMultiTextBufferByWidth((char*)string, frame_width, font_size, &multi_textbuf, letterSpacing);

    Hide_Pup_TextBox1_DescriptionBlock();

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

void Pup_hideMultiLinesText(){
    // 先把9個 Text 移動到畫面外
    for (int i = 0; i < MAX_LINES; i++) {
        if (Pup_Description_Texts[i]) {
            ituWidgetSetPosition(Pup_Description_Texts[i], 240, 320);
        }
    }
}


void Pup_Layer_init(){

    if (!Pup_Layer10) {
        Pup_Layer10 = ituSceneFindWidget(&theScene, "Pup_Layer10");
        assert(Pup_Layer10);
    }

    if (!Pup_Background1) {
        Pup_Background1 = ituSceneFindWidget(&theScene, "Pup_Background1");
        assert(Pup_Background1);

        Pup_Background1->icon.widget.color.alpha = 0;  // 將背景設成100%透明
    }

    if (!Pup_Container) {
        Pup_Container = ituSceneFindWidget(&theScene, "Pup_Container");
        assert(Pup_Container);
    }

    if (!Pup_SubBackground1) {
        Pup_SubBackground1 = ituSceneFindWidget(&theScene, "Pup_SubBackground1");
        assert(Pup_SubBackground1);

        Pup_SubBackground1->icon.widget.flags |= ITU_STRETCH;
    }

    if (!Pup_Main_Text1) {
        Pup_Main_Text1 = ituSceneFindWidget(&theScene, "Pup_Main_Text1");
        assert(Pup_Main_Text1);
    }

    if (Pup_Main_Text1) {
        // 先複製9個 Text 移動到畫面外
        for (int i = 0; i < MAX_LINES; i++) {
            if (!Pup_Description_Texts[i]) {
                uint8_t name[50];
                sprintf(name, "Pup_Description_Texts_%d", i);
                ituTextClone((ITUWidget*)Pup_Main_Text1, (ITUWidget**)&Pup_Description_Texts[i]);
                ituWidgetSetName(Pup_Description_Texts[i], name);
                ituWidgetAdd(Pup_Container, Pup_Description_Texts[i]);
                ituWidgetSetPosition(Pup_Description_Texts[i], 240, 320);
                Pup_Description_Texts[i]->widget.rect.width = 240;
                ituTextSetFontSize(Pup_Description_Texts[i],18);
                Pup_Description_Texts[i]->layout = ITU_LAYOUT_TOP_LEFT;
            }
        }
    }

    if (!Pup_Sub_Text2) {
        Pup_Sub_Text2 = ituSceneFindWidget(&theScene, "Pup_Sub_Text2");
        assert(Pup_Sub_Text2);

        //==================== 複製一個  Pup_Sub_Text2 -> Pup_Sub_Text3 ==========================
        ituTextClone((ITUWidget*)Pup_Sub_Text2, (ITUWidget**)&Pup_Sub_Text3);
        ituWidgetSetName(Pup_Sub_Text3, "Pup_Sub_Text3");
        ituWidgetAdd(Pup_Container, Pup_Sub_Text3);

        ituWidgetSetPosition(Pup_Sub_Text3, 240, 320);
        ituWidgetSetVisible(Pup_Sub_Text3, false);
    }

    if (!Pup_icon36px_Container) {
        Pup_icon36px_Container = ituSceneFindWidget(&theScene, "Pup_icon36px_Container");
        assert(Pup_icon36px_Container);
    }

    if (!Pup_Top_Gradient_Container) {
        ituIconClone((ITUWidget*)Pup_icon36px_Container, (ITUWidget**)&Pup_Top_Gradient_Container);
        ituWidgetSetName(Pup_Top_Gradient_Container, "Pup_Top_Gradient_Container");
        ituWidgetAdd(Pup_Container, Pup_Top_Gradient_Container);

        ituWidgetToTop(Pup_Top_Gradient_Container);
    }

    if (!Pup_Down_Gradient_Container) {
        ituIconClone((ITUWidget*)Pup_icon36px_Container, (ITUWidget**)&Pup_Down_Gradient_Container);
        ituWidgetSetName(Pup_Down_Gradient_Container, "Pup_Top_Gradient_Container");
        ituWidgetAdd(Pup_Container, Pup_Down_Gradient_Container);

        ituWidgetToTop(Pup_Down_Gradient_Container);
    }

    if (!Pup_icon36px_icon) {
        Pup_icon36px_icon = ituSceneFindWidget(&theScene, "Pup_icon36px_icon");
        assert(Pup_icon36px_icon);
    }

    if (!Pup_TextBox1) {
        Pup_TextBox1 = ituSceneFindWidget(&theScene, "Pup_TextBox1");
        assert(Pup_TextBox1);
        Pup_TextBox1->text.bgColor.alpha = 0;
    }

    if (!Pup_Sub_ScrollText2) {
        Pup_Sub_ScrollText2 = ituSceneFindWidget(&theScene, "Pup_Sub_ScrollText2");
        assert(Pup_Sub_ScrollText2);
    }
}

// ============================ Pop up FIFO =======================================
PopUp_Event_t current_evt;

PopUp_Event_t* get_CurrentPupEvt(){
    return &current_evt;
}

pthread_mutex_t pup_fifo_mutex = PTHREAD_MUTEX_INITIALIZER;

// Pop up Event FIFO Instance define
static POPUP_FIFO_t pupEvtFifo = { 0 };

// Checks if a Pop Up FIFO is Full.
static int isFull(POPUP_FIFO_t *fifo) {
    return fifo->count == PUP_EVT_FIFO_SIZE;
}

// Checks if a Pop Up FIFO is Empty.
static int isEmpty(POPUP_FIFO_t *fifo) {
    return fifo->count == 0;
}

// Pop Up Event FIFO Initial
void initPopUpEvtFIFO() {

    pupEvtFifo.front = 0;
    pupEvtFifo.rear = -1;
    pupEvtFifo.count = 0;
}

// Flag to indicate if an enqueue operation is in progress
static uint8_t enqueue_in_progress = 0;

// Pop Up Event FIFO Enqueue
void enqueue_PupEvt(PopUp_Event_t evt) {

    static uint8_t full_state;  // (0: Not Full, 1: Full)

    pthread_mutex_lock(&pup_fifo_mutex);

    if (!isFull(&pupEvtFifo)) {
        pupEvtFifo.rear = (pupEvtFifo.rear + 1) % PUP_EVT_FIFO_SIZE;
        memcpy(&pupEvtFifo.arr[pupEvtFifo.rear], &evt, sizeof(PopUp_Event_t));
        pupEvtFifo.count++;
        full_state = 0;
    } else {
        if (full_state == 0) {
            full_state = 1;
            //printf("Pop Up FIFO is full, enqueue operation failed.\n");
        }
    }

    pthread_mutex_unlock(&pup_fifo_mutex);
}

// Pop Up Event FIFO Dequeue
PopUp_Event_t dequeue_PupEvt() {

    static uint8_t empty_state;  // (0: Not Empty, 1: Empty)
    PopUp_Event_t ret = {0};

    pthread_mutex_lock(&pup_fifo_mutex);

    if (!isEmpty(&pupEvtFifo)) {
        memcpy(&ret, &pupEvtFifo.arr[pupEvtFifo.front], sizeof(PopUp_Event_t));
        pupEvtFifo.front = (pupEvtFifo.front + 1) % PUP_EVT_FIFO_SIZE;
        pupEvtFifo.count--;
        empty_state = 0;
    } else {
        if (empty_state == 0) {
            empty_state = 1;
            //printf("Pop Up FIFO is empty, dequeue operation failed.\n");
        }
    }

    pthread_mutex_unlock(&pup_fifo_mutex);

    return ret;
}
// ============================ Pop up FIFO =======================================


// ================================================== Level 1 =================================================================================

void set_LV1_layout(){

    Pup_Layer_init();

    destroy_container_icon(Pup_Top_Gradient_Container);
    destroy_container_icon(Pup_Down_Gradient_Container);
    destroy_container_icon(Pup_icon36px_Container);

    Pup_Container->widget.effects[1] = ITU_EFFECT_NONE;
    Pup_Container->widget.effects[2] = ITU_EFFECT_NONE;

    Pup_Background1->icon.widget.color.alpha = 255;  // 取消透明

    Pup_Container->widget.rect.width  = 240;
    Pup_Container->widget.rect.height = 320;

    ituWidgetSetVisible(Pup_SubBackground1, false);

    // 主標題
    Pup_Main_Text1->widget.rect.y     = 65;
    Pup_Main_Text1->widget.rect.x     = 0;
    Pup_Main_Text1->widget.rect.width = 240;
    Pup_Main_Text1->letterSpacing     = 1;
    Pup_Main_Text1->layout = ITU_LAYOUT_CENTER;
    
    ituTextSetString(Pup_Main_Text1, get_str_by_lang("WARNING", p_lang));

    Pup_Main_Text1->widget.color = *color_assist[5];
    ituTextSetFontSize(Pup_Main_Text1, 20);
    ituWidgetSetVisible(Pup_Main_Text1, true);

    // 錯誤內容 layout (短)
    Pup_Sub_Text2->widget.rect.y     = 224;
    Pup_Sub_Text2->widget.rect.x     = 0;
    Pup_Sub_Text2->widget.rect.width = 240;
    Pup_Sub_Text2->letterSpacing     = 1;
    Pup_Sub_Text2->layout = ITU_LAYOUT_CENTER;

    Pup_Sub_Text2->widget.color = (ITUColor){ 0xFF, 255, 255, 255 };
    ituTextSetFontSize(Pup_Sub_Text2, 20);
    ituWidgetSetVisible(Pup_Sub_Text2, true);

    // 錯誤內容 layout (長)  Pup_Sub_ScrollText2
    ituWidgetSetPosition(Pup_Sub_ScrollText2, 240, 320);
    ituWidgetSetVisible(Pup_Sub_ScrollText2, false);

    // 錯誤代碼 [CODE %02X] Pup_Sub_Text3
    ituWidgetSetPosition(Pup_Sub_Text3, 240, 320);
    ituWidgetSetVisible(Pup_Sub_Text3, false);

    // 錯誤內容 (多行)
    ituWidgetSetPosition(Pup_TextBox1, 240, 320);
    ituWidgetSetVisible(Pup_TextBox1, false);
    Pup_hideMultiLinesText();

    // 中間大圖
    Pup_icon36px_Container->widget.rect.x = 56;
    Pup_icon36px_Container->widget.rect.y = 96;

    //===== 上漸層 =====
    extractIcon_toContainer_fromSprite_byIndex(Pup_Top_Gradient_Container, icon_basic, 4);

    Pup_Top_Gradient_Container->widget.rect.x = 0;
    Pup_Top_Gradient_Container->widget.rect.y = 0;

    Pup_Top_Gradient_Container->widget.rect.width = 240;
    Pup_Top_Gradient_Container->widget.rect.height = 96;

    //===== 下漸層 =====
    extractIcon_toContainer_fromSprite_byIndex(Pup_Down_Gradient_Container, icon_basic, 2);

    Pup_Down_Gradient_Container->widget.rect.x = 0;
    Pup_Down_Gradient_Container->widget.rect.y = 224;

    Pup_Down_Gradient_Container->widget.rect.width = 240;
    Pup_Down_Gradient_Container->widget.rect.height = 96;

    popup_ui_show_timeout_reset(0);  // 不透過time out隱藏

    pup_show_delay = 25;
}

void set_pup_FullScreen_Description(char* string, uint8_t multi_line){

    if (multi_line == false) {

        // 錯誤內容 layout  (短)
        Pup_Sub_Text2->widget.rect.y     = 224;
        Pup_Sub_Text2->widget.rect.x     = 0;
        Pup_Sub_Text2->widget.rect.width = 240;
        Pup_Sub_Text2->letterSpacing     = 1;
        Pup_Sub_Text2->layout = ITU_LAYOUT_CENTER;
        ituTextSetFontSize(Pup_Sub_Text2, 20);
        Pup_Sub_Text2->widget.color = (ITUColor){ 0xFF, 255, 255, 255 };
        ituTextSetString(Pup_Sub_Text2, string);

        // 錯誤內容 layout (長)  Pup_Sub_ScrollText2
        Pup_Sub_ScrollText2->text.widget.rect.y     = 224;
        Pup_Sub_ScrollText2->text.widget.rect.x     = 20;
        Pup_Sub_ScrollText2->text.widget.rect.width = 200;
        Pup_Sub_ScrollText2->text.letterSpacing     = 0;
        Pup_Sub_ScrollText2->text.layout = ITU_LAYOUT_MIDDLE_LEFT;
        ituTextSetFontSize(&Pup_Sub_ScrollText2->text, 20);
        Pup_Sub_ScrollText2->text.widget.color = (ITUColor){ 0xFF, 255, 255, 255 };
        ituTextSetString(&Pup_Sub_ScrollText2->text, string);

        // 確認標題長度是否過長,如果過常需要啟動 ScrollText
        int w_chk, h_chk;
        ituFtGetTextDimension(string, &w_chk, &h_chk);

        if (w_chk >= Pup_Sub_ScrollText2->text.widget.rect.width) { // Show ScrollText
            ituWidgetSetVisible(Pup_Sub_ScrollText2, true);
            ituWidgetSetVisible(Pup_Sub_Text2, false);
        } else {
            ituWidgetSetVisible(Pup_Sub_ScrollText2, false);
            ituWidgetSetVisible(Pup_Sub_Text2, true);
        }

         // 錯誤內容 (多行)
         ituWidgetSetPosition(Pup_TextBox1, 240, 320);
         ituWidgetSetVisible(Pup_TextBox1, false);
         Pup_hideMultiLinesText();
    }

    else if (multi_line == true) {

        // 錯誤內容 layout  (短)
        Pup_Sub_Text2->widget.rect.y     = 224;
        Pup_Sub_Text2->widget.rect.x     = 0;
        Pup_Sub_Text2->widget.rect.width = 240;
        Pup_Sub_Text2->letterSpacing     = 1;
        Pup_Sub_Text2->layout = ITU_LAYOUT_CENTER;
        ituTextSetFontSize(Pup_Sub_Text2, 20);
        Pup_Sub_Text2->widget.color = (ITUColor){ 0xFF, 255, 255, 255 };
        ituTextSetString(Pup_Sub_Text2, string);

        // 錯誤內容 layout (多行)
        ituWidgetSetPosition(Pup_TextBox1, 10, 224);
        Pup_TextBox1->text.widget.rect.width  = 220;
        Pup_TextBox1->text.widget.rect.height = 140;
        
        ituTextSetFontSize(&Pup_TextBox1->text, 20);
        ituTextBoxSetString(Pup_TextBox1, string);
        Pup_TextBox1->text.widget.color = (ITUColor){ 0xFF, 255, 255, 255 };
        Pup_TextBox1->text.letterSpacing = 1;
        Pup_TextBox1->lineHeight = 21;

        // 確認標題長度是否過長,如果過常需要啟動 Multi TextBox
        int w_chk, h_chk;
        ituFtGetTextDimension(string, &w_chk, &h_chk);

        if (w_chk >= Pup_TextBox1->text.widget.rect.width) { // Show Multi TextBox
            ituWidgetSetVisible(Pup_TextBox1, true);
            ituWidgetSetVisible(Pup_Sub_Text2, false);
        } else {
            ituWidgetSetVisible(Pup_TextBox1, false);
            ituWidgetSetVisible(Pup_Sub_Text2, true);
            Pup_hideMultiLinesText();
        }
    }
}

void set_fullscreen_popup_description(char* string){

    Pup_showMultiLinesText(Pup_Description_Texts, string, 200, 20, 20, 224, 1, ITU_LAYOUT_CENTER);

    ituWidgetSetVisible(Pup_Sub_Text2, false);
    ituWidgetSetVisible(Pup_Sub_Text3,false);
    ituWidgetSetVisible(Pup_TextBox1,false);
    ituWidgetSetVisible(Pup_Sub_ScrollText2,false);
}

void set_fullscreen_popup_description_with_code(char* string, uint16_t code){

    uint16_t textsBottomY;
    textsBottomY = Pup_showMultiLinesText(Pup_Description_Texts, string, 200, 20, 20, 224, 1, ITU_LAYOUT_CENTER);

    ituWidgetSetVisible(Pup_Sub_Text2, false);
    ituWidgetSetVisible(Pup_TextBox1,false);
    ituWidgetSetVisible(Pup_Sub_ScrollText2,false);

    // 顯示 Error Code [CODE %X]
    Pup_Sub_Text3->widget.rect.y     = textsBottomY - 12;
    Pup_Sub_Text3->widget.rect.x     = 0;
    Pup_Sub_Text3->widget.rect.width = 240;
    Pup_Sub_Text3->letterSpacing     = 1;
    Pup_Sub_Text3->layout = ITU_LAYOUT_CENTER;
    ituTextSetFontSize(Pup_Sub_Text3, 20);
    Pup_Sub_Text3->widget.color = (ITUColor){ 0xFF, 255, 255, 255 };

    uint8_t err_str[30];
    sprintf(err_str, "[CODE %02X]", code);
    ituTextSetString(Pup_Sub_Text3, err_str);
    ituWidgetSetVisible(Pup_Sub_Text3, true);
}

void set_pup_Description(char* string){

    uint16_t textsBottomY;
    uint16_t container_height = 110;
    // 靠左對齊 自動換行
    textsBottomY     = Pup_showMultiLinesText(Pup_Description_Texts, string, 223, 20, 10, 48, 1, ITU_LAYOUT_TOP_LEFT);
    container_height = textsBottomY;

    // 灰色小外框
    Pup_Container->widget.rect.width            = 240;
    Pup_Container->widget.rect.height           = container_height;
    Pup_SubBackground1->icon.widget.rect.height = container_height;

    ituWidgetSetVisible(Pup_Sub_Text2, false);
    ituWidgetSetVisible(Pup_Sub_Text3,false);
    ituWidgetSetVisible(Pup_Sub_ScrollText2,false);
    ituWidgetSetVisible(Pup_TextBox1,false);
}

void set_pup_FullScreen_ErrCode(uint16_t err_code){

    Pup_Sub_Text3->widget.rect.y     = 224 +25;
    Pup_Sub_Text3->widget.rect.x     = 0;
    Pup_Sub_Text3->widget.rect.width = 240;
    Pup_Sub_Text3->letterSpacing     = 1;
    Pup_Sub_Text3->layout = ITU_LAYOUT_CENTER;
    ituTextSetFontSize(Pup_Sub_Text3, 20);
    Pup_Sub_Text3->widget.color = (ITUColor){ 0xFF, 255, 255, 255 };

    uint8_t err_str[30];
    sprintf(err_str, "[CODE %02X]", err_code);
    ituTextSetString(Pup_Sub_Text3, err_str);
    ituWidgetSetVisible(Pup_Sub_Text3, true);
}

void set_pup_LV1_SyncDrive_Warning(uint16_t err_code){

    set_LV1_layout();

    // 中間大圖
    extractIcon_toContainer_fromSprite_byIndex(Pup_icon36px_Container, icon128px, 8);

    // 錯誤內容
    set_fullscreen_popup_description_with_code((char*)get_str_by_lang("MOTOR ERROR", p_lang), err_code);
}

void set_pup_LV1_Energypak_Warning(uint16_t err_code){

    set_LV1_layout();

    // 中間大圖
    extractIcon_toContainer_fromSprite_byIndex(Pup_icon36px_Container, icon128px, 8);

    // 錯誤內容
    set_fullscreen_popup_description_with_code((char*)get_str_by_lang("BATTERY ERROR", p_lang), err_code);
}

void set_pup_LV1_Comm_Warning(uint16_t err_code){

    set_LV1_layout();

    // 中間大圖
    extractIcon_toContainer_fromSprite_byIndex(Pup_icon36px_Container, icon128px, 8);

    // 錯誤內容
    set_fullscreen_popup_description_with_code((char*)get_str_by_lang("COMMUNICATION ERROR", p_lang), err_code);
}

void set_pup_LV1_Light_Warning(uint16_t err_code){

    set_LV1_layout();

    // 中間大圖
    extractIcon_toContainer_fromSprite_byIndex(Pup_icon36px_Container, icon128px, 8);

    // 錯誤內容
    set_fullscreen_popup_description_with_code((char*)get_str_by_lang("LIGHT ERROR", p_lang), err_code);
}

void set_pup_LV1_RideControl_Warning(uint16_t err_code){

    set_LV1_layout();

    // 中間大圖
    extractIcon_toContainer_fromSprite_byIndex(Pup_icon36px_Container, icon128px, 8);

    // 錯誤內容
    set_fullscreen_popup_description_with_code((char*)get_str_by_lang("CONTROLLER ERROR", p_lang), err_code);
}

void set_pup_LV1_RideDash_Warning(uint16_t err_code){

    set_LV1_layout();

    // 中間大圖
    extractIcon_toContainer_fromSprite_byIndex(Pup_icon36px_Container, icon128px, 8);

    // 錯誤內容
    set_fullscreen_popup_description_with_code((char*)get_str_by_lang("DISPLAY ERROR", p_lang), err_code);
}

void set_pup_LV1_FrontTPMS_rapid_deflation(){

    set_LV1_layout();

    // 中間大圖
    extractIcon_toContainer_fromSprite_byIndex(Pup_icon36px_Container, icon128px, 8);

    // 錯誤內容
    set_fullscreen_popup_description((char*)get_str_by_lang("FLAT FRONT TIRE", p_lang));
}

void set_pup_LV1_RearTPMS_rapid_deflation(){

    set_LV1_layout();

    // 中間大圖
    extractIcon_toContainer_fromSprite_byIndex(Pup_icon36px_Container, icon128px, 8);

    // 錯誤內容
    set_fullscreen_popup_description((char*)get_str_by_lang("FLAT REAR TIRE", p_lang));
}

void set_pup_LV1_RemainTrialRide_Warning(uint8_t remain_km){

    set_LV1_layout();

    // 中間大圖
    extractIcon_toContainer_fromSprite_byIndex(Pup_icon36px_Container, icon128px, 8);

    // 錯誤內容
    char content[300];

    sprintf(content, get_str_by_lang("Trial ride has %d km remaining, please complete the service platform registration.", p_lang), remain_km);
    
    set_fullscreen_popup_description((char*)content);
}

void set_pup_LV1_TrialExpired_Warning(){

    set_LV1_layout();

    // 中間大圖
    extractIcon_toContainer_fromSprite_byIndex(Pup_icon36px_Container, icon128px, 8);

    // 錯誤內容
    set_fullscreen_popup_description((char*)get_str_by_lang("Trial expired, eBike in off mode. Please complete service platform registration.", p_lang));
}

void set_LV1_FMN_layout(){

    Pup_Layer_init();

    destroy_container_icon(Pup_Top_Gradient_Container);
    destroy_container_icon(Pup_Down_Gradient_Container);
    destroy_container_icon(Pup_icon36px_Container);

    Pup_Container->widget.effects[1] = ITU_EFFECT_SCROLL_DOWN_FADE;
    Pup_Container->widget.effects[2] = ITU_EFFECT_SCROLL_UP_FADE;
    Pup_Container->widget.effectSteps = 20;

    Pup_Background1->icon.widget.color.alpha = 0;  // 透明

    ituWidgetSetVisible(Pup_SubBackground1, true);

    // 主標題
    Pup_Main_Text1->widget.rect.y = 10;
    Pup_Main_Text1->widget.rect.x = 48;
    Pup_Main_Text1->widget.rect.width = 200;
    Pup_Main_Text1->letterSpacing = 1;
    Pup_Main_Text1->layout = ITU_LAYOUT_LEFT;

    ituTextSetString(Pup_Main_Text1, get_str_by_lang("Find My network", p_lang));

    Pup_Main_Text1->widget.color = (ITUColor){ 0xFF, 0xFF, 0xFF, 0xFF };
    ituTextSetFontSize(Pup_Main_Text1, 23);
    ituWidgetSetVisible(Pup_Main_Text1, true);

    // 左上角小圖
    Pup_icon36px_Container->widget.rect.x = 9;
    Pup_icon36px_Container->widget.rect.y = 8;

    popup_ui_show_timeout_reset(0);  // 不透過time out隱藏

    pup_show_delay = 25;
}

void set_pup_LV1_FMN_Pairing_Enable(){

    set_LV1_FMN_layout();

    // 左上角小圖
    extractIcon_toContainer_fromSprite_byIndex(Pup_icon36px_Container, icon36px, 17);

    // 描述內容
    set_pup_Description((char*)get_str_by_lang("Pairing enabled.", p_lang));
}


void set_pup_LV1_FMN_Function_Disable_Check(){

    set_LV1_FMN_layout();

    // 左上角小圖
    extractIcon_toContainer_fromSprite_byIndex(Pup_icon36px_Container, icon36px, 12);

    // 描述內容
    set_pup_Description((char*)get_str_by_lang("Disable Find My network? Short press the power button to confirm.", p_lang));

    popup_ui_show_timeout_reset(295);  // 5 second
}

void set_pup_LV1_FMN_Function_Disable(){

    set_LV1_FMN_layout();

    // 左上角小圖
    extractIcon_toContainer_fromSprite_byIndex(Pup_icon36px_Container, icon36px, 17);

    // 描述內容
    set_pup_Description((char*)get_str_by_lang("Function disabled.", p_lang));
}

void set_pup_LV1_FMN_Function_Enable_Check(){

    set_LV1_FMN_layout();

    // 左上角小圖
    extractIcon_toContainer_fromSprite_byIndex(Pup_icon36px_Container, icon36px, 12);

    // 描述內容
    set_pup_Description((char*)get_str_by_lang("Enable Find My network? Short press the power button to confirm.", p_lang));

    popup_ui_show_timeout_reset(295);  // 5 second
}

void set_pup_LV1_FMN_Function_Enable(){

    set_LV1_FMN_layout();

    // 左上角小圖
    extractIcon_toContainer_fromSprite_byIndex(Pup_icon36px_Container, icon36px, 17);

    // 描述內容
    set_pup_Description((char*)get_str_by_lang("Function enabled.", p_lang));
}

void set_pup_LV1_FMN_Show_SerialNumber(uint8_t* sn){

    set_LV1_FMN_layout();

    // 左上角小圖
    extractIcon_toContainer_fromSprite_byIndex(Pup_icon36px_Container, icon36px, 17);

    // 描述內容
    char content[300];
    if (sn != NULL) {
        sprintf(content, get_str_by_lang("Serial number: %s", p_lang), sn);
    } else {
        sprintf(content, get_str_by_lang("Serial number: %s", p_lang), "NULL");
    }
    set_pup_Description(content);
}

void set_pup_LV1_FMN_Reset_Success_Check(){

    set_LV1_FMN_layout();

    // 左上角小圖
    extractIcon_toContainer_fromSprite_byIndex(Pup_icon36px_Container, icon36px, 12);

    // 描述內容
    set_pup_Description((char*)get_str_by_lang("After reset, this bike will not be identified by the paired device. Short press the power button to confirm.", p_lang));

    popup_ui_show_timeout_reset(295);  // 5 second
}

void set_pup_LV1_FMN_Reset_Success(){

    set_LV1_FMN_layout();

    // 左上角小圖
    extractIcon_toContainer_fromSprite_byIndex(Pup_icon36px_Container, icon36px, 17);

    // 描述內容
    set_pup_Description((char*)get_str_by_lang("Reset successful!", p_lang));
}
// ================================================== Level 1 =================================================================================

// ================================================== Level 2 =================================================================================
void set_LV2_layout(){

    Pup_Layer_init();

    destroy_container_icon(Pup_Top_Gradient_Container);
    destroy_container_icon(Pup_Down_Gradient_Container);
    destroy_container_icon(Pup_icon36px_Container);

    Pup_Container->widget.effects[1] = ITU_EFFECT_NONE;
    Pup_Container->widget.effects[2] = ITU_EFFECT_NONE;

    Pup_Background1->icon.widget.color.alpha = 210;  // 半透明

    Pup_Container->widget.rect.width  = 240;
    Pup_Container->widget.rect.height = 320;

    ituWidgetSetVisible(Pup_SubBackground1, false);

    // 主標題
    Pup_Main_Text1->widget.rect.y     = 65;
    Pup_Main_Text1->widget.rect.x     = 0;
    Pup_Main_Text1->widget.rect.width = 240;
    Pup_Main_Text1->letterSpacing     = 1;
    Pup_Main_Text1->layout = ITU_LAYOUT_CENTER;
    
    ituTextSetString(Pup_Main_Text1, get_str_by_lang("CAUTION", p_lang));

    Pup_Main_Text1->widget.color = *color_assist[0];
    ituTextSetFontSize(Pup_Main_Text1, 20);
    ituWidgetSetVisible(Pup_Main_Text1, true);

    // 錯誤內容 layout (短)
    Pup_Sub_Text2->widget.rect.y     = 224;
    Pup_Sub_Text2->widget.rect.x     = 0;
    Pup_Sub_Text2->widget.rect.width = 240;
    Pup_Sub_Text2->letterSpacing     = 1;
    Pup_Sub_Text2->layout = ITU_LAYOUT_CENTER;

    Pup_Sub_Text2->widget.color = (ITUColor){ 0xFF, 255, 255, 255 };
    ituTextSetFontSize(Pup_Sub_Text2, 20);
    ituWidgetSetVisible(Pup_Sub_Text2, true);

    // 錯誤內容 layout (長)  Pup_Sub_ScrollText2
    ituWidgetSetPosition(Pup_Sub_ScrollText2, 240, 320);
    ituWidgetSetVisible(Pup_Sub_ScrollText2, false);

    // 錯誤代碼 [CODE %02X] Pup_Sub_Text3
    ituWidgetSetPosition(Pup_Sub_Text3, 240, 320);
    ituWidgetSetVisible(Pup_Sub_Text3, false);

    // 錯誤內容 (多行)
    ituWidgetSetPosition(Pup_TextBox1, 240, 320);
    ituWidgetSetVisible(Pup_TextBox1, false);
    Pup_hideMultiLinesText();

    // 中間大圖
    Pup_icon36px_Container->widget.rect.x = 56;
    Pup_icon36px_Container->widget.rect.y = 96;

    popup_ui_show_timeout_reset(176 + 25);  // 3 second

    pup_show_delay = 25;
}

void set_pup_LV2_EShiftCaut(uint16_t err_code){

    set_LV2_layout();

    // 中間大圖
    extractIcon_toContainer_fromSprite_byIndex(Pup_icon36px_Container, icon128px, 7);

    // 錯誤內容
    set_fullscreen_popup_description_with_code((char*)get_str_by_lang("E-SHIFT", p_lang), err_code);
}

void set_pup_LV2_FrontTPMS_pressure_too_low(){

    set_LV2_layout();

    // 中間大圖
    extractIcon_toContainer_fromSprite_byIndex(Pup_icon36px_Container, icon128px, 10);

    // 錯誤內容
    set_fullscreen_popup_description((char*)get_str_by_lang("Front tire pressure too low", p_lang));
}

void set_pup_LV2_FrontTPMS_pressure_too_high(){

    set_LV2_layout();

    // 中間大圖
    extractIcon_toContainer_fromSprite_byIndex(Pup_icon36px_Container, icon128px, 10);

    // 錯誤內容
    set_fullscreen_popup_description((char*)get_str_by_lang("Front tire pressure too high", p_lang));
}

void set_pup_LV2_RearTPMS_pressure_too_low(){

    set_LV2_layout();

    // 中間大圖
    extractIcon_toContainer_fromSprite_byIndex(Pup_icon36px_Container, icon128px, 10);

    // 錯誤內容
    set_fullscreen_popup_description((char*)get_str_by_lang("Rear tire pressure too low", p_lang));
}

void set_pup_LV2_RearTPMS_pressure_too_high(){

    set_LV2_layout();

    // 中間大圖
    extractIcon_toContainer_fromSprite_byIndex(Pup_icon36px_Container, icon128px, 10);

    // 錯誤內容
    set_fullscreen_popup_description((char*)get_str_by_lang("Rear tire pressure too high", p_lang));
}

void set_pup_LV2_FrontTPMS_low_battery(){

    set_LV2_layout();

    // 中間大圖
    extractIcon_toContainer_fromSprite_byIndex(Pup_icon36px_Container, icon128px, 10);

    // 錯誤內容
    set_fullscreen_popup_description((char*)get_str_by_lang("Front tire sensor battery low", p_lang));
}

void set_pup_LV2_RearTPMS_low_battery(){

    set_LV2_layout();

    // 中間大圖
    extractIcon_toContainer_fromSprite_byIndex(Pup_icon36px_Container, icon128px, 10);

    // 錯誤內容
    set_fullscreen_popup_description((char*)get_str_by_lang("Rear tire sensor battery low", p_lang));
}

void set_pup_LV2_MotorOverheat_Warning(uint16_t err_code){

    set_LV2_layout();

    // 中間大圖
    extractIcon_toContainer_fromSprite_byIndex(Pup_icon36px_Container, icon128px, 9);

    // 錯誤內容
    set_fullscreen_popup_description_with_code((char*)get_str_by_lang("MOTOR OVERHEAT", p_lang), err_code);
}

void set_pup_LV2_EnergypakLowTemperature_Warning(uint16_t err_code){

    set_LV2_layout();

    // 中間大圖
    extractIcon_toContainer_fromSprite_byIndex(Pup_icon36px_Container, icon128px, 9);

    // 錯誤內容
    set_fullscreen_popup_description_with_code((char*)get_str_by_lang("BATTERY LOW TEMPERATURE", p_lang), err_code);
}

void set_pup_LV2_SpeedSensor_Warning(uint16_t err_code){

    set_LV2_layout();

    // 中間大圖
    extractIcon_toContainer_fromSprite_byIndex(Pup_icon36px_Container, icon128px, 7);

    // 錯誤內容
    set_fullscreen_popup_description_with_code((char*)get_str_by_lang("SPEED SENSOR ERROR", p_lang), err_code);
}

void set_pup_LV2_Energypak_OverHeat_Warning(uint16_t err_code){

    set_LV2_layout();

    // 中間大圖
    extractIcon_toContainer_fromSprite_byIndex(Pup_icon36px_Container, icon128px, 9);

    // 錯誤內容
    set_fullscreen_popup_description_with_code((char*)get_str_by_lang("BATTERY OVERHEATED", p_lang), err_code);
}

void set_pup_LV2_AutoShift(){

    set_LV2_layout();

    ituTextSetString(Pup_Main_Text1, get_str_by_lang("E-SHIFT", p_lang));

    // 中間大圖
    extractIcon_toContainer_fromSprite_byIndex(Pup_icon36px_Container, icon128px, 11);

    // 錯誤內容
    set_pup_FullScreen_Description((char*)get_str_by_lang("Auto mode", p_lang), false);

    if (Pup_Sub_ScrollText2->text.widget.visible) {
        uint16_t delay_cnt = ((Pup_Sub_ScrollText2->scrollDelay * Pup_Sub_ScrollText2->offsetWidth * 2) + (Pup_Sub_ScrollText2->stopDelay * 2)) * 2 + Pup_Sub_ScrollText2->stopDelay + 25;
        
        if (delay_cnt > 176 + 25)  popup_ui_show_timeout_reset(delay_cnt);
    }
}

void  set_pup_LV2_ManualShift(){

    set_LV2_layout();

    ituTextSetString(Pup_Main_Text1, get_str_by_lang("E-SHIFT", p_lang));

    // 中間大圖
    extractIcon_toContainer_fromSprite_byIndex(Pup_icon36px_Container, icon128px, 11);

    // 錯誤內容
    set_pup_FullScreen_Description((char*)get_str_by_lang("Gear", p_lang), false);

    if (Pup_Sub_ScrollText2->text.widget.visible) {
        uint16_t delay_cnt = ((Pup_Sub_ScrollText2->scrollDelay * Pup_Sub_ScrollText2->offsetWidth * 2) + (Pup_Sub_ScrollText2->stopDelay * 2)) * 2 + Pup_Sub_ScrollText2->stopDelay + 25;
        
        if (delay_cnt > 176 + 25)  popup_ui_show_timeout_reset(delay_cnt);
    }
}

// ================================================== Level 2 =================================================================================

// ================================================== Level 3 =================================================================================
void set_LV3_bar_layout(){

    Pup_Layer_init();

    //xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
    destroy_container_icon(Pup_Top_Gradient_Container);
    destroy_container_icon(Pup_Down_Gradient_Container);
    destroy_container_icon(Pup_icon36px_Container);

    Pup_Container->widget.effects[1] = ITU_EFFECT_SCROLL_DOWN_FADE;
    Pup_Container->widget.effects[2] = ITU_EFFECT_SCROLL_UP_FADE;
    Pup_Container->widget.effectSteps = 20;

    Pup_Background1->icon.widget.color.alpha = 0;  // 透明

    ituWidgetSetVisible(Pup_SubBackground1, true);

    Pup_Container->widget.rect.width  = 240;
    Pup_Container->widget.rect.height =  75;

    Pup_SubBackground1->icon.widget.rect.height = 75;

    //===============================================
    // 主標題
    ituWidgetSetVisible(Pup_Main_Text1, false);

    // layout (長)  Pup_Sub_ScrollText2
    ituWidgetSetVisible(Pup_Sub_ScrollText2, false);
    // ==============================================

    // 錯誤代碼 [CODE %02X] Pup_Sub_Text3
    ituWidgetSetPosition(Pup_Sub_Text3, 240, 320);
    ituWidgetSetVisible(Pup_Sub_Text3, false);

    // 左邊小圖
    Pup_icon36px_Container->widget.rect.x = 8;
    Pup_icon36px_Container->widget.rect.y = 19;

    //xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

    popup_ui_show_timeout_reset(176);  // 3 second

    pup_show_delay = 10;
}

void set_pup_LV3_bar_Description(char* string){

    uint16_t textsBottomY;
    uint16_t container_height = 110;
    textsBottomY = Pup_showMultiLinesText(Pup_Description_Texts, string, 175, 24, 55, 21, 1, ITU_LAYOUT_TOP_LEFT);

    container_height = textsBottomY + 10;

    // 灰色小外框
    Pup_Container->widget.rect.width            = 240;
    Pup_Container->widget.rect.height           = container_height;
    Pup_SubBackground1->icon.widget.rect.height = container_height;

    ituWidgetSetVisible(Pup_Sub_Text2, false);
    ituWidgetSetVisible(Pup_Sub_Text3,false);
    ituWidgetSetVisible(Pup_TextBox1,false);
    ituWidgetSetVisible(Pup_Sub_ScrollText2,false);
}

void set_pup_LV3_AutoShift(){

    Pup_Layer_init();

    set_LV3_bar_layout();

    set_pup_LV3_bar_Description((char*)get_str_by_lang("Auto shift", p_lang));

    // 左邊小圖
    extractIcon_toContainer_fromSprite_byIndex(Pup_icon36px_Container, icon36px, 25);
}

void set_pup_LV3_ManualShift(){

    Pup_Layer_init();

    set_LV3_bar_layout();

    set_pup_LV3_bar_Description((char*)get_str_by_lang("Manual shift", p_lang));

    // 左邊小圖
    extractIcon_toContainer_fromSprite_byIndex(Pup_icon36px_Container, icon36px, 25);
}

void set_pup_ShiftMode(uint8_t shift_mode){

    if (shift_mode == 1) {
        set_pup_LV3_AutoShift();
    } else if (shift_mode == 2) {
        set_pup_LV3_ManualShift();
    }

}

void set_pup_LV3_FrontTPMS_pressure_too_low(){

    Pup_Layer_init();

    set_LV3_bar_layout();

    set_pup_LV3_bar_Description((char*)get_str_by_lang("Front tire pressure too low", p_lang));

    // 左邊小圖
    extractIcon_toContainer_fromSprite_byIndex(Pup_icon36px_Container, icon36px, 23);
}

void set_pup_LV3_FrontTPMS_pressure_too_high(){

    Pup_Layer_init();

    set_LV3_bar_layout();

    set_pup_LV3_bar_Description((char*)get_str_by_lang("Front tire pressure too high", p_lang));

    // 左邊小圖
    extractIcon_toContainer_fromSprite_byIndex(Pup_icon36px_Container, icon36px, 23);
}

void set_pup_LV3_RearTPMS_pressure_too_low(){

    Pup_Layer_init();

    set_LV3_bar_layout();

    set_pup_LV3_bar_Description((char*)get_str_by_lang("Rear tire pressure too low", p_lang));

    // 左邊小圖
    extractIcon_toContainer_fromSprite_byIndex(Pup_icon36px_Container, icon36px, 23);
}

void set_pup_LV3_RearTPMS_pressure_too_high(){

    Pup_Layer_init();

    set_LV3_bar_layout();

    set_pup_LV3_bar_Description((char*)get_str_by_lang("Rear tire pressure too high", p_lang));

    // 左邊小圖
    extractIcon_toContainer_fromSprite_byIndex(Pup_icon36px_Container, icon36px, 23);
}

void set_pup_LV3_FrontTPMS_low_battery(){

    Pup_Layer_init();

    set_LV3_bar_layout();

    set_pup_LV3_bar_Description((char*)get_str_by_lang("Front tire sensor battery low", p_lang));

    // 左邊小圖
    extractIcon_toContainer_fromSprite_byIndex(Pup_icon36px_Container, icon36px, 23);

}

void set_pup_LV3_RearTPMS_low_battery(){

    Pup_Layer_init();

    set_LV3_bar_layout();

    set_pup_LV3_bar_Description((char*)get_str_by_lang("Rear tire sensor battery low", p_lang));

    // 左邊小圖
    extractIcon_toContainer_fromSprite_byIndex(Pup_icon36px_Container, icon36px, 23);
}
// ================================================== Level 3 =================================================================================

static uint16_t popup_ui_show_time; // *17ms

void popup_ui_show_timeout_reset(uint16_t time){
    popup_ui_show_time = time;
}

void Pup_Exit(){

    if (Is_Pup_Container_ui_show()) {
        if (pup_show_delay == 0) {
            popup_ui_show_timeout_reset(1);
        }
    }

}


void Dequeue_PopUpEvent(){

    PopUp_Event_t evt = dequeue_PupEvt();

    current_evt = evt;

    if (evt.type != EVT_NULL) {
        switch (evt.type) {

        case EVT_LV1_Comm_Warning:
            set_pup_LV1_Comm_Warning(current_evt.value);
            break;
        case EVT_LV1_SyncDrive_Warning:
            set_pup_LV1_SyncDrive_Warning(current_evt.value);
            break;
        case EVT_LV1_Energypak_Warning:
            set_pup_LV1_Energypak_Warning(current_evt.value);
            break;
        case EVT_LV1_RideControl_Warning:
            set_pup_LV1_RideControl_Warning(current_evt.value);
            break;
        case EVT_LV1_RideDash_Warning:
            set_pup_LV1_RideDash_Warning(current_evt.value);
            break;
        case EVT_LV1_FrontTPMS_rapid_deflation:
            set_pup_LV1_FrontTPMS_rapid_deflation();
            break;
        case EVT_LV1_RearTPMS_rapid_deflation:
            set_pup_LV1_RearTPMS_rapid_deflation();
            break;
        case EVT_LV1_RemainTrialRide_Warning:
            set_pup_LV1_RemainTrialRide_Warning(evt.value);
            break;
        case EVT_LV1_TrialExpired_Warning:
            set_pup_LV1_TrialExpired_Warning();
            break;
        case EVT_LV1_Light_Warning:
            set_pup_LV1_Light_Warning(current_evt.value);
            break;

        case EVT_LV1_FMN_Pairing_Enable:
            set_pup_LV1_FMN_Pairing_Enable();
            break;
        case EVT_LV1_FMN_Function_Disable_Check:
            set_pup_LV1_FMN_Function_Disable_Check();
            break;
        case EVT_LV1_FMN_Function_Disable:
            set_pup_LV1_FMN_Function_Disable();
            break;
        case EVT_LV1_FMN_Function_Enable_Check:
            set_pup_LV1_FMN_Function_Enable_Check();
            break;
        case EVT_LV1_FMN_Function_Enable:
            set_pup_LV1_FMN_Function_Enable();
            break;
        case EVT_LV1_FMN_Show_SerialNumber:
            set_pup_LV1_FMN_Show_SerialNumber(evt.p_data);
            break;
        case EVT_LV1_FMN_Reset_Success_Check:
            set_pup_LV1_FMN_Reset_Success_Check();
            break;
        case EVT_LV1_FMN_Reset_Success:
            set_pup_LV1_FMN_Reset_Success();
            break;

        case EVT_LV2_EShiftCaut:
            set_pup_LV2_EShiftCaut(evt.value);
            break;
        case EVT_LV2_FrontTPMS_pressure_too_low:
            set_pup_LV2_FrontTPMS_pressure_too_low();
            break;
        case EVT_LV2_FrontTPMS_pressure_too_high:
            set_pup_LV2_FrontTPMS_pressure_too_high();
            break;
        case EVT_LV2_RearTPMS_pressure_too_low:
            set_pup_LV2_RearTPMS_pressure_too_low();
            break;
        case EVT_LV2_RearTPMS_pressure_too_high:
            set_pup_LV2_RearTPMS_pressure_too_high();
            break;
        case EVT_LV2_FrontTPMS_low_battery:
            set_pup_LV2_FrontTPMS_low_battery();
            break;
        case EVT_LV2_RearTPMS_low_battery:
            set_pup_LV2_RearTPMS_low_battery();
            break;
        case EVT_LV2_MotorOverheat_Warning:
            set_pup_LV2_MotorOverheat_Warning(evt.value);
            break;
        case EVT_LV2_EnergypakLowTemperature_Warning:
            set_pup_LV2_EnergypakLowTemperature_Warning(evt.value);
            break;
        case EVT_LV2_SpeedSensor_Warning:
            set_pup_LV2_SpeedSensor_Warning(current_evt.value);
            break;
        case EVT_LV2_Energypak_OverHeat_Warning:
            set_pup_LV2_Energypak_OverHeat_Warning(current_evt.value);
            break;
        case EVT_LV2_AutoShift:
            set_pup_LV2_AutoShift();
            break;
        case EVT_LV2_ManualShift:
            set_pup_LV2_ManualShift();
            break;


        case EVT_LV3_AutoShift:
            set_pup_LV3_AutoShift();
            break;
        case EVT_LV3_ManualShift:
            set_pup_LV3_ManualShift();
            break;
        case EVT_LV3_FrontTPMS_pressure_too_low:
            set_pup_LV3_FrontTPMS_pressure_too_low();
            break;
        case EVT_LV3_FrontTPMS_pressure_too_high:
            set_pup_LV3_FrontTPMS_pressure_too_high();
            break;
        case EVT_LV3_RearTPMS_pressure_too_low:
            set_pup_LV3_RearTPMS_pressure_too_low();
            break;
        case EVT_LV3_RearTPMS_pressure_too_high:
            set_pup_LV3_RearTPMS_pressure_too_high();
            break;
        case EVT_LV3_FrontTPMS_low_battery:
            set_pup_LV3_FrontTPMS_low_battery();
            break;
        case EVT_LV3_RearTPMS_low_battery:
            set_pup_LV3_RearTPMS_low_battery();
            break;
        }

        Pup_show();
    }


}

void Pup_ui_process(uint8_t lang, uint8_t dequeue_enable){

    p_lang = lang;

    static uint8_t Pup_Container_Visible_chk;

    Pup_Layer_init();

    if (!Is_Pup_Container_ui_show()) { // 如果Pup沒有顯示
        //printf("pup disable\n");
        if (pup_show == false){  // 也沒有在等待顯示延遲
            if (dequeue_enable) Dequeue_PopUpEvent();
        }
        
    }

    //  UI 頁面要顯示還是隱藏
    if (popup_ui_show_time > 0) {

        if (popup_ui_show_time == 1) {

            // 隱藏效果是 NONE 需要補釋放
            if (Pup_Container->widget.effects[2] == ITU_EFFECT_NONE) {
                destroy_container_icon(Pup_icon36px_Container);
                destroy_container_icon(Pup_Top_Gradient_Container);
                destroy_container_icon(Pup_Down_Gradient_Container);
            }

            if (Pup_Container->widget.effects[2] == ITU_EFFECT_NONE) {
                ituWidgetSetVisible(Pup_Container, false);
            } else if (Pup_Container->widget.effects[2] == ITU_EFFECT_SCROLL_UP_FADE) {
                // 如果Popup視窗正在 HIDING , ituWidgetSetVisible(Pup_Container, false); 重複call會導致 Memory Leak
                if (Pup_Container->widget.state != ITU_STATE_HIDING) {
                    ituWidgetSetVisible(Pup_Container, false);
                }
            }

        }
        popup_ui_show_time--;
    }

    // 確認 Pup_Container 的 fade out隱藏效果結束了
    if (Pup_Container_Visible_chk != ituWidgetIsVisible(Pup_Container)) {
        Pup_Container_Visible_chk = ituWidgetIsVisible(Pup_Container);

        if (ituWidgetIsVisible(Pup_Container) == false) {
            ituWidgetSetVisible(Pup_Layer10, false);
        }
    } else {
        if (Pup_Container->widget.effect != NULL) {
            if (Pup_Container->widget.state == ITU_STATE_HIDING) {
                if (Pup_Container->widget.effect->currStep == (Pup_Container->widget.effect->totalStep - 1)) {
                    // 釋放
                    destroy_container_icon(Pup_icon36px_Container);
                    destroy_container_icon(Pup_Top_Gradient_Container);
                    destroy_container_icon(Pup_Down_Gradient_Container);
                }
            }

        }
    }

    // 延遲顯示處理 ( 外部圖檔載入 需要時間
    if (pup_show == true) {

        if (pup_show_delay == 0) {  // 延遲結束 顯示Pop up Layer10

            if (ituWidgetIsVisible(Pup_Layer10) == false) {
                ituWidgetSetVisible(Pup_Layer10, true);

                if (ituWidgetIsVisible(Pup_Container) == true) {
                    ituWidgetSetVisible(Pup_Container, false);
                }

                ituWidgetSetVisible(Pup_Container, true);
            }

            pup_show = false;
        }else if (pup_show_delay > 0) {
            pup_show_delay--;
        }

    }


}

void Pup_hide(){

    Pup_Layer_init();

    destroy_container_icon(Pup_Top_Gradient_Container);
    destroy_container_icon(Pup_Down_Gradient_Container);
    destroy_container_icon(Pup_icon36px_Container);
    ituWidgetSetVisible(Pup_Container, false);
    ituWidgetSetVisible(Pup_Layer10, false);

    pup_show = false;
}

void Pup_show(){

    Pup_Layer_init();

    if (pup_show == false) {
        pup_show  = true;
    }

}
// ============ Pop Up ================================================
