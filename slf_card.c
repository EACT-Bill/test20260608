#include "scene.h"

extern ITUContainer  *Slf_Card_Template_Container;
extern ITUBackground *Slf_Cards_Background;

ITUContainer  *card_arr[CARDS_NUM_MAX];

void destroy_card(ITUContainer **card_container){

    if (*card_container) {

        // ===================== Release icon_container ==================================================================
        ITUIcon *card_icon;
        card_icon = (ITUIcon *)(*card_container)->widget.tree.child->sibling->sibling->sibling->sibling->sibling->child->child;

        card_icon->widget.tree.parent->child = NULL;
        ituIconExit((ITUWidget*)card_icon);
        card_icon = NULL;

        ITUContainer *card_offset_container;
        card_offset_container = (ITUContainer *)(*card_container)->widget.tree.child->sibling->sibling->sibling->sibling->sibling->child;
        free(card_offset_container);
        card_offset_container = NULL;

        ITUContainer *card_icon_container;

        card_icon_container = (ITUContainer*)(*card_container)->widget.tree.child->sibling->sibling->sibling->sibling->sibling;
        free(card_icon_container);
        card_icon_container = NULL;
        // ===================== Release icon_container ==================================================================


        // ============= Value =============================================================================================
        ITUText *Card_Value_Text;
        Card_Value_Text = (ITUText *)(*card_container)->widget.tree.child->sibling->sibling->sibling->sibling;

        if (Card_Value_Text->string) {
            free(Card_Value_Text->string);
            Card_Value_Text->string = NULL;
        }

        free(Card_Value_Text);
        Card_Value_Text = NULL;

        ITUScrollText *Card_Value_ScrollText;
        Card_Value_ScrollText = (ITUScrollText *)(*card_container)->widget.tree.child->sibling->sibling->sibling;

        if (Card_Value_ScrollText->text.string) {
            free(Card_Value_ScrollText->text.string);
            Card_Value_ScrollText->text.string = NULL;
        }

        free(Card_Value_ScrollText);
        Card_Value_ScrollText = NULL;
        // ============= Value =============================================================================================

        // ============= Item =============================================================
        ITUText *Card_Item_Text;
        Card_Item_Text = (ITUText *)(*card_container)->widget.tree.child->sibling->sibling;

        if (Card_Item_Text->string) {
            free(Card_Item_Text->string);
            Card_Item_Text->string = NULL;
        }

        free(Card_Item_Text);
        Card_Item_Text = NULL;

        ITUScrollText *Card_Item_ScrollText;
        Card_Item_ScrollText = (ITUScrollText *)(*card_container)->widget.tree.child->sibling;

        if (Card_Item_ScrollText->text.string) {
            free(Card_Item_ScrollText->text.string);
            Card_Item_ScrollText->text.string = NULL;
        }

        free(Card_Item_ScrollText);
        Card_Item_ScrollText = NULL;
        // ============= Item ==============================================================

        // ============= Card_Background ==========================================
        ITUBackground *Card_Background;

        Card_Background = (ITUBackground*)(*card_container)->widget.tree.child->child;
        free(Card_Background);
        Card_Background = NULL;
        // ============= AlphaBackground ==========================================

        // ============= AlphaBackground ===================================
        ITUContainer *Alpha_Background;

        Alpha_Background = (ITUContainer*)(*card_container)->widget.tree.child;
        free(Alpha_Background);
        Alpha_Background = NULL;
        // ============= AlphaBackground ===================================

        free(*card_container);
        *card_container = NULL;

    }

}

void destroy_all_cards(){

    for (int i = 0; i < CARDS_NUM_MAX; i++) {
        destroy_card(&card_arr[i]);
    }

    Slf_Cards_Background->icon.widget.tree.child = NULL;
}

void creat_card(ITUWidget** card_container, ITUWidget *child){

    ituContainerClone((ITUWidget*)Slf_Card_Template_Container, (ITUWidget**)card_container);
    ituWidgetAdd(child, *card_container);
    ituWidgetSetPosition(*card_container, 0, 0);

}

void set_card_background_alpha(ITUContainer *card_container, uint8_t alpha){

    if (card_container) {

        ITUContainer *Alpha_Background;

        Alpha_Background = (ITUContainer*)card_container->widget.tree.child;
        Alpha_Background->widget.alpha = alpha;
    }
}

uint8_t get_card_background_alpha(ITUContainer *card_container){

    if (card_container) {

        ITUContainer *Alpha_Background;

        Alpha_Background = (ITUContainer*)card_container->widget.tree.child;

        return Alpha_Background->widget.alpha;
    } else {
        return 0;
    }
}

void set_card_position(ITUContainer *card_container, int pos_x, int pos_y){

    if (card_container) {
        card_container->widget.rect.x = pos_x;
        card_container->widget.rect.y = pos_y;
    }
}

void set_card_rect(ITUContainer *card_container, int width, int height){

    if (card_container) {
        card_container->widget.rect.width = width;
        card_container->widget.rect.height = height;

        ITUContainer *Alpha_BackgroundContainer;

        Alpha_BackgroundContainer = (ITUContainer*)card_container->widget.tree.child;
        Alpha_BackgroundContainer->widget.rect.width = width;
        Alpha_BackgroundContainer->widget.rect.height = height;

        ITUBackground *Card_Background;

        Card_Background = (ITUBackground*)card_container->widget.tree.child->child;
        Card_Background->icon.widget.rect.width = width;
        Card_Background->icon.widget.rect.height = height;
    }
}

void set_card_item(ITUContainer *card_container, int pos_x, int pos_y, char* string, uint8_t scroll){

    if (card_container) {

        ITUScrollText *Card_Item_ScrollText;
        ITUText       *Card_Item_Text;

        Card_Item_ScrollText = (ITUScrollText *)card_container->widget.tree.child->sibling;
        Card_Item_Text       = (ITUText *)      card_container->widget.tree.child->sibling->sibling;

        Card_Item_ScrollText->text.widget.rect.x = pos_x;
        Card_Item_ScrollText->text.widget.rect.y = pos_y;

        Card_Item_Text->widget.rect.x = pos_x;
        Card_Item_Text->widget.rect.y = pos_y;

        ituTextSetBriefLongWord(Card_Item_Text, true);

        ituTextSetString(&Card_Item_ScrollText->text, string);
        ituTextSetString(Card_Item_Text             , string);

        if (scroll) {
            ituWidgetSetVisible(Card_Item_ScrollText, true);
            ituWidgetSetVisible(Card_Item_Text      , false);

            ituWidgetSetVisible(card_container, false);
            ituWidgetSetVisible(card_container, true);
        } else {
            ituWidgetSetVisible(Card_Item_ScrollText, false);
            ituWidgetSetVisible(Card_Item_Text      , true);
        }
    }
}

void set_card_item_textWidth(ITUContainer *card_container, int width){

    if (card_container) {

        ITUScrollText *Card_Item_ScrollText;
        ITUText       *Card_Item_Text;

        Card_Item_ScrollText = (ITUScrollText *)card_container->widget.tree.child->sibling;
        Card_Item_Text       = (ITUText *)card_container->widget.tree.child->sibling->sibling;

        Card_Item_ScrollText->text.widget.rect.width = width;
        Card_Item_Text->widget.rect.width            = width;
    }
}

void set_card_item_fontsize(ITUContainer *card_container, int fontsize){

    if (card_container) {

        ITUScrollText *Card_Item_ScrollText;
        ITUText       *Card_Item_Text;

        Card_Item_ScrollText = (ITUScrollText *)card_container->widget.tree.child->sibling;
        Card_Item_Text       = (ITUText *)card_container->widget.tree.child->sibling->sibling;

        Card_Item_ScrollText->text.widget.rect.height = fontsize + 10;
        Card_Item_Text->widget.rect.height            = fontsize + 10;

        ituTextSetFontSize(Card_Item_Text, fontsize);
        ituTextSetFontSize(&Card_Item_ScrollText->text, fontsize);
    }
}

void set_card_item_layout(ITUContainer *card_container, ITULayout layout){

    if (card_container) {

        ITUScrollText *Card_Item_ScrollText;
        ITUText       *Card_Item_Text;

        Card_Item_ScrollText = (ITUScrollText *)card_container->widget.tree.child->sibling;
        Card_Item_Text       = (ITUText *)card_container->widget.tree.child->sibling->sibling;

        Card_Item_ScrollText->text.layout = layout;
        Card_Item_Text->layout            = layout;
    }
}

char* get_card_item(ITUContainer *card_container){

    if (card_container) {

        ITUScrollText *Card_Item_ScrollText;
        ITUText       *Card_Item_Text;
        
        Card_Item_ScrollText = (ITUScrollText *)card_container->widget.tree.child->sibling;
        Card_Item_Text       = (ITUText *)      card_container->widget.tree.child->sibling->sibling;

        if (ituWidgetIsVisible(Card_Item_ScrollText) || ituWidgetIsVisible(Card_Item_Text)) {
            return Card_Item_Text->string;
        } else {
            return NULL;
        }

    } else {
        return NULL;
    }
}

void set_card_item_color(ITUContainer *card_container, ITUColor color){

    if (card_container) {

        ITUScrollText *Card_Item_ScrollText;
        ITUText       *Card_Item_Text;

        Card_Item_ScrollText = (ITUScrollText *)card_container->widget.tree.child->sibling;
        Card_Item_Text       = (ITUText *)      card_container->widget.tree.child->sibling->sibling;

        Card_Item_ScrollText->text.widget.color = color;
        Card_Item_Text->widget.color            = color;
    }

}

void hide_card_item(ITUContainer *card_container){

    if (card_container) {

        ITUScrollText *Card_Item_ScrollText;
        ITUText       *Card_Item_Text;

        Card_Item_ScrollText = (ITUScrollText *)card_container->widget.tree.child->sibling;
        Card_Item_Text       = (ITUText *)      card_container->widget.tree.child->sibling->sibling;

        ituWidgetSetVisible(Card_Item_ScrollText, false);
        ituWidgetSetVisible(Card_Item_Text      , false);
    }

}

void set_card_value(ITUContainer *card_container, int pos_x, int pos_y, char* string, uint8_t scroll){

    if (card_container) {

        ITUScrollText *Card_Value_ScrollText;
        ITUText       *Card_Value_Text;

        Card_Value_ScrollText = (ITUScrollText *)card_container->widget.tree.child->sibling->sibling->sibling;
        Card_Value_Text       = (ITUText *)      card_container->widget.tree.child->sibling->sibling->sibling->sibling;

        Card_Value_ScrollText->text.widget.rect.x = pos_x;
        Card_Value_ScrollText->text.widget.rect.y = pos_y;

        Card_Value_Text->widget.rect.x = pos_x;
        Card_Value_Text->widget.rect.y = pos_y;

        ituTextSetBriefLongWord(Card_Value_Text, true);

        int w_chk, h_chk;
        ituFtGetTextDimension(string, &w_chk, &h_chk);
        if (w_chk >= Card_Value_ScrollText->text.widget.rect.width) {
            Card_Value_ScrollText->text.layout = ITU_LAYOUT_TOP_LEFT; //字串超出可顯示範圍 修改成左邊對齊 ITU_LAYOUT_MIDDLE_LEFT
            Card_Value_Text->layout = ITU_LAYOUT_TOP_LEFT;
        } else {
            Card_Value_ScrollText->text.layout = ITU_LAYOUT_TOP_RIGHT;  // 字串沒超出可顯示範圍 修改成右邊對齊
            Card_Value_Text->layout = ITU_LAYOUT_TOP_RIGHT;
        }

        ituTextSetString(&Card_Value_ScrollText->text, string);
        ituTextSetString(Card_Value_Text             , string);

        if (scroll) {
            ituWidgetSetVisible(Card_Value_ScrollText, true);
            ituWidgetSetVisible(Card_Value_Text      , false);

            ituWidgetSetVisible(card_container, false);
            ituWidgetSetVisible(card_container, true);
        } else {
            ituWidgetSetVisible(Card_Value_ScrollText, false);
            ituWidgetSetVisible(Card_Value_Text      , true);
        }

    }

}

void set_card_value_textWidth(ITUContainer *card_container, int width){

    if (card_container) {

        ITUScrollText *Card_Value_ScrollText;
        ITUText       *Card_Value_Text;

        Card_Value_ScrollText = (ITUScrollText *)card_container->widget.tree.child->sibling->sibling->sibling;
        Card_Value_Text       = (ITUText *)      card_container->widget.tree.child->sibling->sibling->sibling->sibling;

        Card_Value_ScrollText->text.widget.rect.width = width;
        Card_Value_Text->widget.rect.width            = width;
    }
}

void set_card_value_fontsize(ITUContainer *card_container, int fontsize){

    if (card_container) {

        ITUScrollText *Card_Value_ScrollText;
        ITUText       *Card_Value_Text;

        Card_Value_ScrollText = (ITUScrollText *)card_container->widget.tree.child->sibling;
        Card_Value_Text       = (ITUText *)card_container->widget.tree.child->sibling->sibling;

        Card_Value_ScrollText->text.widget.rect.height = fontsize + 10;
        Card_Value_Text->widget.rect.height            = fontsize + 10;

        ituTextSetFontSize(Card_Value_Text, fontsize);
        ituTextSetFontSize(&Card_Value_ScrollText->text, fontsize);
    }
}

void set_card_value_layout(ITUContainer *card_container, ITULayout layout){

    if (card_container) {

        ITUScrollText *Card_value_ScrollText;
        ITUText       *Card_value_Text;

        Card_value_ScrollText = (ITUScrollText *)card_container->widget.tree.child->sibling;
        Card_value_Text       = (ITUText *)card_container->widget.tree.child->sibling->sibling;

        Card_value_ScrollText->text.layout = layout;
        Card_value_Text->layout            = layout;
    }
}

void hide_card_value(ITUContainer *card_container){

    if (card_container) {

        ITUScrollText *Card_Value_ScrollText;
        ITUText       *Card_Value_Text;

        Card_Value_ScrollText = (ITUScrollText *)card_container->widget.tree.child->sibling->sibling->sibling;
        Card_Value_Text       = (ITUText *)      card_container->widget.tree.child->sibling->sibling->sibling->sibling;

        ituWidgetSetVisible(Card_Value_ScrollText, false);
        ituWidgetSetVisible(Card_Value_Text      , false);
    }

}

void set_card_icon(ITUContainer *card_container, int pos_x, int pos_y, uint16_t index){

    if (card_container) {
        ITUContainer *icon_container;

        icon_container = (ITUContainer*)card_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        extract_InternalIcon_toContainer_fromSprite_byIndex(icon_container, icon28px, index);

        ituWidgetSetPosition(icon_container, pos_x, pos_y);
    }
}

void hide_card_icon(ITUContainer *card_container){

    if (card_container) {
        ITUContainer *icon_container;

        icon_container = (ITUContainer*)card_container->widget.tree.child->sibling->sibling->sibling->sibling->sibling;

        ituWidgetSetVisible(icon_container, false);
    }
}

// ================================= Menu Option =========================================================

void add_return_option(uint32_t* option_cnt, ITUWidget** card_container, ITUWidget *child, int* pos_y){

    creat_card((ITUWidget**)card_container, (ITUWidget*)child);

    set_card_position((ITUContainer *)*card_container, 7, *pos_y);
    set_card_background_alpha((ITUContainer *)*card_container, DEFAULT_CARD_ALPHA);
    set_card_rect((ITUContainer *)*card_container, 226, 40);
    set_card_icon((ITUContainer *)*card_container, 0, 6, 22); // 22: icon28px_23-left.png

    set_card_item((ITUContainer *)*card_container, 27, 6, (char*)get_str_by_lang("Back", sys_lang), true);
    hide_card_value((ITUContainer *)*card_container);

    *pos_y += 44;
    *option_cnt += 1;
}

void add_item_option(uint32_t* option_cnt, ITUWidget** card_container, ITUWidget *child, char* text, int* pos_y, uint8_t scroll){

    creat_card((ITUWidget**)card_container, (ITUWidget*)child);

    set_card_position((ITUContainer *)*card_container, 7, *pos_y);
    set_card_background_alpha((ITUContainer *)*card_container, DEFAULT_CARD_ALPHA);
    set_card_rect((ITUContainer *)*card_container, 226, 40);
    set_card_icon((ITUContainer *)*card_container, 195, 6, 21);  // 21: icon28px_22-right.png

    set_card_item_textWidth((ITUContainer *)*card_container, 192);
    set_card_item((ITUContainer *)*card_container, 9, 5, text, scroll);
    hide_card_value((ITUContainer *)*card_container);

    *pos_y += 44;
    *option_cnt += 1;
}

void add_item_with_value_option(uint32_t* option_cnt, ITUWidget** card_container, ITUWidget *child, char* text, char* value, int* pos_y, uint8_t scroll){

    creat_card((ITUWidget**)card_container, (ITUWidget*)child);

    set_card_position((ITUContainer *)*card_container, 7, *pos_y);
    set_card_background_alpha((ITUContainer *)*card_container, DEFAULT_CARD_ALPHA);
    set_card_rect((ITUContainer *)*card_container, 226, 84);
    set_card_icon((ITUContainer *)*card_container, 195, 45, 21);  // 21: icon28px_22-right.png

    set_card_item_textWidth((ITUContainer *)*card_container, 192);
    set_card_item((ITUContainer *)*card_container, 9, 9, text, scroll);

    set_card_value_textWidth((ITUContainer *)*card_container, 184);
    set_card_value((ITUContainer *)*card_container, 9, 43, value, scroll);

    *pos_y += 88;
    *option_cnt += 1;
}

void add_item_with_value_option_no_icon(uint32_t* option_cnt, ITUWidget** card_container, ITUWidget *child, char* text, char* value, int* pos_y, uint8_t scroll){

    // card
    creat_card((ITUWidget**)card_container, (ITUWidget*)child);
    set_card_position((ITUContainer *)*card_container, 7, *pos_y);
    set_card_background_alpha((ITUContainer *)*card_container, DEFAULT_CARD_ALPHA);
    set_card_rect((ITUContainer *)*card_container, 226, 84);
    // item
    set_card_item_textWidth((ITUContainer *)*card_container, 192);
    set_card_item((ITUContainer *)*card_container, 9, 9, text, scroll);
    // value
    set_card_value_textWidth((ITUContainer *)*card_container, 208);
    set_card_value((ITUContainer *)*card_container, 9, 43, value, scroll);
    // menu
    *pos_y += 88;
    *option_cnt += 1;
}

void add_sw_option(uint32_t* option_cnt, ITUWidget** card_container, ITUWidget *child, char* text, uint8_t value, int* pos_y, uint8_t scroll){

    creat_card((ITUWidget**)card_container, (ITUWidget*)child);

    set_card_position((ITUContainer *)*card_container, 7, *pos_y);
    set_card_background_alpha((ITUContainer *)*card_container, DEFAULT_CARD_ALPHA);
    set_card_rect((ITUContainer *)*card_container, 226, 40);

    if (value) set_card_icon((ITUContainer *)*card_container, 195, 6, 24);  // 24: icon28px_25-on.png
    else       set_card_icon((ITUContainer *)*card_container, 195, 6, 25);  // 25: icon28px_26-off.png

    set_card_item_textWidth((ITUContainer *)*card_container, 192);
    set_card_item((ITUContainer *)*card_container, 9, 5, text, scroll);
    hide_card_value((ITUContainer *)*card_container);

    *pos_y += 44;
    *option_cnt += 1;
}

// ================== New ================================================================================================================
void add_most_option(uint32_t* option_cnt, ITUWidget** card_container, ITUWidget *child, char* text, int* pos_y, uint8_t scroll){

    // ======================= 選項方塊 Option Box ==================================
    creat_card((ITUWidget**)card_container, (ITUWidget*)child);
    set_card_background_alpha((ITUContainer *)*card_container, FOCUSED_CARD_ALPHA);

    set_card_position((ITUContainer *)*card_container, 7, 118);  //118 = 158 - 40

    set_card_rect((ITUContainer *)*card_container, 226, 58);

    set_card_item_textWidth((ITUContainer *)*card_container, 192);
    set_card_item_fontsize((ITUContainer *)*card_container, 22);

    set_card_item((ITUContainer *)*card_container, 17, 14, text, scroll);

    int w_chk, h_chk;
    ituFtGetTextDimension(text, &w_chk, &h_chk);

    if (w_chk >= 192) {
        set_card_item_layout((ITUContainer *)*card_container, ITU_LAYOUT_LEFT);
    } else {
        set_card_item_layout((ITUContainer *)*card_container, ITU_LAYOUT_TOP_CENTER);
    }

    hide_card_value((ITUContainer *)*card_container);
    // ======================= 選項方塊 Option Box ==================================

    *pos_y = 180;  // 118 + 58 + 4
    *option_cnt += 1;
}

void add_most_option_with_icon(uint32_t* option_cnt, ITUWidget** card_container, ITUWidget *child, char* text, int* pos_y, uint8_t scroll, int icon_index){

    // ======================= 選項方塊 Option Box ==================================
    creat_card((ITUWidget**)card_container, (ITUWidget*)child);
    set_card_background_alpha((ITUContainer *)*card_container, FOCUSED_CARD_ALPHA);

    set_card_position((ITUContainer *)*card_container, 7, 118);  //118 = 158 - 40

    set_card_rect((ITUContainer *)*card_container, 226, 58);

    if (icon_index != -1) {
        set_card_icon((ITUContainer *)*card_container, 190, 16, icon_index);
    }
    
    set_card_item_textWidth((ITUContainer *)*card_container, 180);
    set_card_item_fontsize((ITUContainer *)*card_container, 22);

    set_card_item((ITUContainer *)*card_container, 9, 14, text, scroll);

    set_card_item_layout((ITUContainer *)*card_container, ITU_LAYOUT_LEFT);

    hide_card_value((ITUContainer *)*card_container);
    // ======================= 選項方塊 Option Box ==================================

    *pos_y = 180;  // 118 + 58 + 4
    *option_cnt += 1;
}

void add_confirm_option(uint32_t* option_cnt, ITUWidget** card_container, ITUWidget *child, char* text, int* pos_y, uint8_t scroll, uint8_t ret_option){

    if (ret_option == true) { // 透過 ret_option 判斷 "Confirm"按鈕 是否改成 "Return"按鈕
        creat_card((ITUWidget**)card_container, (ITUWidget*)child);

        set_card_position((ITUContainer *)*card_container, 7, 220);
        set_card_background_alpha((ITUContainer *)*card_container, DEFAULT_CARD_ALPHA);
        set_card_rect((ITUContainer *)*card_container, 226, 40);
        set_card_icon((ITUContainer *)*card_container, 0, 6, 22); // 22: icon28px_23-left.png

        set_card_item((ITUContainer *)*card_container, 27, 6, (char*)get_str_by_lang("Back", sys_lang), true);
        hide_card_value((ITUContainer *)*card_container);

        *pos_y = 264;  // 220 + 40 + 4
        *option_cnt += 1;
        return;
    }

    // ======================= 確認按鈕 Confirm ==========================================
    creat_card((ITUWidget**)card_container, (ITUWidget*)child);

    set_card_background_alpha((ITUContainer *)*card_container, FOCUSED_CARD_ALPHA);

    set_card_position((ITUContainer *)*card_container, 7, 220);   // 220 = 260 - 40

    set_card_rect((ITUContainer *)*card_container, 226, 40);

    set_card_item_textWidth((ITUContainer *)*card_container, 192);
    set_card_item_fontsize((ITUContainer *)*card_container, 22);
    set_card_item((ITUContainer *)*card_container, 17, 5, text, scroll);

    int w_chk, h_chk;
    ituFtGetTextDimension(text, &w_chk, &h_chk);

    if (w_chk >= 192) {
        set_card_item_layout((ITUContainer *)*card_container, ITU_LAYOUT_LEFT);
    } else {
        set_card_item_layout((ITUContainer *)*card_container, ITU_LAYOUT_TOP_CENTER);
    }

    hide_card_value((ITUContainer *)*card_container);
    // ======================= 確認按鈕 Confirm ==========================================

    *pos_y = 264;  // 220 + 40 + 4
    *option_cnt += 1;
}

void add_few_option(uint32_t* option_cnt, ITUWidget** card_container, ITUWidget *child, char* text, int* pos_y, uint8_t scroll, uint8_t options_amount, uint8_t ret_option){

    if (*option_cnt == 1) {  // 載入 few_option 的第1個選項時,依照選項數量(options_amount) 調整 pos_y (offset)
        if      (options_amount == 4)  *pos_y = 88;
        else if (options_amount == 3)  *pos_y = 132;
        else if (options_amount == 2)  *pos_y = 176;
        else if (options_amount == 1)  *pos_y = 220;
    }

    //printf("options_amount:%d\n", options_amount);

   
    if (*option_cnt == 1) {
        if (ret_option == true) {

            creat_card((ITUWidget**)card_container, (ITUWidget*)child);

            set_card_position((ITUContainer *)*card_container, 7, *pos_y);
            set_card_background_alpha((ITUContainer *)*card_container, DEFAULT_CARD_ALPHA);
            set_card_rect((ITUContainer *)*card_container, 226, 40);
            set_card_icon((ITUContainer *)*card_container, 9, 6, 23);  // 23: icon28px_24-return.png

            hide_card_item((ITUContainer *)*card_container);
            hide_card_value((ITUContainer *)*card_container);

            *pos_y += 44;
            *option_cnt += 1;
            return;
        }
    }

    // ======================= 選項方塊 Option Box ==================================
    creat_card((ITUWidget**)card_container, (ITUWidget*)child);
    set_card_background_alpha((ITUContainer *)*card_container, FOCUSED_CARD_ALPHA);

    set_card_position((ITUContainer *)*card_container, 7, *pos_y);

    set_card_rect((ITUContainer *)*card_container, 226, 40);

    set_card_item_textWidth((ITUContainer *)*card_container, 192);
    set_card_item_fontsize((ITUContainer *)*card_container, 22);

    set_card_item((ITUContainer *)*card_container, 17, 5, text, scroll);

    int w_chk, h_chk;
    ituFtGetTextDimension(text, &w_chk, &h_chk);

    if (w_chk >= 192) {
        set_card_item_layout((ITUContainer *)*card_container, ITU_LAYOUT_LEFT);
    } else {
        set_card_item_layout((ITUContainer *)*card_container, ITU_LAYOUT_TOP_CENTER);
    }

    hide_card_value((ITUContainer *)*card_container);
    // ======================= 選項方塊 Option Box ==================================

    *pos_y += 44;
    *option_cnt += 1;
}

void add_number_option(uint32_t* option_cnt, ITUWidget** card_container, ITUWidget *child, char* text, int* pos_y, uint8_t scroll, uint8_t options_amount){

    uint8_t value_box_amount = options_amount - 1; // -1 扣除 [Confirm Option]

    if (value_box_amount == 4) {
        // ======================= 數值方塊 Value Box [N] ==============================
        int pos_x = 7 + (*option_cnt - 1) * 59;

        creat_card((ITUWidget**)card_container, (ITUWidget*)child);
        set_card_background_alpha((ITUContainer *)*card_container, FOCUSED_CARD_ALPHA);

        set_card_position((ITUContainer *)*card_container, pos_x, 118);

        set_card_rect((ITUContainer *)*card_container, 50, 58);

        set_card_item_textWidth((ITUContainer *)*card_container, 50);
        set_card_item_fontsize((ITUContainer *)*card_container, 60);

        set_card_item((ITUContainer *)*card_container, 0, -10, text, scroll);
        set_card_item_layout((ITUContainer *)*card_container, ITU_LAYOUT_TOP_CENTER);

        hide_card_value((ITUContainer *)*card_container);
        // ======================= 數值方塊 Value Box [N] ==============================
    }

    if (value_box_amount == 3) {
        // ======================= 數值方塊 Value Box [N] ==============================
        int pos_x = 7 + (*option_cnt - 1) * 78;

        creat_card((ITUWidget**)card_container, (ITUWidget*)child);
        set_card_background_alpha((ITUContainer *)*card_container, FOCUSED_CARD_ALPHA);

        set_card_position((ITUContainer *)*card_container, pos_x, 118);

        set_card_rect((ITUContainer *)*card_container, 70, 58);

        set_card_item_textWidth((ITUContainer *)*card_container, 70);
        set_card_item_fontsize((ITUContainer *)*card_container, 60);

        set_card_item((ITUContainer *)*card_container, 0, -10, text, scroll);
        set_card_item_layout((ITUContainer *)*card_container, ITU_LAYOUT_TOP_CENTER);

        hide_card_value((ITUContainer *)*card_container);
        // ======================= 數值方塊 Value Box [N] ==============================
    }

    if (value_box_amount == 2) {
        // ======================= 數值方塊 Value Box [N] ==============================
        int pos_x = 7 + (*option_cnt - 1) * 117;

        creat_card((ITUWidget**)card_container, (ITUWidget*)child);
        set_card_background_alpha((ITUContainer *)*card_container, FOCUSED_CARD_ALPHA);

        set_card_position((ITUContainer *)*card_container, pos_x, 118);

        set_card_rect((ITUContainer *)*card_container, 109, 58);

        set_card_item_textWidth((ITUContainer *)*card_container, 109);
        set_card_item_fontsize((ITUContainer *)*card_container, 60);

        set_card_item((ITUContainer *)*card_container, 0, -10, text, scroll);
        set_card_item_layout((ITUContainer *)*card_container, ITU_LAYOUT_TOP_CENTER);

        hide_card_value((ITUContainer *)*card_container);
        // ======================= 數值方塊 Value Box [N] ==============================
    }

    if (value_box_amount == 1) {
        // ======================= 數值方塊 Value Box [N] ==============================
        int pos_x = 7;

        creat_card((ITUWidget**)card_container, (ITUWidget*)child);
        set_card_background_alpha((ITUContainer *)*card_container, FOCUSED_CARD_ALPHA);

        set_card_position((ITUContainer *)*card_container, pos_x, 118);

        set_card_rect((ITUContainer *)*card_container, 226, 58);

        set_card_item_textWidth((ITUContainer *)*card_container, 226);
        set_card_item_fontsize((ITUContainer *)*card_container, 60);

        set_card_item((ITUContainer *)*card_container, 0, -10, text, scroll);
        set_card_item_layout((ITUContainer *)*card_container, ITU_LAYOUT_TOP_CENTER);

        hide_card_value((ITUContainer *)*card_container);
        // ======================= 數值方塊 Value Box [N] ==============================
    }

    *pos_y = 176;
    *option_cnt += 1;
}

void add_pincode_option(uint32_t* option_cnt, ITUWidget** card_container, ITUWidget *child, char* text, int* pos_y, uint8_t scroll, uint8_t options_amount){

    uint8_t value_box_amount = options_amount - 1; // -1 扣除 [Confirm Option]
    uint8_t text_y_offset = 0;

    if (strcmp(text , "*") == 0) {
        text_y_offset = 11;
    }

    if (value_box_amount == 4) {
        // ======================= 數值方塊 Value Box [N] ==============================
        int pos_x = 7 + (*option_cnt - 1) * 59;

        creat_card((ITUWidget**)card_container, (ITUWidget*)child);
        set_card_background_alpha((ITUContainer *)*card_container, FOCUSED_CARD_ALPHA);

        set_card_position((ITUContainer *)*card_container, pos_x, 118);

        set_card_rect((ITUContainer *)*card_container, 50, 58);

        //set_card_item_textWidth((ITUContainer *)*card_container, 50);
        set_card_item_textWidth((ITUContainer *)*card_container, 60);  // Text width 調寬
        set_card_item_fontsize((ITUContainer *)*card_container, 60);

        //set_card_item((ITUContainer *)*card_container, 0, -10, text, scroll);
        set_card_item((ITUContainer *)*card_container, -5, -10 + text_y_offset, text, scroll); //  Text x -5 (左移)
        set_card_item_layout((ITUContainer *)*card_container, ITU_LAYOUT_TOP_CENTER);

        hide_card_value((ITUContainer *)*card_container);
        // ======================= 數值方塊 Value Box [N] ==============================
    }

    if (value_box_amount == 3) {
        // ======================= 數值方塊 Value Box [N] ==============================
        int pos_x = 7 + (*option_cnt - 1) * 78;

        creat_card((ITUWidget**)card_container, (ITUWidget*)child);
        set_card_background_alpha((ITUContainer *)*card_container, FOCUSED_CARD_ALPHA);

        set_card_position((ITUContainer *)*card_container, pos_x, 118);

        set_card_rect((ITUContainer *)*card_container, 70, 58);

        set_card_item_textWidth((ITUContainer *)*card_container, 70);
        set_card_item_fontsize((ITUContainer *)*card_container, 60);

        set_card_item((ITUContainer *)*card_container, 0, -10, text, scroll);
        set_card_item_layout((ITUContainer *)*card_container, ITU_LAYOUT_TOP_CENTER);

        hide_card_value((ITUContainer *)*card_container);
        // ======================= 數值方塊 Value Box [N] ==============================
    }

    if (value_box_amount == 2) {
        // ======================= 數值方塊 Value Box [N] ==============================
        int pos_x = 7 + (*option_cnt - 1) * 117;

        creat_card((ITUWidget**)card_container, (ITUWidget*)child);
        set_card_background_alpha((ITUContainer *)*card_container, FOCUSED_CARD_ALPHA);

        set_card_position((ITUContainer *)*card_container, pos_x, 118);

        set_card_rect((ITUContainer *)*card_container, 109, 58);

        set_card_item_textWidth((ITUContainer *)*card_container, 109);
        set_card_item_fontsize((ITUContainer *)*card_container, 60);

        set_card_item((ITUContainer *)*card_container, 0, -10, text, scroll);
        set_card_item_layout((ITUContainer *)*card_container, ITU_LAYOUT_TOP_CENTER);

        hide_card_value((ITUContainer *)*card_container);
        // ======================= 數值方塊 Value Box [N] ==============================
    }

    if (value_box_amount == 1) {
        // ======================= 數值方塊 Value Box [N] ==============================
        int pos_x = 7;

        creat_card((ITUWidget**)card_container, (ITUWidget*)child);
        set_card_background_alpha((ITUContainer *)*card_container, FOCUSED_CARD_ALPHA);

        set_card_position((ITUContainer *)*card_container, pos_x, 118);

        set_card_rect((ITUContainer *)*card_container, 226, 58);

        set_card_item_textWidth((ITUContainer *)*card_container, 226);
        set_card_item_fontsize((ITUContainer *)*card_container, 60);

        set_card_item((ITUContainer *)*card_container, 0, -10, text, scroll);
        set_card_item_layout((ITUContainer *)*card_container, ITU_LAYOUT_TOP_CENTER);

        hide_card_value((ITUContainer *)*card_container);
        // ======================= 數值方塊 Value Box [N] ==============================
    }

    *pos_y = 176;
    *option_cnt += 1;
}

void add_number_with_decimal_option(uint32_t* option_cnt, ITUWidget** card_container, ITUWidget *child, char* text, int* pos_y, uint8_t scroll, uint8_t options_amount){

    uint8_t value_box_amount = options_amount - 1; // -1 扣除 [Confirm Option]

    if (value_box_amount == 4) {

        // ======================= 數值方塊 Value Box [N] ==============================
        int pos_x = 7 + (*option_cnt - 1) * 54;

        if ((*option_cnt - 1) == 3) pos_x += 12; // 保留小數點

        creat_card((ITUWidget**)card_container, (ITUWidget*)child);
        set_card_background_alpha((ITUContainer *)*card_container, FOCUSED_CARD_ALPHA);

        set_card_position((ITUContainer *)*card_container, pos_x, 118);

        set_card_rect((ITUContainer *)*card_container, 48, 58);

        set_card_item_textWidth((ITUContainer *)*card_container, 48);
        set_card_item_fontsize((ITUContainer *)*card_container, 60);

        set_card_item((ITUContainer *)*card_container, 0, -10, text, scroll);
        set_card_item_layout((ITUContainer *)*card_container, ITU_LAYOUT_TOP_CENTER);

        hide_card_value((ITUContainer *)*card_container);
        // ======================= 數值方塊 Value Box [N] ==============================

    }

    if (value_box_amount == 3) {
        // ======================= 數值方塊 Value Box [N] ==============================
        int pos_x = 7 + (*option_cnt - 1) * 74;

        if((*option_cnt - 1) == 2) pos_x += 12; // 保留小數點

        creat_card((ITUWidget**)card_container, (ITUWidget*)child);
        set_card_background_alpha((ITUContainer *)*card_container, FOCUSED_CARD_ALPHA);

        set_card_position((ITUContainer *)*card_container, pos_x, 118);

        set_card_rect((ITUContainer *)*card_container, 66, 58);

        set_card_item_textWidth((ITUContainer *)*card_container, 66);
        set_card_item_fontsize((ITUContainer *)*card_container, 60);

        set_card_item((ITUContainer *)*card_container, 0, -10, text, scroll);
        set_card_item_layout((ITUContainer *)*card_container, ITU_LAYOUT_TOP_CENTER);

        hide_card_value((ITUContainer *)*card_container);
        // ======================= 數值方塊 Value Box [N] ==============================
    }

    if (value_box_amount == 2) {
        // ======================= 數值方塊 Value Box [N] ==============================
        int pos_x = 7 + (*option_cnt - 1) * 123;

        creat_card((ITUWidget**)card_container, (ITUWidget*)child);
        set_card_background_alpha((ITUContainer *)*card_container, FOCUSED_CARD_ALPHA);

        set_card_position((ITUContainer *)*card_container, pos_x, 118);

        set_card_rect((ITUContainer *)*card_container, 103, 58);

        set_card_item_textWidth((ITUContainer *)*card_container, 103);
        set_card_item_fontsize((ITUContainer *)*card_container, 60);

        set_card_item((ITUContainer *)*card_container, 0, -10, text, scroll);
        set_card_item_layout((ITUContainer *)*card_container, ITU_LAYOUT_TOP_CENTER);

        hide_card_value((ITUContainer *)*card_container);
        // ======================= 數值方塊 Value Box [N] ==============================
    }

    if (value_box_amount == 1) {
        // ======================= 數值方塊 Value Box [N] ==============================
        int pos_x = 7;

        creat_card((ITUWidget**)card_container, (ITUWidget*)child);
        set_card_background_alpha((ITUContainer *)*card_container, FOCUSED_CARD_ALPHA);

        set_card_position((ITUContainer *)*card_container, pos_x, 118);

        set_card_rect((ITUContainer *)*card_container, 226, 58);

        set_card_item_textWidth((ITUContainer *)*card_container, 226);
        set_card_item_fontsize((ITUContainer *)*card_container, 60);

        set_card_item((ITUContainer *)*card_container, 0, -10, text, scroll);
        set_card_item_layout((ITUContainer *)*card_container, ITU_LAYOUT_TOP_CENTER);

        hide_card_value((ITUContainer *)*card_container);
        // ======================= 數值方塊 Value Box [N] ==============================
    }

    *pos_y = 176;
    *option_cnt += 1;
}

void add_number_with_2decimal_option(uint32_t* option_cnt, ITUWidget** card_container, ITUWidget *child, char* text, int* pos_y, uint8_t scroll, uint8_t options_amount){

    uint8_t value_box_amount = options_amount - 1; // -1 扣除 [Confirm Option]

    if (value_box_amount == 4) {

        // ======================= 數值方塊 Value Box [N] ==============================
        int pos_x = 7 + (*option_cnt - 1) * 54;

        if ((*option_cnt - 1) >= 2) pos_x += 12; // 保留小數點

        creat_card((ITUWidget**)card_container, (ITUWidget*)child);
        set_card_background_alpha((ITUContainer *)*card_container, FOCUSED_CARD_ALPHA);

        set_card_position((ITUContainer *)*card_container, pos_x, 118);

        set_card_rect((ITUContainer *)*card_container, 48, 58);

        set_card_item_textWidth((ITUContainer *)*card_container, 48);
        set_card_item_fontsize((ITUContainer *)*card_container, 60);

        set_card_item((ITUContainer *)*card_container, 0, -10, text, scroll);
        set_card_item_layout((ITUContainer *)*card_container, ITU_LAYOUT_TOP_CENTER);

        hide_card_value((ITUContainer *)*card_container);
        // ======================= 數值方塊 Value Box [N] ==============================

    }

    if (value_box_amount == 3) {
        // ======================= 數值方塊 Value Box [N] ==============================
        int pos_x = 7 + (*option_cnt - 1) * 74;

        if ((*option_cnt - 1) >= 1) pos_x += 12; // 保留小數點

        creat_card((ITUWidget**)card_container, (ITUWidget*)child);
        set_card_background_alpha((ITUContainer *)*card_container, FOCUSED_CARD_ALPHA);

        set_card_position((ITUContainer *)*card_container, pos_x, 118);

        set_card_rect((ITUContainer *)*card_container, 66, 58);

        set_card_item_textWidth((ITUContainer *)*card_container, 66);
        set_card_item_fontsize((ITUContainer *)*card_container, 60);

        set_card_item((ITUContainer *)*card_container, 0, -10, text, scroll);
        set_card_item_layout((ITUContainer *)*card_container, ITU_LAYOUT_TOP_CENTER);

        hide_card_value((ITUContainer *)*card_container);
        // ======================= 數值方塊 Value Box [N] ==============================
    }

    if (value_box_amount == 2) {
        // ======================= 數值方塊 Value Box [N] ==============================
        int pos_x = 7 + (*option_cnt - 1) * 123;

        creat_card((ITUWidget**)card_container, (ITUWidget*)child);
        set_card_background_alpha((ITUContainer *)*card_container, FOCUSED_CARD_ALPHA);

        set_card_position((ITUContainer *)*card_container, pos_x, 118);

        set_card_rect((ITUContainer *)*card_container, 103, 58);

        set_card_item_textWidth((ITUContainer *)*card_container, 103);
        set_card_item_fontsize((ITUContainer *)*card_container, 60);

        set_card_item((ITUContainer *)*card_container, 0, -10, text, scroll);
        set_card_item_layout((ITUContainer *)*card_container, ITU_LAYOUT_TOP_CENTER);

        hide_card_value((ITUContainer *)*card_container);
        // ======================= 數值方塊 Value Box [N] ==============================
    }

    if (value_box_amount == 1) {
        // ======================= 數值方塊 Value Box [N] ==============================
        int pos_x = 7;

        creat_card((ITUWidget**)card_container, (ITUWidget*)child);
        set_card_background_alpha((ITUContainer *)*card_container, FOCUSED_CARD_ALPHA);

        set_card_position((ITUContainer *)*card_container, pos_x, 118);

        set_card_rect((ITUContainer *)*card_container, 226, 58);

        set_card_item_textWidth((ITUContainer *)*card_container, 226);
        set_card_item_fontsize((ITUContainer *)*card_container, 60);

        set_card_item((ITUContainer *)*card_container, 0, -10, text, scroll);
        set_card_item_layout((ITUContainer *)*card_container, ITU_LAYOUT_TOP_CENTER);

        hide_card_value((ITUContainer *)*card_container);
        // ======================= 數值方塊 Value Box [N] ==============================
    }

    *pos_y = 176;
    *option_cnt += 1;
}


void add_date_option(uint32_t* option_cnt, ITUWidget** card_container, ITUWidget *child, char* text, int* pos_y, uint8_t scroll){

    // ======================= 數值方塊 Value Box [N] ==============================
    int pos_x = 7 + (*option_cnt - 1) * 123;

    creat_card((ITUWidget**)card_container, (ITUWidget*)child);
    set_card_background_alpha((ITUContainer *)*card_container, FOCUSED_CARD_ALPHA);

    set_card_position((ITUContainer *)*card_container, pos_x, 118);

    set_card_rect((ITUContainer *)*card_container, 103, 58);

    set_card_item_textWidth((ITUContainer *)*card_container, 103);
    set_card_item_fontsize((ITUContainer *)*card_container, 40);

    set_card_item((ITUContainer *)*card_container, 0, 3, text, scroll);
    set_card_item_layout((ITUContainer *)*card_container, ITU_LAYOUT_TOP_CENTER);

    hide_card_value((ITUContainer *)*card_container);
    // ======================= 數值方塊 Value Box [N] ==============================

    *pos_y = 176;
    *option_cnt += 1;
}

void add_eshift_adj_option(uint32_t* option_cnt, ITUWidget** card_container, ITUWidget *child, char* text, int* pos_y, uint8_t scroll){

    uint8_t value_box_amount = 2;

    if (value_box_amount == 2) {
        // ======================= 數值方塊 Value Box [N] ==============================
        int pos_x = 7 + (*option_cnt - 1) * 117;

        creat_card((ITUWidget**)card_container, (ITUWidget*)child);
        set_card_background_alpha((ITUContainer *)*card_container, FOCUSED_CARD_ALPHA);

        set_card_position((ITUContainer *)*card_container, pos_x, 118);

        set_card_rect((ITUContainer *)*card_container, 109, 58);

        set_card_item_textWidth((ITUContainer *)*card_container, 109);
        set_card_item_fontsize((ITUContainer *)*card_container, 60);

        set_card_item((ITUContainer *)*card_container, 0, -10, text, scroll);
        set_card_item_layout((ITUContainer *)*card_container, ITU_LAYOUT_TOP_CENTER);

        hide_card_value((ITUContainer *)*card_container);
        // ======================= 數值方塊 Value Box [N] ==============================
    }

    *pos_y = 176;
    *option_cnt += 1;
}

void add_date_year_option(uint32_t* option_cnt, ITUWidget** card_container, ITUWidget *child, char* text, int* pos_y, uint8_t scroll){

    // ======================= 數值方塊 Value Box [N] ==============================
    int pos_x = 7 + (*option_cnt - 1) * 123;

    creat_card((ITUWidget**)card_container, (ITUWidget*)child);
    set_card_background_alpha((ITUContainer *)*card_container, FOCUSED_CARD_ALPHA);

    set_card_position((ITUContainer *)*card_container, pos_x, 118);

    set_card_rect((ITUContainer *)*card_container, 103, 58);

    set_card_item_textWidth((ITUContainer *)*card_container, 103);
    set_card_item_fontsize((ITUContainer *)*card_container, 60);

    set_card_item((ITUContainer *)*card_container, 0, -10, text, scroll);
    set_card_item_layout((ITUContainer *)*card_container, ITU_LAYOUT_TOP_CENTER);

    hide_card_value((ITUContainer *)*card_container);
    // ======================= 數值方塊 Value Box [N] ==============================

    *pos_y = 176;
    *option_cnt += 1;
}

void add_time_option(uint32_t* option_cnt, ITUWidget** card_container, ITUWidget *child, char* text, int* pos_y, uint8_t scroll){

    // ======================= 數值方塊 Value Box [N] ==============================
    int pos_x = 7 + (*option_cnt - 1) * 123;

    creat_card((ITUWidget**)card_container, (ITUWidget*)child);
    set_card_background_alpha((ITUContainer *)*card_container, FOCUSED_CARD_ALPHA);

    set_card_position((ITUContainer *)*card_container, pos_x, 118);

    set_card_rect((ITUContainer *)*card_container, 103, 58);

    set_card_item_textWidth((ITUContainer *)*card_container, 103);
    set_card_item_fontsize((ITUContainer *)*card_container, 60);

    set_card_item((ITUContainer *)*card_container, 0, -10, text, scroll);
    set_card_item_layout((ITUContainer *)*card_container, ITU_LAYOUT_TOP_CENTER);

    hide_card_value((ITUContainer *)*card_container);
    // ======================= 數值方塊 Value Box [N] ==============================

    *pos_y = 176;
    *option_cnt += 1;
}
// ================== New ================================================================================================================

// ================================= Menu Option =========================================================

