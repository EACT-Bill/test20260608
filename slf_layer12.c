#include <assert.h>
#include "scene.h"
#pragma execution_character_set("utf-8")

uint8_t slf_ui_visible = false;

uint8_t scan_index = 0;

ITULayer      *Slf_Layer12;
ITUBackground *Slf_Background1;
ITUText       *Slf_Title_Text1;
ITUText       *Slf_SubTitle_Text1;
ITUText       *Slf_SubTitle_Text2;
ITUScrollText *Slf_Title_ScrollText1;

ITUContainer  *Slf_Card_Template_Container;
ITUBackground *Slf_Card_Template_Background;
ITUScrollText *Slf_Card_Item_Template_ScrollText;
ITUText       *Slf_Card_Item_Template_Text;
ITUText       *Slf_Card_Value_Template_Text;

ITUContainer  *Slf_Cards_Container;
ITUBackground *Slf_Cards_Background;

ITUBackground *Slf_ScrollBar_Track_Background;
ITUBackground *Slf_ScrollBar_Thumb_Background;

ITUTextBox *Slf_Description_TextBox8;

ITUContainer *IncArrow_icon_container = NULL;
ITUContainer *DecArrow_icon_container = NULL;

ITUText *Slf_SymbolText1;

ITUContainer *Slf_icon128px_Container;

ITUText *Slf_Description_Texts[MAX_LINES];

MenuItem *menu        = NULL;
MenuItem *return_menu = NULL;

static Slf_Event_Handler_t slf_event_handler = NULL;

static uint8_t slf_hide_delay_cnt = 0;

static uint8_t slf_no_touch_timeout = 0;

static Slf_EventType_t     scan_evt_buffer = SLF_EVT_SCAN_NONE;
static AccessoryScanResult scan_result     = {0};
static AccessoryModule     bond_accessory  = {0};

void set_slf_no_touch_timeout(uint8_t time_sec) {
    slf_no_touch_timeout = time_sec;

    if (time_sec == 0) {  // 收到SG20丟di_mod=0x11 倒數強制顯示0
        if (menu != NULL) {
            // 正處於 Auto Lock自動上鎖倒數畫面
            if (strcmp(menu->title, "Auto Lock") == 0 && menu->number_value == 0xBF0) {
                RefreshCardsByMenuItem(menu);
            }
        }
    }
}

void countDown_slf_no_touch_timeout() {
    // 正處於 Auto Lock自動上鎖倒數畫面
    if (menu != NULL) {
        if (strcmp(menu->title, "Auto Lock") == 0 && menu->number_value == 0xBF0) {
            if (slf_no_touch_timeout > 0) {
                slf_no_touch_timeout--;
            }
            RefreshCardsByMenuItem(menu);
        }
    }
}

static uint8_t brightness = 0xFF;

static uint16_t return_delay_cnt = 0;

uint32_t date_year_chk  = 0;
uint8_t  date_month_chk = 0;
uint8_t  date_day_chk   = 0;

uint8_t time_hour_chk   = 0;
uint8_t time_minute_chk = 0;

#define TPMS_UPPER_LIMIT_PSI_MAX 135
#define TPMS_LOWER_LIMIT_PSI_MIN 0

#define TPMS_UPPER_LIMIT_BAR_MAX 931
#define TPMS_LOWER_LIMIT_BAR_MIN 0

void set_return_delay_cnt(uint16_t cnt) {
    return_delay_cnt = cnt;
}

uint16_t get_return_delay_cnt() {
    return return_delay_cnt;
}

uint8_t *get_slf_brightness() {
    return &brightness;
}

Slf_Event_Handler_t *get_slf_event_handler() {
    return &slf_event_handler;
}

void register_Slf_Event_handler(Slf_Event_Handler_t handler) {
    slf_event_handler = handler;
}

#define SIGNAL_LEVEL_1 0  // Weak
#define SIGNAL_LEVEL_2 1  // Fair
#define SIGNAL_LEVEL_3 2  // Good
#define SIGNAL_LEVEL_4 3  // Strong

static const uint8_t icon36px_signal[] = {
    [SIGNAL_LEVEL_1] = 32,
    [SIGNAL_LEVEL_2] = 33,
    [SIGNAL_LEVEL_3] = 34,
    [SIGNAL_LEVEL_4] = 35,
};

#define SCAN_DEVICE_NUM 7

const char *Scan_List_Demo[SCAN_DEVICE_NUM] = {
    [0] = "RideControl Ergo 5(D1:00:FF:CA:BA:FF)",
    [1] = "RideControl Ergo 5(D2:B2:BF:6C:11:CB)",
    [2] = "RideControl Ergo 5(D3:A2:CC:3F:10:AF)",
    [3] = "RideControl Ergo 5(D4:B3:3F:07:6A:EF)",
    [4] = "RideControl Ergo 5(D5:E1:5E:79:6A:FF)",
    [5] = "RideControl Ergo 5(D6:2B:E8:89:2A:FF)",
    [6] = "RideControl Ergo 5(D7:A3:8A:6A:C4:FF)"};

#define ACCESSORY_TYPE_NUM 2

#define TIRE_CHECKER 0
#define REMOTE_AIR 1

const char *Acc_type_List[ACCESSORY_TYPE_NUM] = {
    [TIRE_CHECKER] = "Aegis",
    [REMOTE_AIR]   = "RideControl",
};

#define AEGIS_MODEL_NUM 1

const char *aegis_model_List[AEGIS_MODEL_NUM] = {
    [0] = "Aegis Tire Checker",
    // [1] = "Aegis Tire Checker 2.0",
};

#define RIDECONTROL_MODEL_NUM 1

const char *ridecontrol_model_List[RIDECONTROL_MODEL_NUM] = {
    [0] = "RideControl Ergo 5",
    // [1] = "RideControl Ergo 6",
};

static uint8_t options_select_index = 0;

#define MONTH_NUM 12
const char *Month[MONTH_NUM] = {
    [0]  = "JAN",
    [1]  = "FEB",
    [2]  = "MAR",
    [3]  = "APR",
    [4]  = "MAY",
    [5]  = "JUN",
    [6]  = "JUL",
    [7]  = "AUG",
    [8]  = "SEP",
    [9]  = "OCT",
    [10] = "NOV",
    [11] = "DEC"};

const char *getMonth_str(int month) {
    if (month < 1 || month > 12) {
        return "Invalid month";
    }

    int index = month - 1;
    return Month[index];
}

// 檢查是否是閏年
uint8_t isLeapYear(uint32_t year) {
    if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) {
        return true;
    }
    return false;
}

// 獲取月份天數
uint8_t getDaysInMonth(uint32_t year, uint8_t month) {
    if (month < 1 || month > 12) {
        return -1;  // 無效月份
    }

    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    // 如果是二月且是閏年
    if (month == 2 && isLeapYear(year)) {
        return 29;
    }

    return daysInMonth[month - 1];
}

uint8_t get_tpms_unit() {
    uint8_t tpms_unit = 0;  // 0 預設，走系統Default  1 公制 (kg, km, °C, bar, etc.)  2 英制 (lbs, mile, °F, psi, etc.)
    SLF_EVENT_HANDLER(SLF_EVT_GET_TPMS_UNIT, (void *)&tpms_unit);

    if (tpms_unit == 0) {   // 使用全域單位
        return sys_unit;
    }
    else {                  // 使用獨立單位
        if (tpms_unit == 1)
            return 0;       // 0:公制
        else if (tpms_unit == 2)
            return 1;       // 1:英制
    }
}

void Restore_Default() {
    Default_DataScreens();

    dayMode_value      = 8;
    nightMode_value    = 2;
    fixMode_value      = 6;
    sys_backlight_auto = 1;

    sys_lang   = LANG_EN;
    sys_unit   = 0;  // 0:Metric
    focus_page = 0;
}

static int round_div(int a, int b) {
    // 進行四捨五入
    if (a % b >= b / 2) {
        return a / b + 1;
    }
    else {
        return a / b;
    }
}

void Hide_DescriptionBlock() {
    // ==================  文字敘述區塊 =============================================
    ituWidgetSetPosition(Slf_Description_TextBox8, 240, 320);
    // ==================  文字敘述區塊 =============================================
}

void Slf_showMultiLinesText(ITUText **Description_Texts, char *string, uint16_t frame_width, uint8_t font_size, uint8_t pos_x, uint8_t pos_y, uint8_t letterSpacing) {
    MultiTextBuffer_t multi_textbuf;

    splitTextStringToMultiTextBufferByWidth((char *)string, frame_width, font_size, &multi_textbuf, letterSpacing);

    Hide_DescriptionBlock();

    for (int i = 0; i < MAX_LINES; i++) {
        if (Description_Texts[i]) {
            ituWidgetSetPosition(Description_Texts[i], 240, 320);
            ituTextSetFontSize(Description_Texts[i], font_size);
            Description_Texts[i]->letterSpacing = letterSpacing;
        }
    }

    for (int i = 0; i < multi_textbuf.line_cnt; i++) {
        ituWidgetSetPosition(Description_Texts[i], pos_x, pos_y + (i * (font_size + 3)));
        ituTextSetString(Description_Texts[i], multi_textbuf.lines[i]);
    }
}

void Slf_hideMultiLinesText() {
    // 先把MAX_LINES個 Text 移動到畫面外
    for (int i = 0; i < MAX_LINES; i++) {
        if (Slf_Description_Texts[i]) {
            ituWidgetSetPosition(Slf_Description_Texts[i], 240, 320);
        }
    }
}

void Slf_MultiLinesText_offsetPosition(int16_t x_offset, int16_t y_offset) {
    for (int i = 0; i < MAX_LINES; i++) {
        if (Slf_Description_Texts[i]) {
            ituWidgetSetPosition(Slf_Description_Texts[i], Slf_Description_Texts[i]->widget.rect.x + x_offset, Slf_Description_Texts[i]->widget.rect.y + y_offset);
        }
    }
}

static uint8_t sys_power_lock_chk           = 0xFF;
static uint8_t sys_auto_lock_chk            = 0xFF;  // {0: 30s}, {1: 60s}, {2: 120s}, {3: Off}
static uint8_t sys_op_sound_of_lock_chk     = 0xFF;
static uint8_t sys_motion_alarm_of_lock_chk = 0xFF;

void storeCurrentElockSettingsToBuffer() {
    // E-Lock Settings相關參數暫存
    sys_power_lock_chk           = sys_power_lock;
    sys_auto_lock_chk            = sys_auto_lock;
    sys_op_sound_of_lock_chk     = sys_op_sound_of_lock;
    sys_motion_alarm_of_lock_chk = sys_motion_alarm_of_lock;
}

bool isElockSettingsModified() {
    bool result = false;

    //  回傳E-Lock Settings相關參數是否被修改
    if (sys_power_lock_chk != sys_power_lock) result = true;
    if (sys_auto_lock_chk != sys_auto_lock) result = true;
    if (sys_op_sound_of_lock_chk != sys_op_sound_of_lock) result = true;
    if (sys_motion_alarm_of_lock_chk != sys_motion_alarm_of_lock) result = true;

    return result;
}

void slf_send_eLock_setting_protobuf_to_sg20() {
    printf("========= Send E-Lock Setting Protobuf to SG20 here ==============\n");

    if (isElockSettingsModified()) {
        SLF_EVENT_HANDLER(SLF_EVT_SEND_ELOCK_RELATED_SETTINGS_TO_SG, NULL);
        return_delay_cnt = 41;  // 41 = 0.7s
    }
}

void Slf_Layer_init() {
    if (!Slf_Layer12) {
        Slf_Layer12 = ituSceneFindWidget(&theScene, "Slf_Layer12");
        assert(Slf_Layer12);
    }

    if (!Slf_Title_ScrollText1) {
        Slf_Title_ScrollText1 = ituSceneFindWidget(&theScene, "Slf_Title_ScrollText1");
        assert(Slf_Title_ScrollText1);
    }

    if (!Slf_Title_Text1) {
        Slf_Title_Text1 = ituSceneFindWidget(&theScene, "Slf_Title_Text1");
        assert(Slf_Title_Text1);
    }

    if (!Slf_Background1) {
        Slf_Background1 = ituSceneFindWidget(&theScene, "Slf_Background1");
        assert(Slf_Background1);

        Slf_Background1->icon.widget.color.alpha = 0;  // 將背景設成100%透明

        com_widgets_init();

        // =======================  Increase Arrow 上箭頭 ============================================
        ituContainerClone((ITUWidget *)com_icon28px_Container, (ITUWidget **)&IncArrow_icon_container);
        ituWidgetAdd(Slf_Background1, IncArrow_icon_container);

        ituWidgetSetPosition(IncArrow_icon_container, 240, 320);  // 先移到畫面外
        extract_InternalIcon_toContainer_fromSprite_byIndex(IncArrow_icon_container, icon28px, 31);
        // =======================  Increase Arrow 上箭頭 ============================================

        // =======================  Decrease  Arrow 下箭頭 ============================================
        ituContainerClone((ITUWidget *)com_icon28px_Container, (ITUWidget **)&DecArrow_icon_container);
        ituWidgetAdd(Slf_Background1, DecArrow_icon_container);

        ituWidgetSetPosition(DecArrow_icon_container, 240, 320);  // 先移到畫面外
        extract_InternalIcon_toContainer_fromSprite_byIndex(DecArrow_icon_container, icon28px, 30);
        // =======================  Decrease  Arrow 下箭頭 ============================================
    }

    if (Slf_Title_Text1) {
        // 先複製 MAX_LINES 個 Text 移動到畫面外
        for (int i = 0; i < MAX_LINES; i++) {
            if (!Slf_Description_Texts[i]) {
                uint8_t name[50];
                sprintf(name, "Slf_Description_Texts_%d", i);
                ituTextClone((ITUWidget *)Slf_Title_Text1, (ITUWidget **)&Slf_Description_Texts[i]);
                ituWidgetSetName(Slf_Description_Texts[i], name);
                ituWidgetAdd(Slf_Background1, Slf_Description_Texts[i]);
                ituWidgetSetPosition(Slf_Description_Texts[i], 240, 320);
                ituTextSetFontSize(Slf_Description_Texts[i], 18);
                Slf_Description_Texts[i]->layout = ITU_LAYOUT_TOP_LEFT;
            }
        }
    }

    if (Slf_Title_Text1) {
        //==================== 複製一個  Slf_Title_Text1 -> Slf_SubTitle_Text1 ==========================
        ituTextClone((ITUWidget *)Slf_Title_Text1, (ITUWidget **)&Slf_SubTitle_Text1);
        ituWidgetSetName(Slf_SubTitle_Text1, "Slf_SubTitle_Text1");
        ituWidgetAdd(Slf_Background1, Slf_SubTitle_Text1);
        ituWidgetSetPosition(Slf_SubTitle_Text1, 240, 320);  // 先移到畫面外

        //==================== 複製一個  Slf_Title_Text1 -> Slf_SubTitle_Text2 ==========================
        ituTextClone((ITUWidget *)Slf_Title_Text1, (ITUWidget **)&Slf_SubTitle_Text2);
        ituWidgetSetName(Slf_SubTitle_Text2, "Slf_SubTitle_Text2");
        ituWidgetAdd(Slf_Background1, Slf_SubTitle_Text2);
        ituWidgetSetPosition(Slf_SubTitle_Text2, 240, 320);  // 先移到畫面外
    }

    if (!Slf_Card_Template_Container) {
        Slf_Card_Template_Container = ituSceneFindWidget(&theScene, "Slf_Card_Template_Container");
        assert(Slf_Card_Template_Container);

        ITUContainer *icon_container = NULL;

        ituContainerClone((ITUWidget *)com_icon28px_Container, (ITUWidget **)&icon_container);
        ituWidgetAdd(Slf_Card_Template_Container, icon_container);
    }

    if (!Slf_Cards_Container) {
        Slf_Cards_Container = ituSceneFindWidget(&theScene, "Slf_Cards_Container");
        assert(Slf_Cards_Container);
    }

    if (!Slf_Cards_Background) {
        Slf_Cards_Background = ituSceneFindWidget(&theScene, "Slf_Cards_Background");
        assert(Slf_Cards_Background);
    }

    if (!Slf_ScrollBar_Track_Background) {
        Slf_ScrollBar_Track_Background = ituSceneFindWidget(&theScene, "Slf_ScrollBar_Track_Background");
        assert(Slf_ScrollBar_Track_Background);

        ituWidgetSetVisible(Slf_ScrollBar_Track_Background, false);
    }

    if (!Slf_ScrollBar_Thumb_Background) {
        Slf_ScrollBar_Thumb_Background = ituSceneFindWidget(&theScene, "Slf_ScrollBar_Thumb_Background");
        assert(Slf_ScrollBar_Thumb_Background);
    }

    if (!Slf_SymbolText1) {
        Slf_SymbolText1 = ituSceneFindWidget(&theScene, "Slf_SymbolText1");
        assert(Slf_SymbolText1);
    }

    if (!Slf_icon128px_Container) {
        Slf_icon128px_Container = ituSceneFindWidget(&theScene, "Slf_icon128px_Container");
        assert(Slf_icon128px_Container);
    }

    if (!Slf_Description_TextBox8) {
        Slf_Description_TextBox8 = ituSceneFindWidget(&theScene, "Slf_Description_TextBox8");
        assert(Slf_Description_TextBox8);

        Slf_Description_TextBox8->text.bgColor.alpha = 0;  // 描述區塊背景透明
    }
}

void displayDefault_DescriptionBlock() {
    // ==================  文字敘述區塊 =============================================
    ituWidgetSetPosition(Slf_Description_TextBox8, 7, 54);
    Slf_Description_TextBox8->text.widget.rect.width  = 226;
    Slf_Description_TextBox8->text.widget.rect.height = 140;

    ituTextBoxSetString(Slf_Description_TextBox8, "{Description}");
    Slf_Description_TextBox8->text.widget.color  = (ITUColor){0xFF, 255, 255, 255};
    Slf_Description_TextBox8->text.letterSpacing = 1;
    Slf_Description_TextBox8->lineHeight         = 20;
    // ==================  文字敘述區塊 =============================================
}

void DescriptionBlock_SetString(char *string) {
    Slf_showMultiLinesText(Slf_Description_Texts, string, 226, 16, 7, 54, 1);

    // ituTextBoxSetString(Slf_Description_TextBox8, string);
    // Slf_Description_TextBox8->text.letterSpacing = 1;
    // Slf_Description_TextBox8->text.widget.color = (ITUColor){ 0xFF, 255, 255, 255 };
}

void displayDefault_IncDecArrowIcon() {
    ituWidgetSetPosition(IncArrow_icon_container, 106, 124);  // 顯示上箭頭
    ituWidgetSetPosition(DecArrow_icon_container, 106, 222);  // 顯示下箭頭
    IncArrow_icon_container->widget.alpha = 255;
    DecArrow_icon_container->widget.alpha = 255;
}

uint32_t options_num = 0;
uint32_t focus_idx   = 0;

// ---------------------------------------------------------------------------------------------
void Set_OptionValueByMenuItem(char *value_text, uint16_t size_of_value, MenuItem *menu) {
    if (strcmp(menu->title, "ANT+ Broadcast") == 0) {
        if (strcmp(menu->parent->title, "System") == 0) {
            // ===================== get ant_broadcast =============================
            uint8_t ant_broadcast = 0;
            SLF_EVENT_HANDLER(SLF_EVT_GET_ANT_BROADCAST, (void *)&ant_broadcast);
            // ===================== get ant_broadcast =============================

            if (ant_broadcast) {
                // ===================== get ant_lev_id =======================
                uint32_t ant_lev_id = 0;
                SLF_EVENT_HANDLER(SLF_EVT_GET_ANT_LEV_ID, (void *)&ant_lev_id);
                // ===================== get ant_lev_id =======================
                sprintf(value_text, "ID: %05d", ant_lev_id);
            }
            else {
                sprintf(value_text, "%s", (char *)get_str_by_lang("Off", sys_lang));
            }

            return;
        }
    }

    if (strcmp(menu->title, "Auto Lock") == 0) {
        if (strcmp(menu->parent->title, "E-Lock Settings") == 0) {
            uint8_t no_touch_timeout;
            uint8_t reminder_timeout;

            // {0: 30s}, {1: 60s}, {2: 120s}, {3: Off}
            if (sys_auto_lock == 0) {
                no_touch_timeout = 30;
                reminder_timeout = 10;
            }
            if (sys_auto_lock == 1) {
                no_touch_timeout = 60;
                reminder_timeout = 30;
            }
            if (sys_auto_lock == 2) {
                no_touch_timeout = 120;
                reminder_timeout = 30;
            }

            if (sys_auto_lock >= 0 && sys_auto_lock <= 2) {
                sprintf(value_text, "%d %s, %d %s %s", no_touch_timeout, (char *)get_str_by_lang("Seconds", sys_lang), reminder_timeout, (char *)get_str_by_lang("Seconds", sys_lang), (char *)get_str_by_lang("Reminder", sys_lang));
            }
            else if (sys_auto_lock == 3) {
                sprintf(value_text, "%s", (char *)get_str_by_lang("Off", sys_lang));
            }

            return;
        }
    }

    // ================================ Settings/Data Screen/Screen N ==================================================================
    if (strcmp(menu->title, "Screen ") == 0) {
        if (strcmp(menu->parent->title, "Screen layout") == 0) {
            uint8_t index = (menu->title_id - 1);
            char    field_str[100];

            gen_field_string(data_screens[index].field_num, sys_lang, field_str, sizeof(field_str));  // 1 field, 2 field ...

            char datafield_str[200] = "";

            for (int j = 0; j < data_screens[index].field_num; j++) {
                sprintf(datafield_str, "%s%s ", datafield_str, get_str_by_lang((char *)data_screens[index].field_data[j], sys_lang));

                if (j != (data_screens[index].field_num - 1)) sprintf(datafield_str, "%s| ", datafield_str);
            }
            sprintf(value_text, "%s | %s", field_str, datafield_str);
        }
    }
    // ================================ Settings/Data Screen/Screen N ==================================================================

    // ============================= Settings/Data Screen/Edit screen/Style =======================================================
    if (strcmp(menu->title, "Style") == 0) {
        if (strcmp(menu->parent->title, "Edit screen") == 0) {
            uint8_t index = menu->parent->title_id - 1;

            gen_field_string(data_screens[index].field_num, sys_lang, value_text, size_of_value);  // 1 field, 2 field ...
        }
    }
    // ============================= Settings/Data Screen/Edit screen/Style =======================================================

    // ============================= Settings/Data Screen/Edit screen/Field N ===========================================
    if (strcmp(menu->title, "Field ") == 0) {
        if (strcmp(menu->parent->title, "Edit screen") == 0) {
            uint8_t index       = menu->parent->title_id - 1;
            uint8_t field_index = menu->title_id - 1;

            sprintf(value_text, "%s", get_str_by_lang((char *)data_screens[index].field_data[field_index], sys_lang));
        }
    }
    // ============================= Settings/Data Screen/Edit screen/Field N ===========================================

    // ================ Settings/System/Language ===================
    if (strcmp(menu->title, "Language") == 0) {
        if (strcmp(menu->parent->title, "System") == 0) {
            sprintf(value_text, "%s", get_language_string(sys_lang));
        }
    }
    // ================ Settings/System/Language ===================

    // ================ Settings/System/Unit =============================
    if (strcmp(menu->title, "Unit") == 0) {
        if (strcmp(menu->parent->title, "System") == 0) {
            sprintf(value_text, "%s", get_unit_string(sys_lang, sys_unit));
        }
    }
    // ================ Settings/Data System/Unit =============================

    // ================ Screen backlight/Day Brightness =================
    if (strcmp(menu->title, "Day Brightness") == 0) {
        if (strcmp(menu->parent->title, "Brightness") == 0) {
            sprintf(value_text, "%d", dayMode_value);
        }
    }
    // ================ Screen backlight/Day Brightness =================

    // ================ Screen backlight/Night Brightness =================
    if (strcmp(menu->title, "Night Brightness") == 0) {
        if (strcmp(menu->parent->title, "Brightness") == 0) {
            sprintf(value_text, "%d", nightMode_value);
        }
    }
    // ================ Screen backlight/Night Brightness =================

    // ============ Screen backlight/Fixed backlight ==============
    if (strcmp(menu->title, "Fixed backlight") == 0) {
        if (strcmp(menu->parent->title, "Brightness") == 0) {
            sprintf(value_text, "%d", fixMode_value);
        }
    }
    // ============ Screen backlight/Fixed backlight ==============

    // ================ Screen backlight/Brightness Mode =================
    if (strcmp(menu->title, "Brightness Mode") == 0) {
        if (strcmp(menu->parent->title, "Brightness") == 0) {
            uint8_t brightnessMode = 0;
            SLF_EVENT_HANDLER(SLF_EVT_GET_BRIGHTNESS_MODE, (void *)&brightnessMode);

            if (brightnessMode == 1) {       // Auto = 1
                sprintf(value_text, "%s", (char *)get_str_by_lang("Auto", sys_lang));
            }
            else if (brightnessMode == 2) {  // Day  = 2
                sprintf(value_text, "%s", (char *)get_str_by_lang("Day mode", sys_lang));
            }
            else if (brightnessMode == 3) {  // Night = 3
                sprintf(value_text, "%s", (char *)get_str_by_lang("Night mode", sys_lang));
            }
        }
    }
    // ================ Screen backlight/Brightness Mode =================

    // ================ Date & Time/Date =========================================
    if (strcmp(menu->title, "Date") == 0) {
        if (strcmp(menu->parent->title, "Date & Time") == 0) {
            sprintf(value_text, "%d-%02d-%02d", date_year, date_month, date_day);
        }
    }
    // ================ Date & Time/Date =========================================

    // ================ Date & Time/Time ============================
    if (strcmp(menu->title, "Time") == 0) {
        if (strcmp(menu->parent->title, "Date & Time") == 0) {
            sprintf(value_text, "%02d:%02d", time_hour, time_minute);
        }
    }
    // ================ Date & Time/Time ============================

    // ================ Settings/Trip/Current trip dist ============================
    if (strcmp(menu->title, "Trip distance") == 0) {
        if (strcmp(menu->parent->title, "Trip data") == 0) {
            uint16_t dist = 0;

            // 發 callback 去問 trip distance
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_CURRENT_TRIP_DIST, (void *)&dist);

            uint16_t integer_part = dist / 10;
            uint16_t demical_part = dist % 10;

            sprintf(value_text, "%d.%d km", integer_part, demical_part);
        }
    }
    // ================ Settings/Trip/Current trip dist ============================

    if (strcmp(menu->title, "Tire pressure upper limit") == 0) {
        if (strcmp(menu->parent->title, "Front Tire Checker") == 0) {
            uint16_t psi_max = 1300;  // 0.1 psi

            // 發 callback 去問 psi_max
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_GIANT_TPMS_FRONT_UPPER_LIMIT, (void *)&psi_max);

            uint8_t config_unit = get_tpms_unit();                         // 0:公制 1:英制

            uint16_t bar_max = round_div((psi_max * 10000 * 10), 145038);  // 0.1 psi -> 0.01 bar

            if (config_unit == 1) {
                sprintf(value_text, "%d psi", psi_max / 10);               // 0.1 psi -> psi
            }
            else if (config_unit == 0) {
                uint16_t Bar_integer_part = bar_max / 100;
                uint16_t Bar_decimal_part = (bar_max % 100);
                sprintf(value_text, "%d.%02d bar", Bar_integer_part, Bar_decimal_part);
            }
        }
    }

    if (strcmp(menu->title, "Tire pressure lower limit") == 0) {
        if (strcmp(menu->parent->title, "Front Tire Checker") == 0) {
            uint16_t psi_min = 150;  // 0.1 psi

            // 發 callback 去問 psi_min
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_GIANT_TPMS_FRONT_LOWER_LIMIT, (void *)&psi_min);

            uint8_t config_unit = get_tpms_unit();                         // 0:公制 1:英制

            uint16_t bar_min = round_div((psi_min * 10000 * 10), 145038);  // 0.1 psi -> 0.01 bar

            if (config_unit == 1) {
                sprintf(value_text, "%d psi", psi_min / 10);               // 0.1 psi -> psi
            }
            else if (config_unit == 0) {
                uint16_t Bar_integer_part = bar_min / 100;
                uint16_t Bar_decimal_part = (bar_min % 100);
                sprintf(value_text, "%d.%02d bar", Bar_integer_part, Bar_decimal_part);
            }
        }
    }

    if (strcmp(menu->title, "Tire pressure upper limit") == 0) {
        if (strcmp(menu->parent->title, "Rear Tire Checker") == 0) {
            uint16_t psi_max = 1300;  // 0.1 psi

            // 發 callback 去問 psi_max
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_GIANT_TPMS_REAR_UPPER_LIMIT, (void *)&psi_max);

            uint8_t config_unit = get_tpms_unit();                         // 0:公制 1:英制

            uint16_t bar_max = round_div((psi_max * 10000 * 10), 145038);  // 0.1 psi -> 0.01 bar

            if (config_unit == 1) {
                sprintf(value_text, "%d psi", psi_max / 10);               // 0.1 psi -> psi
            }
            else if (config_unit == 0) {
                uint16_t Bar_integer_part = bar_max / 100;
                uint16_t Bar_decimal_part = (bar_max % 100);
                sprintf(value_text, "%d.%02d bar", Bar_integer_part, Bar_decimal_part);
            }
        }
    }

    if (strcmp(menu->title, "Tire pressure lower limit") == 0) {
        if (strcmp(menu->parent->title, "Rear Tire Checker") == 0) {
            uint16_t psi_min = 150;  // 0.1 psi

            // 發 callback 去問 psi_min
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_GIANT_TPMS_REAR_LOWER_LIMIT, (void *)&psi_min);

            uint8_t config_unit = get_tpms_unit();                         // 0:公制 1:英制

            uint16_t bar_min = round_div((psi_min * 10000 * 10), 145038);  // 0.1 psi -> 0.01 bar

            if (config_unit == 1) {
                sprintf(value_text, "%d psi", psi_min / 10);               // 0.1 psi -> psi
            }
            else if (config_unit == 0) {
                uint16_t Bar_integer_part = bar_min / 100;
                uint16_t Bar_decimal_part = (bar_min % 100);
                sprintf(value_text, "%d.%02d bar", Bar_integer_part, Bar_decimal_part);
            }
        }
    }

    if (strcmp(menu->title, "Frame number") == 0) {
        if (strcmp(menu->parent->title, "Bike details") == 0) {
            uint8_t fn[18] = "Unknown";

            // 發 callback 去問 Frame Number
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_FRAME_NUMBER, (void *)fn);

            // ===== 去除 字串尾端的空格 符號 ====
            for (int i = 17; i > 0; i--) {
                if (fn[i] > 0x20) {
                    break;
                }
                else if (fn[i] == 0x20) {
                    fn[i] = '\0';
                }
            }

            memcpy(value_text, fn, sizeof(fn));
        }
    }

    if (strcmp(menu->title, "ODO") == 0) {
        if (strcmp(menu->parent->title, "Bike details") == 0) {
            uint32_t dist_km = 0;

            // 發 callback 去問 ODO
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_ODO_KM, (void *)&dist_km);

            if (sys_unit == 0) {       // 公制 顯示公里 km
                sprintf(value_text, "%d km", dist_km);
            }
            else if (sys_unit == 1) {  // 英制  顯示英里 mi
                uint32_t dist_mi;

                dist_mi = (dist_km * 6214) / 10000;
                sprintf(value_text, "%d mi", dist_mi);
            }
        }
    }

    if (strcmp(menu->title, "Battery level") == 0) {
        if (strcmp(menu->parent->title, "Bike details") == 0) {
            uint16_t batteryLevel = 0;

            // 發 callback 去問 Battery Level
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_BATTERY_LEVEL, (void *)&batteryLevel);

            sprintf(value_text, "%d%s", batteryLevel, "%");
        }
    }

    if (strcmp(menu->title, "Main battery level") == 0) {
        if (strcmp(menu->parent->title, "Bike details") == 0) {
            uint16_t main_batteryLevel = 0;
            // 發 callback 去問 Main battery Level
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_MAIN_BATTERY_LEVEL, (void *)&main_batteryLevel);
            if (main_batteryLevel <= 100)
                sprintf(value_text, "%d%s", main_batteryLevel, "%");
            else
                sprintf(value_text, "--%s", "%");
        }
    }

    if (strcmp(menu->title, "Sub battery level") == 0) {
        if (strcmp(menu->parent->title, "Bike details") == 0) {
            uint16_t sub_batteryLevel = 0;
            // 發 callback 去問 Sub battery Level
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_SUB_BATTERY_LEVEL, (void *)&sub_batteryLevel);
            if (sub_batteryLevel <= 100)
                sprintf(value_text, "%d%s", sub_batteryLevel, "%");
            else
                sprintf(value_text, "--%s", "%");
        }
    }

    // ==================== Smart Gateway ==========================================

    if (strcmp(menu->title, "Model ID") == 0) {
        if (strcmp(menu->parent->title, "Smart Gateway") == 0) {
            uint8_t model_id[64] = "Unknown";

            // 發 callback 去問 SG Model ID
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_SG_MODEL_ID, (void *)model_id);

            memcpy(value_text, model_id, sizeof(model_id));
        }
    }

    if (strcmp(menu->title, "Firmware version") == 0) {
        if (strcmp(menu->parent->title, "Smart Gateway") == 0) {
            uint8_t fw_ver[11] = "Unknown";

            // 發 callback 去問 SG Firmware Version
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_SG_FW_VER, (void *)fw_ver);

            memcpy(value_text, fw_ver, sizeof(fw_ver));
        }
    }

    if (strcmp(menu->title, "Hardware version") == 0) {
        if (strcmp(menu->parent->title, "Smart Gateway") == 0) {
            uint8_t hw_ver[11] = "Unknown";

            // 發 callback 去問 SG Hardware Version
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_SG_HW_VER, (void *)hw_ver);

            memcpy(value_text, hw_ver, sizeof(hw_ver));
        }
    }

    if (strcmp(menu->title, "Product serial number") == 0) {
        if (strcmp(menu->parent->title, "Smart Gateway") == 0) {
            uint8_t psn[17] = "Unknown";

            // 發 callback 去問 SG Product Serial Number
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_SG_PSN, (void *)psn);

            memcpy(value_text, psn, sizeof(psn));
        }
    }

    if (strcmp(menu->title, "MAC") == 0) {
        if (strcmp(menu->parent->title, "Smart Gateway") == 0) {
            uint8_t mac_addresss[20] = "Unknown";

            // 發 callback 去問 SG MAC address
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_SG_MAC_ADDRESS, (void *)mac_addresss);

            memcpy(value_text, mac_addresss, sizeof(mac_addresss));
        }
    }

    // ==================== SyncDrive ==========================================

    if (strcmp(menu->title, "Model ID") == 0) {
        if (strcmp(menu->parent->title, "SyncDrive") == 0) {
            uint8_t model_id[64] = "Unknown";

            // 發 callback 去問 SyncDrive Model ID
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_SyncDrive_ID, (void *)model_id);

            memcpy(value_text, model_id, sizeof(model_id));
        }
    }

    if (strcmp(menu->title, "Firmware version") == 0) {
        if (strcmp(menu->parent->title, "SyncDrive") == 0) {
            uint8_t fw_ver[32] = "Unknown";

            // 發 callback 去問 SyncDrive Firmware Version
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_SyncDrive_FW_VER, (void *)fw_ver);

            memcpy(value_text, fw_ver, sizeof(fw_ver));
        }
    }

    if (strcmp(menu->title, "Hardware version") == 0) {
        if (strcmp(menu->parent->title, "SyncDrive") == 0) {
            uint8_t hw_ver[32] = "Unknown";

            // 發 callback 去問 SyncDrive Hardware Version
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_SyncDrive_HW_VER, (void *)hw_ver);

            memcpy(value_text, hw_ver, sizeof(hw_ver));
        }
    }

    if (strcmp(menu->title, "Product serial number") == 0) {
        if (strcmp(menu->parent->title, "SyncDrive") == 0) {
            uint8_t psn[17] = "Unknown";

            // 發 callback 去問 SyncDrive PSN
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_SyncDrive_PSN, (void *)psn);

            memcpy(value_text, psn, sizeof(psn));
        }
    }

    // ==================== EnergyPak ==========================================
    if (strcmp(menu->title, "Model ID") == 0) {
        if (strcmp(menu->parent->title, "EnergyPak") == 0) {
            uint8_t model_id[64] = "Unknown";

            // 發 callback 去問 EnergyPak Model ID
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_EnergyPak_MODEL_ID, (void *)model_id);

            memcpy(value_text, model_id, sizeof(model_id));
        }
    }

    if (strcmp(menu->title, "Firmware version") == 0) {
        if (strcmp(menu->parent->title, "EnergyPak") == 0) {
            uint8_t fw_ver[32] = "Unknown";

            // 發 callback 去問 EnergyPak Firmware Version
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_EnergyPak_FW_VER, (void *)fw_ver);

            memcpy(value_text, fw_ver, sizeof(fw_ver));
        }
    }

    if (strcmp(menu->title, "Hardware version") == 0) {
        if (strcmp(menu->parent->title, "EnergyPak") == 0) {
            uint8_t hw_ver[32] = "Unknown";

            // 發 callback 去問 EnergyPak Hardware Version
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_EnergyPak_HW_VER, (void *)hw_ver);

            memcpy(value_text, hw_ver, sizeof(hw_ver));
        }
    }

    if (strcmp(menu->title, "Product serial number") == 0) {
        if (strcmp(menu->parent->title, "EnergyPak") == 0) {
            uint8_t psn[17] = "Unknown";

            // 發 callback 去問 EnergyPak PSN
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_EnergyPak_PSN, (void *)psn);

            memcpy(value_text, psn, sizeof(psn));
        }
    }

    // ==================== Sub EnergyPak ==========================================
    if (strcmp(menu->title, "Model ID") == 0) {
        if (strcmp(menu->parent->title, "Sub EnergyPak") == 0) {
            uint8_t model_id[64] = "Unknown";

            // 發 callback 去問 Sub EnergyPak Model ID
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_SubEnergyPak_MODEL_ID, (void *)model_id);

            memcpy(value_text, model_id, sizeof(model_id));
        }
    }

    if (strcmp(menu->title, "Firmware version") == 0) {
        if (strcmp(menu->parent->title, "Sub EnergyPak") == 0) {
            uint8_t fw_ver[32] = "Unknown";

            // 發 callback 去問 Sub EnergyPak Firmware Version
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_SubEnergyPak_FW_VER, (void *)fw_ver);

            memcpy(value_text, fw_ver, sizeof(fw_ver));
        }
    }

    if (strcmp(menu->title, "Hardware version") == 0) {
        if (strcmp(menu->parent->title, "Sub EnergyPak") == 0) {
            uint8_t hw_ver[32] = "Unknown";

            // 發 callback 去問 Sub EnergyPak Hardware Version
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_SubEnergyPak_HW_VER, (void *)hw_ver);

            memcpy(value_text, hw_ver, sizeof(hw_ver));
        }
    }

    if (strcmp(menu->title, "Product serial number") == 0) {
        if (strcmp(menu->parent->title, "Sub EnergyPak") == 0) {
            uint8_t psn[17] = "Unknown";

            // 發 callback 去問 EnergyPak PSN
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_SubEnergyPak_PSN, (void *)psn);

            memcpy(value_text, psn, sizeof(psn));
        }
    }

    // ==================== RideControl ==========================================
    if (strcmp(menu->title, "Model ID") == 0) {
        if (strcmp(menu->parent->title, "RideControl") == 0) {
            uint8_t model_id[64] = "Unknown";

            // 發 callback 去問 RideControl Model ID
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_RideControl_MODEL_ID, (void *)model_id);

            memcpy(value_text, model_id, sizeof(model_id));
        }
    }

    if (strcmp(menu->title, "Firmware version") == 0) {
        if (strcmp(menu->parent->title, "RideControl") == 0) {
            uint8_t fw_ver[32] = "Unknown";

            // 發 callback 去問 RideControl Firmware Version
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_RideControl_FW_VER, (void *)fw_ver);

            memcpy(value_text, fw_ver, sizeof(fw_ver));
        }
    }

    if (strcmp(menu->title, "Hardware version") == 0) {
        if (strcmp(menu->parent->title, "RideControl") == 0) {
            uint8_t hw_ver[32] = "Unknown";

            // 發 callback 去問 RideControl Hardware Version
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_RideControl_HW_VER, (void *)hw_ver);

            memcpy(value_text, hw_ver, sizeof(hw_ver));
        }
    }

    if (strcmp(menu->title, "Product serial number") == 0) {
        if (strcmp(menu->parent->title, "RideControl") == 0) {
            uint8_t psn[17] = "Unknown";

            // 發 callback 去問 RideControl PSN
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_RideControl_PSN, (void *)psn);

            memcpy(value_text, psn, sizeof(psn));
        }
    }

    // ==================== RideControl 1 ==========================================
    if (strcmp(menu->title, "Model ID") == 0) {
        if (strcmp(menu->parent->title, "RideControl 1") == 0) {
            uint8_t model_id[64] = "Unknown";

            // 發 callback 去問 RideControl 1 Model ID
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_RideControl_1_MODEL_ID, (void *)model_id);

            memcpy(value_text, model_id, sizeof(model_id));
        }
    }

    if (strcmp(menu->title, "Firmware version") == 0) {
        if (strcmp(menu->parent->title, "RideControl 1") == 0) {
            uint8_t fw_ver[32] = "Unknown";

            // 發 callback 去問 RideControl 1 Firmware Version
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_RideControl_1_FW_VER, (void *)fw_ver);

            memcpy(value_text, fw_ver, sizeof(fw_ver));
        }
    }

    if (strcmp(menu->title, "Hardware version") == 0) {
        if (strcmp(menu->parent->title, "RideControl 1") == 0) {
            uint8_t hw_ver[32] = "Unknown";

            // 發 callback 去問 RideControl 1 Hardware Version
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_RideControl_1_HW_VER, (void *)hw_ver);

            memcpy(value_text, hw_ver, sizeof(hw_ver));
        }
    }

    if (strcmp(menu->title, "Product serial number") == 0) {
        if (strcmp(menu->parent->title, "RideControl 1") == 0) {
            uint8_t psn[17] = "Unknown";

            // 發 callback 去問 RideControl 1 PSN
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_RideControl_1_PSN, (void *)psn);

            memcpy(value_text, psn, sizeof(psn));
        }
    }

    // ==================== RideControl 2 ==========================================
    if (strcmp(menu->title, "Model ID") == 0) {
        if (strcmp(menu->parent->title, "RideControl 2") == 0) {
            uint8_t model_id[64] = "Unknown";

            // 發 callback 去問 RideControl 2 Model ID
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_RideControl_2_MODEL_ID, (void *)model_id);

            memcpy(value_text, model_id, sizeof(model_id));
        }
    }

    if (strcmp(menu->title, "Firmware version") == 0) {
        if (strcmp(menu->parent->title, "RideControl 2") == 0) {
            uint8_t fw_ver[32] = "Unknown";

            // 發 callback 去問 RideControl 2 Firmware Version
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_RideControl_2_FW_VER, (void *)fw_ver);

            memcpy(value_text, fw_ver, sizeof(fw_ver));
        }
    }

    if (strcmp(menu->title, "Hardware version") == 0) {
        if (strcmp(menu->parent->title, "RideControl 2") == 0) {
            uint8_t hw_ver[32] = "Unknown";

            // 發 callback 去問 RideControl 2 Hardware Version
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_RideControl_2_HW_VER, (void *)hw_ver);

            memcpy(value_text, hw_ver, sizeof(hw_ver));
        }
    }

    if (strcmp(menu->title, "Product serial number") == 0) {
        if (strcmp(menu->parent->title, "RideControl 2") == 0) {
            uint8_t psn[17] = "Unknown";

            // 發 callback 去問 RideControl 2 PSN
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_RideControl_2_PSN, (void *)psn);

            memcpy(value_text, psn, sizeof(psn));
        }
    }

    // ==================== RideDash ==========================================
    if (strcmp(menu->title, "Model ID") == 0) {
        if (strcmp(menu->parent->title, "RideDash") == 0) {
            uint8_t model_id[64] = "Unknown";

            // 發 callback 去問 RideDash Model ID
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_RideDash_MODEL_ID, (void *)model_id);

            memcpy(value_text, model_id, sizeof(model_id));
        }
    }

    if (strcmp(menu->title, "Firmware version") == 0) {
        if (strcmp(menu->parent->title, "RideDash") == 0) {
            uint8_t fw_ver[32] = "Unknown";

            // 發 callback 去問 RideDash Firmware Version
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_RideDash_FW_VER, (void *)fw_ver);

            memcpy(value_text, fw_ver, sizeof(fw_ver));
        }
    }

    if (strcmp(menu->title, "Hardware version") == 0) {
        if (strcmp(menu->parent->title, "RideDash") == 0) {
            uint8_t hw_ver[32] = "Unknown";

            // 發 callback 去問 RideDash Hardware Version
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_RideDash_HW_VER, (void *)hw_ver);

            memcpy(value_text, hw_ver, sizeof(hw_ver));
        }
    }

    if (strcmp(menu->title, "Product serial number") == 0) {
        if (strcmp(menu->parent->title, "RideDash") == 0) {
            uint8_t psn[17] = "Unknown";

            // 發 callback 去問 RideDash PSN
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_RideDash_PSN, (void *)psn);

            memcpy(value_text, psn, sizeof(psn));
        }
    }

    // ==================== E-SHIFT ==========================================
    if (strcmp(menu->title, "Model ID") == 0) {
        if (strcmp(menu->parent->title, "E-SHIFT") == 0) {
            uint8_t model_id[64] = "Unknown";

            // 發 callback 去問 Radar Model ID
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_ESHIFTING_MODEL_ID, (void *)model_id);

            memcpy(value_text, model_id, sizeof(model_id));
        }
    }

    if (strcmp(menu->title, "Firmware version") == 0) {
        if (strcmp(menu->parent->title, "E-SHIFT") == 0) {
            uint8_t fw_ver[32] = "Unknown";

            // 發 callback 去問 Radar Firmware Version
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_ESHIFTING_FW_VER, (void *)fw_ver);

            memcpy(value_text, fw_ver, sizeof(fw_ver));
        }
    }

    if (strcmp(menu->title, "Hardware version") == 0) {
        if (strcmp(menu->parent->title, "E-SHIFT") == 0) {
            uint8_t hw_ver[32] = "Unknown";

            // 發 callback 去問 Radar Hardware Version
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_ESHIFTING_HW_VER, (void *)hw_ver);

            memcpy(value_text, hw_ver, sizeof(hw_ver));
        }
    }

    if (strcmp(menu->title, "Product serial number") == 0) {
        if (strcmp(menu->parent->title, "E-SHIFT") == 0) {
            uint8_t psn[17] = "Unknown";

            // 發 callback 去問 Radar PSN
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_ESHIFTING_PSN, (void *)psn);

            memcpy(value_text, psn, sizeof(psn));
        }
    }

    // ==================== Radar ==========================================
    if (strcmp(menu->title, "Model ID") == 0) {
        if (strcmp(menu->parent->title, "Rear Radar") == 0) {
            uint8_t model_id[64] = "Unknown";

            // 發 callback 去問 Radar Model ID
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_Radar_MODEL_ID, (void *)model_id);

            memcpy(value_text, model_id, sizeof(model_id));
        }
    }

    if (strcmp(menu->title, "Firmware version") == 0) {
        if (strcmp(menu->parent->title, "Rear Radar") == 0) {
            uint8_t fw_ver[32] = "Unknown";

            // 發 callback 去問 Radar Firmware Version
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_Radar_FW_VER, (void *)fw_ver);

            memcpy(value_text, fw_ver, sizeof(fw_ver));
        }
    }

    if (strcmp(menu->title, "Hardware version") == 0) {
        if (strcmp(menu->parent->title, "Rear Radar") == 0) {
            uint8_t hw_ver[32] = "Unknown";

            // 發 callback 去問 Radar Hardware Version
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_Radar_HW_VER, (void *)hw_ver);

            memcpy(value_text, hw_ver, sizeof(hw_ver));
        }
    }

    if (strcmp(menu->title, "Product serial number") == 0) {
        if (strcmp(menu->parent->title, "Rear Radar") == 0) {
            uint8_t psn[17] = "Unknown";

            // 發 callback 去問 Radar PSN
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_Radar_PSN, (void *)psn);

            memcpy(value_text, psn, sizeof(psn));
        }
    }

    // ==================== Tail Light ==========================================
    if (strcmp(menu->title, "Model ID") == 0) {
        if (strcmp(menu->parent->title, "Rear Light") == 0) {
            uint8_t model_id[64] = "Unknown";

            // 發 callback 去問 Tail Light Model ID
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_TailLight_MODEL_ID, (void *)model_id);

            memcpy(value_text, model_id, sizeof(model_id));
        }
    }

    if (strcmp(menu->title, "Firmware version") == 0) {
        if (strcmp(menu->parent->title, "Rear Light") == 0) {
            uint8_t fw_ver[32] = "Unknown";

            // 發 callback 去問 Tail Light Firmware Version
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_TailLight_FW_VER, (void *)fw_ver);

            memcpy(value_text, fw_ver, sizeof(fw_ver));
        }
    }

    if (strcmp(menu->title, "Hardware version") == 0) {
        if (strcmp(menu->parent->title, "Rear Light") == 0) {
            uint8_t hw_ver[32] = "Unknown";

            // 發 callback 去問 Tail Light Hardware Version
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_TailLight_HW_VER, (void *)hw_ver);

            memcpy(value_text, hw_ver, sizeof(hw_ver));
        }
    }

    if (strcmp(menu->title, "Product serial number") == 0) {
        if (strcmp(menu->parent->title, "Rear Light") == 0) {
            uint8_t psn[17] = "Unknown";

            // 發 callback 去問 Tail Light PSN
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_TailLight_PSN, (void *)psn);

            memcpy(value_text, psn, sizeof(psn));
        }
    }

    if (strcmp(menu->title, "Front Tire Checker") == 0) {
        if (strcmp(menu->parent->title, "Accessories") == 0) {
            uint8_t is_giant_front_tpms_connected = 0;

            // 發 callback 去問 front tpms 連線狀態  // 0 未配對, 1 未連線, 2 已連線, 3 連線愈時
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_GIANT_TPMS_FRONT_CONNECTED, (void *)&is_giant_front_tpms_connected);

            if (is_giant_front_tpms_connected == 0) {
                sprintf(value_text, "%s", (char *)get_str_by_lang("Unpaired", sys_lang));
            }
            else if (is_giant_front_tpms_connected == 1) {
                sprintf(value_text, "%s", (char *)get_str_by_lang("Disconnected", sys_lang));
            }
            else if (is_giant_front_tpms_connected == 2) {
                sprintf(value_text, "%s", (char *)get_str_by_lang("Connected", sys_lang));
            }
            else if (is_giant_front_tpms_connected == 3) {
                sprintf(value_text, "%s", (char *)get_str_by_lang("Disconnected", sys_lang));
            }
        }
    }

    // xxxxxxxxxxxxxxxxxxxxxxxx For Debug xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
    if (strcmp(menu->title, "Model ID") == 0) {
        if (strcmp(menu->parent->title, "Front Tire Checker") == 0) {
            memcpy(value_text, "Aegis Tire Checker", sizeof("Aegis Tire Checker"));
        }
    }
    // xxxxxxxxxxxxxxxxxxxxxxxx For Debug xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

    if (strcmp(menu->title, "ID") == 0) {
        if (strcmp(menu->parent->title, "Front Tire Checker") == 0) {
            uint8_t mac_id[15] = "Unknown";

            // 發 callback 去問 前輪胎壓MAC ID
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_GIANT_TPMS_FRONT_MAC_ID, (void *)mac_id);

            memcpy(value_text, mac_id, sizeof(mac_id));
        }
    }

    if (strcmp(menu->title, "Protocol") == 0) {
        if (strcmp(menu->parent->title, "Front Tire Checker") == 0) {
            uint8_t protocol = 0;

            // 發 callback 去問 前輪胎壓 Protocol
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_GIANT_TPMS_FRONT_PROTOCOL, (void *)&protocol);

            if (protocol == 1) {
                sprintf(value_text, "%s", "Bluetooth");
            }
            else if (protocol == 2) {
                sprintf(value_text, "%s", "ANT+");
            }
            else {
                sprintf(value_text, "%s", "--");
            }
        }
    }

    if (strcmp(menu->title, "Rear Tire Checker") == 0) {
        if (strcmp(menu->parent->title, "Accessories") == 0) {
            uint8_t is_giant_rear_tpms_connected = 0;

            // 發 callback 去問 rear tpms 連線狀態  // 0 未配對, 1 未連線, 2 已連線, 3 連線愈時
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_GIANT_TPMS_REAR_CONNECTED, (void *)&is_giant_rear_tpms_connected);

            if (is_giant_rear_tpms_connected == 0) {
                sprintf(value_text, "%s", (char *)get_str_by_lang("Unpaired", sys_lang));
            }
            else if (is_giant_rear_tpms_connected == 1) {
                sprintf(value_text, "%s", (char *)get_str_by_lang("Disconnected", sys_lang));
            }
            else if (is_giant_rear_tpms_connected == 2) {
                sprintf(value_text, "%s", (char *)get_str_by_lang("Connected", sys_lang));
            }
            else if (is_giant_rear_tpms_connected == 3) {
                sprintf(value_text, "%s", (char *)get_str_by_lang("Disconnected", sys_lang));
            }
        }
    }

    // xxxxxxxxxxxxxxxxxxxxxxxx For Debug xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
    if (strcmp(menu->title, "Model ID") == 0) {
        if (strcmp(menu->parent->title, "Rear Tire Checker") == 0) {
            memcpy(value_text, "Aegis Tire Checker", sizeof("Aegis Tire Checker"));
        }
    }
    // xxxxxxxxxxxxxxxxxxxxxxxx For Debug xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

    if (strcmp(menu->title, "ID") == 0) {
        if (strcmp(menu->parent->title, "Rear Tire Checker") == 0) {
            uint8_t mac_id[15] = "Unknown";

            // 發 callback 去問 後輪胎壓MAC ID
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_GIANT_TPMS_REAR_MAC_ID, (void *)mac_id);

            memcpy(value_text, mac_id, sizeof(mac_id));
        }
    }

    if (strcmp(menu->title, "Protocol") == 0) {
        if (strcmp(menu->parent->title, "Rear Tire Checker") == 0) {
            uint8_t protocol = 0;

            // 發 callback 去問 後輪胎壓 Protocol
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_GIANT_TPMS_REAR_PROTOCOL, (void *)&protocol);

            if (protocol == 1) {
                sprintf(value_text, "%s", "Bluetooth");
            }
            else if (protocol == 2) {
                sprintf(value_text, "%s", "ANT+");
            }
            else {
                sprintf(value_text, "%s", "--");
            }
        }
    }

    // xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
    if (strcmp(menu->title, "Left RideControl") == 0) {
        uint8_t left_remote_conn = 0;
        SLF_EVENT_HANDLER(SLF_EVT_GET_LEFT_REMOTE_CONNECTED, (void *)&left_remote_conn);

        if (left_remote_conn == 1) {       // Ready to pair
            sprintf(value_text, "%s", "Ready to pair");
        }
        else if (left_remote_conn == 2) {  // Disconnected(Paired)
            sprintf(value_text, "%s", "Disconnected");
        }
        else if (left_remote_conn == 3) {  // Connected
            sprintf(value_text, "%s", "Connected");
        }
    }

    if (strcmp(menu->title, "Model ID") == 0) {
        if (strcmp(menu->parent->title, "Left RideControl") == 0) {
            RemoteAirInfo left_remote_airs = {0};
            SLF_EVENT_HANDLER(SLF_EVT_GET_LEFT_REMOTE_AIR_INFO, (void *)&left_remote_airs);
            memcpy(value_text, left_remote_airs.info.ble_name, sizeof(left_remote_airs.info.ble_name));
        }
    }

    if (strcmp(menu->title, "ID") == 0) {
        if (strcmp(menu->parent->title, "Left RideControl") == 0) {
            RemoteAirInfo left_remote_airs = {0};
            SLF_EVENT_HANDLER(SLF_EVT_GET_LEFT_REMOTE_AIR_INFO, (void *)&left_remote_airs);
            memcpy(value_text, left_remote_airs.info.mac_id, sizeof(left_remote_airs.info.mac_id));
        }
    }

    if (strcmp(menu->title, "Protocol") == 0) {
        if (strcmp(menu->parent->title, "Left RideControl") == 0) {
            RemoteAirInfo left_remote_airs = {0};
            SLF_EVENT_HANDLER(SLF_EVT_GET_LEFT_REMOTE_AIR_INFO, (void *)&left_remote_airs);

            if (left_remote_airs.info.protocol == ProtocolType_BLE) {
                sprintf(value_text, "%s", "Bluetooth");
            }
            else if (left_remote_airs.info.protocol == ProtocolType_ANT) {
                sprintf(value_text, "%s", "ANT+");
            }
            else {
                sprintf(value_text, "%s", "--");
            }
        }
    }

    RemoteAirInfo left_remote_airs = {0};
    SLF_EVENT_HANDLER(SLF_EVT_GET_LEFT_REMOTE_AIR_INFO, (void *)&left_remote_airs);

    if (left_remote_airs.has_info && left_remote_airs.info.cards_count > 0) {
        for (int i = 0; i < left_remote_airs.info.cards_count; i++) {
            if (strcmp(menu->title, left_remote_airs.info.cards[i].item) == 0) {
                if (strcmp(menu->parent->title, "Left RideControl") == 0) {
                    strcpy(value_text, left_remote_airs.info.cards[i].value_str);
                }
            }
        }
    }
    // xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

    // xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
    if (strcmp(menu->title, "Right RideControl") == 0) {
        uint8_t right_remote_conn = 0;
        SLF_EVENT_HANDLER(SLF_EVT_GET_RIGHT_REMOTE_CONNECTED, (void *)&right_remote_conn);

        if (right_remote_conn == 1) {       // Ready to pair
            sprintf(value_text, "%s", "Ready to pair");
        }
        else if (right_remote_conn == 2) {  // Disconnected(Paired)
            sprintf(value_text, "%s", "Disconnected");
        }
        else if (right_remote_conn == 3) {  // Connected
            sprintf(value_text, "%s", "Connected");
        }
    }

    if (strcmp(menu->title, "Model ID") == 0) {
        if (strcmp(menu->parent->title, "Right RideControl") == 0) {
            RemoteAirInfo right_remote_airs = {0};
            SLF_EVENT_HANDLER(SLF_EVT_GET_RIGHT_REMOTE_AIR_INFO, (void *)&right_remote_airs);
            memcpy(value_text, right_remote_airs.info.ble_name, sizeof(right_remote_airs.info.ble_name));
        }
    }

    if (strcmp(menu->title, "ID") == 0) {
        if (strcmp(menu->parent->title, "Right RideControl") == 0) {
            RemoteAirInfo right_remote_airs = {0};
            SLF_EVENT_HANDLER(SLF_EVT_GET_RIGHT_REMOTE_AIR_INFO, (void *)&right_remote_airs);
            memcpy(value_text, right_remote_airs.info.mac_id, sizeof(right_remote_airs.info.mac_id));
        }
    }

    if (strcmp(menu->title, "Protocol") == 0) {
        if (strcmp(menu->parent->title, "Right RideControl") == 0) {
            RemoteAirInfo right_remote_airs = {0};
            SLF_EVENT_HANDLER(SLF_EVT_GET_RIGHT_REMOTE_AIR_INFO, (void *)&right_remote_airs);

            if (right_remote_airs.info.protocol == ProtocolType_BLE) {
                sprintf(value_text, "%s", "Bluetooth");
            }
            else if (right_remote_airs.info.protocol == ProtocolType_ANT) {
                sprintf(value_text, "%s", "ANT+");
            }
            else {
                sprintf(value_text, "%s", "--");
            }
        }
    }

    RemoteAirInfo right_remote_airs = {0};
    SLF_EVENT_HANDLER(SLF_EVT_GET_RIGHT_REMOTE_AIR_INFO, (void *)&right_remote_airs);

    if (right_remote_airs.has_info && right_remote_airs.info.cards_count > 0) {
        for (int i = 0; i < right_remote_airs.info.cards_count; i++) {
            if (strcmp(menu->title, right_remote_airs.info.cards[i].item) == 0) {
                if (strcmp(menu->parent->title, "Right RideControl") == 0) {
                    strcpy(value_text, right_remote_airs.info.cards[i].value_str);
                }
            }
        }
    }
    // xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
}

void Set_OptionSwitchByMenuItem(uint8_t *sw, MenuItem *menu) {
    // ======== Settings/Data Screen/Add screen/Screen N =========
    if (strcmp(menu->title, "Screen ") == 0) {
        if (strcmp(menu->parent->title, "Add screen") == 0) {
            uint8_t index = menu->title_id - 1;
            if (data_screens[index].enable == true) *sw = 1;
        }
    }
    // ======== Settings/Data Screen/Add screen/Screen N =========

    // ======= Settings/Data Screen/Edit screen/Display ==========
    if (strcmp(menu->title, "Display") == 0) {
        if (strcmp(menu->parent->title, "Edit screen") == 0) {
            uint8_t index = menu->parent->title_id - 1;

            if (data_screens[index].visible == true) *sw = 1;
        }
    }
    // ======= Settings/Data Screen/Edit screen/Display ==========

    // ============ Settings/Screen backlight/Auto ================
    if (strcmp(menu->title, "Auto") == 0) {
        if (strcmp(menu->parent->title, "Brightness") == 0) {
            *sw = sys_backlight_auto;
        }
    }
    // ============ Settings/Screen backlight/Auto ================

    // ======== Settings/Radar/Alarm function ============
    if (strcmp(menu->title, "Alarm") == 0) {
        if (strcmp(menu->parent->title, "Radar") == 0) {
            *sw = sys_radar_alarm_func;
        }
    }
    // ======== Settings/Radar/Alarm function ============

    // ======== Settings/Radar/Alarm sound =============
    if (strcmp(menu->title, "Alarm beep") == 0) {
        if (strcmp(menu->parent->title, "Radar") == 0) {
            *sw = sys_radar_alarm_sound;
        }
    }
    // ======== Settings/Radar/Alarm sound =============

    if (strcmp(menu->title, "Power Lock") == 0) {
        if (strcmp(menu->parent->title, "E-Lock Settings") == 0) {
            *sw = sys_power_lock;
        }
    }

    if (strcmp(menu->title, "Operation Sound") == 0) {
        if (strcmp(menu->parent->title, "E-Lock Settings") == 0) {
            *sw = sys_op_sound_of_lock;
        }
    }

    if (strcmp(menu->title, "Motion Alarm") == 0) {
        if (strcmp(menu->parent->title, "E-Lock Settings") == 0) {
            *sw = sys_motion_alarm_of_lock;
        }
    }

    if (strcmp(menu->title, "Front light") == 0) {
        if (strcmp(menu->parent->title, "Bike light") == 0) {
            bool front_light_sw = false;
            SLF_EVENT_HANDLER(SLF_EVT_GET_FRONT_LIGHT_STATUS, &front_light_sw);
            *sw = (uint8_t)front_light_sw;
        }
    }
}

void Set_FewOptionText_ByMenuItem(char *option_text, uint16_t size_of_value, MenuItem *menu) {
    if (strcmp(menu->parent->title, "E-Shift Adjustments") == 0) {
        if (menu->parent->number_value == 0xEA1) {
            DescriptionBlock_SetString((char *)get_str_by_lang("Do you want to adjust now?", sys_lang));

            if (menu->title_id == 1) {
                if (menu->title) {  // 把 {options n} 替換掉
                    free(menu->title);
                    menu->title = strdup("Yes");
                }
                sprintf(option_text, "%s", get_str_by_lang(menu->title, sys_lang));
            }
            else if (menu->title_id == 2) {
                if (menu->title) {  // 把 {options n} 替換掉
                    free(menu->title);
                    menu->title = strdup("No");
                }
                sprintf(option_text, "%s", get_str_by_lang(menu->title, sys_lang));
            }
        }
        else if (menu->parent->number_value == 0xEA2) {
            DescriptionBlock_SetString((char *)get_str_by_lang("Device no response for 5 seconds. Adjustment cancelled. Please try again.", sys_lang));

            if (menu->title_id == 1) {
                if (menu->title) {  // 把 {options n} 替換掉
                    free(menu->title);
                    menu->title = strdup("Confirm");
                }
                sprintf(option_text, "%s", get_str_by_lang(menu->title, sys_lang));
            }
        }
    }

    // =========================================== Settings/Riding/Trip/Reset Trip =============================================================
    if (strcmp(menu->parent->title, "Reset Trip distance") == 0) {
        DescriptionBlock_SetString((char *)get_str_by_lang("Do you want to reset the trip information? Press confirm to erase all trip data.", sys_lang));

        if (menu->title_id == 1) {
            if (menu->title) {  // 把 {options n} 替換掉
                free(menu->title);
                menu->title = strdup("Yes");
            }
            sprintf(option_text, "%s", get_str_by_lang(menu->title, sys_lang));
        }
        else if (menu->title_id == 2) {
            if (menu->title) {  // 把 {options n} 替換掉
                free(menu->title);
                menu->title = strdup("No");
            }
            sprintf(option_text, "%s", get_str_by_lang(menu->title, sys_lang));
        }
    }
    // =========================================== Settings/Riding/Trip/Reset Trip =============================================================

    // =================== Settings/Data Screen/Default screen ===========================
    if (strcmp(menu->parent->title, "Restore default ") == 0) {
        DescriptionBlock_SetString((char *)get_str_by_lang("Are you sure you want to reset to the default data screen?", sys_lang));

        if (menu->title_id == 1) {
            if (menu->title) {  // 把 {options n} 替換掉
                free(menu->title);
                menu->title = strdup("Yes");
            }
            sprintf(option_text, "%s", get_str_by_lang(menu->title, sys_lang));
        }
        else if (menu->title_id == 2) {
            if (menu->title) {  // 把 {options n} 替換掉
                free(menu->title);
                menu->title = strdup("No");
            }
            sprintf(option_text, "%s", get_str_by_lang(menu->title, sys_lang));
        }
    }
    // =================== Settings/Data Screen/Default screen ===========================

    // ============== Settings/Accessories/Add accessories -> Protocol ================================================================================
    if (strcmp(menu->parent->title, "Protocol") == 0) {
        DescriptionBlock_SetString((char *)get_str_by_lang("Please identify the wireless protocol", sys_lang));

        if (menu->title_id == 1) {
            if (menu->title) {  // 把 {options n} 替換掉
                free(menu->title);
                menu->title = strdup("Return");
            }
        }
        else if (menu->title_id == 2) {
            if (menu->title) {  // 把 {options n} 替換掉
                free(menu->title);
                menu->title = strdup("ANT+");
            }
            sprintf(option_text, "%s", get_str_by_lang(menu->title, sys_lang));
        }
        else if (menu->title_id == 3) {
            if (menu->title) {  // 把 {options n} 替換掉
                free(menu->title);
                menu->title = strdup("Bluetooth");
            }
            sprintf(option_text, "%s", get_str_by_lang(menu->title, sys_lang));
        }
    }
    // ============== Settings/Accessories/Add accessories -> Protocol ================================================================================

    // ============== Settings/Accessories/Add accessories -> Remote Air -> Role ================================================================================
    if (menu->parent->number_value == 0x4CA2) {  // 0x4CA2 選擇Remote Air 角色
        DescriptionBlock_SetString((char *)get_str_by_lang("Select your accessory", sys_lang));

        if (menu->title_id == 1) {
            if (menu->title) {  // 把 {options n} 替換掉
                free(menu->title);
                menu->title = strdup("Left");
            }
            sprintf(option_text, "%s", get_str_by_lang(menu->title, sys_lang));
        }
        else if (menu->title_id == 2) {
            if (menu->title) {  // 把 {options n} 替換掉
                free(menu->title);
                menu->title = strdup("Right");
            }
            sprintf(option_text, "%s", get_str_by_lang(menu->title, sys_lang));
        }
    }
    else if (menu->parent->number_value == 0x4CA3) {  // 0x4CA3 選擇Tire Checker 位置
        DescriptionBlock_SetString((char *)get_str_by_lang("Select your accessory", sys_lang));

        if (menu->title_id == 1) {
            if (menu->title) {  // 把 {options n} 替換掉
                free(menu->title);
                menu->title = strdup("Front");
            }
            sprintf(option_text, "%s", get_str_by_lang(menu->title, sys_lang));
        }
        else if (menu->title_id == 2) {
            if (menu->title) {  // 把 {options n} 替換掉
                free(menu->title);
                menu->title = strdup("Rear");
            }
            sprintf(option_text, "%s", get_str_by_lang(menu->title, sys_lang));
        }
    }

    if (strcmp(menu->parent->title, "Add accessories") == 0) {
        if (menu->parent->number_value == 0x4CA4) {  // 0x4CA4 提示已配對
            DescriptionBlock_SetString((char *)get_str_by_lang("This accessory is already paired. Do you want to remove it and pair a new one?", sys_lang));

            if (menu->title_id == 1) {
                if (menu->title) {  // 把 {options n} 替換掉
                    free(menu->title);
                    menu->title = strdup("Yes");
                }
                sprintf(option_text, "%s", get_str_by_lang(menu->title, sys_lang));
            }

            if (menu->title_id == 2) {
                if (menu->title) {  // 把 {options n} 替換掉
                    free(menu->title);
                    menu->title = strdup("No");
                }
                sprintf(option_text, "%s", get_str_by_lang(menu->title, sys_lang));
            }
        }
    }
    // ============== Settings/Accessories/Add accessories -> Remote Air -> Role ================================================================================

    // =============================== Settings/System/Unit =============================================================
    if (strcmp(menu->parent->title, "Unit") == 0) {
        DescriptionBlock_SetString((char *)get_str_by_lang("Select Metric (kg, m) or Imperial units (lb, ft).", sys_lang));

        if (menu->title_id == 1) {
            if (menu->title) {  // 把 {options n} 替換掉
                free(menu->title);
                menu->title = strdup("Metric");
            }
            sprintf(option_text, "%s", get_str_by_lang(menu->title, sys_lang));
        }

        if (menu->title_id == 2) {
            if (menu->title) {  // 把 {options n} 替換掉
                free(menu->title);
                menu->title = strdup("Imperial");
            }
            sprintf(option_text, "%s", get_str_by_lang(menu->title, sys_lang));
        }
    }
    // =============================== Settings/System/Unit =============================================================

    // =================== Settings/System/Restore default ===========================================================================================================================================
    if (strcmp(menu->parent->title, "Restore default") == 0) {
        DescriptionBlock_SetString((char *)get_str_by_lang("Are you sure you want to restore this device to default?", sys_lang));

        if (menu->title_id == 1) {
            if (menu->title) {  // 把 {options n} 替換掉
                free(menu->title);
                menu->title = strdup("No");
            }
            sprintf(option_text, "%s", get_str_by_lang(menu->title, sys_lang));
        }

        if (menu->title_id == 2) {
            if (menu->title) {  // 把 {options n} 替換掉
                free(menu->title);
                menu->title = strdup("Yes");
            }
            sprintf(option_text, "%s", get_str_by_lang(menu->title, sys_lang));
        }

        Slf_Title_Text1->widget.color            = (ITUColor){255, 255, 0, 0};
        Slf_Title_ScrollText1->text.widget.color = (ITUColor){255, 255, 0, 0};
    }
    // =================== Settings/System/Restore default ===========================================================================================================================================

    // ======================== First Use/Welcome ============================================================================
    if (strcmp(menu->parent->title, "Welcome") == 0) {
        DescriptionBlock_SetString((char *)get_str_by_lang("Select with the up/down button and confirm with the middle key.", sys_lang));

        if (menu->parent->refresh == 1) {
            // ======================= Big Icon 128px ==============================================================================
            ituWidgetSetPosition(Slf_icon128px_Container, 56, 118);
            extractIcon_toContainer_fromSprite_byIndex(Slf_icon128px_Container, icon128px, 6);  //  6: icon128px_07-buttonGuide.png
            // ======================= Big Icon 128px ==============================================================================
            menu->parent->refresh = 0;
        }

        if (menu->title_id == 1) {
            if (menu->title) {  // 把 {options n} 替換掉
                free(menu->title);
                menu->title = strdup("Confirm");
            }
            sprintf(option_text, "%s", get_str_by_lang(menu->title, sys_lang));
        }
    }
    // ======================== First Use/Welcome ============================================================================

    if (strcmp(menu->parent->title, "Lock My eBike") == 0) {
        DescriptionBlock_SetString((char *)get_str_by_lang("Are you ready to lock your eBike?", sys_lang));

        if (menu->title_id == 1) {
            if (menu->title) {  // 把 {options n} 替換掉
                free(menu->title);
                menu->title = strdup("Yes");
            }
            sprintf(option_text, "%s", get_str_by_lang(menu->title, sys_lang));
        }

        if (menu->title_id == 2) {
            if (menu->title) {  // 把 {options n} 替換掉
                free(menu->title);
                menu->title = strdup("No");
            }
            sprintf(option_text, "%s", get_str_by_lang(menu->title, sys_lang));
        }
    }

    if (strcmp(menu->parent->title, "Power Lock") == 0) {
        DescriptionBlock_SetString((char *)get_str_by_lang("Lock up every time you press the power button.", sys_lang));

        if (menu->title_id == 1) {
            if (menu->title) {  // 把 {options n} 替換掉
                free(menu->title);
                menu->title = strdup("Yes");
            }
            sprintf(option_text, "%s", get_str_by_lang(menu->title, sys_lang));
        }

        if (menu->title_id == 2) {
            if (menu->title) {  // 把 {options n} 替換掉
                free(menu->title);
                menu->title = strdup("No");
            }
            sprintf(option_text, "%s", get_str_by_lang(menu->title, sys_lang));
        }
    }

    if (strcmp(menu->parent->title, "Auto Lock") == 0) {
        if (menu->parent->number_value == 0xBF0) {
            uint8_t no_touch_timeout = slf_no_touch_timeout;
            uint8_t descript_text[500];
            sprintf(descript_text, get_str_by_lang("Your eBike will lock in %d seconds. Press any key to cancel.", sys_lang), no_touch_timeout);

            DescriptionBlock_SetString(descript_text);

            if (menu->parent->refresh == 1) {
                // ======================= Big Icon 128px ==============================================================================
                ituWidgetSetPosition(Slf_icon128px_Container, 56, 118);
                extractIcon_toContainer_fromSprite_byIndex(Slf_icon128px_Container, icon128px, 1);  //  1: icon128px_02-lock.png
                // ======================= Big Icon 128px ==============================================================================
                menu->parent->refresh = 0;
            }

            if (menu->title_id == 1) {
                if (menu->title) {  // 把 {options n} 替換掉
                    free(menu->title);
                    menu->title = strdup("Confirm");
                }
                sprintf(option_text, "%s", get_str_by_lang(menu->title, sys_lang));
            }
        }
    }

    if (strcmp(menu->parent->title, "Auto Lock") == 0) {
        if (menu->parent->number_value == 0xAF8) {
            DescriptionBlock_SetString((char *)get_str_by_lang("Please select how long your eBike can be untouched before it locks automatically. Don’t worry we’ll give you a heads-up before it does, so you can cancel if needed.", sys_lang));

            if (sys_lang == LANG_FR) Slf_MultiLinesText_offsetPosition(0, -8);

            if (menu->title_id == 1) {
                if (menu->title) {  // 把 {options n} 替換掉
                    free(menu->title);
                    menu->title = strdup("Confirm");
                }
                sprintf(option_text, "%s", get_str_by_lang(menu->title, sys_lang));
            }
        }

        if (menu->parent->number_value == 0xAF9) {
            DescriptionBlock_SetString((char *)get_str_by_lang("", sys_lang));

            uint8_t no_touch_timeout;

            if (menu->title_id == 1) no_touch_timeout = 30;
            if (menu->title_id == 2) no_touch_timeout = 60;
            if (menu->title_id == 3) no_touch_timeout = 120;

            if (menu->title_id >= 1 && menu->title_id <= 3) {
                sprintf(option_text, "%d %s", no_touch_timeout, get_str_by_lang("Seconds", sys_lang));
            }

            if (menu->title_id == 4) {
                if (menu->title) {  // 把 {options n} 替換掉
                    free(menu->title);
                    menu->title = strdup("Off");
                }
                sprintf(option_text, "%s", get_str_by_lang(menu->title, sys_lang));
            }
        }
    }

    // =============================== Settings/System/ANT+ Broadcast =============================================================
    if (strcmp(menu->parent->title, "ANT+ Broadcast") == 0) {
        DescriptionBlock_SetString((char *)get_str_by_lang("Do you want to allow compatible devices to receive data via ANT+?", sys_lang));

        if (menu->title_id == 1) {
            if (menu->title) {  // 把 {options n} 替換掉
                free(menu->title);
                menu->title = strdup("Yes");
            }
            sprintf(option_text, "%s", get_str_by_lang(menu->title, sys_lang));
        }

        if (menu->title_id == 2) {
            if (menu->title) {  // 把 {options n} 替換掉
                free(menu->title);
                menu->title = strdup("No");
            }
            sprintf(option_text, "%s", get_str_by_lang(menu->title, sys_lang));
        }
    }
    // =============================== Settings/System/ANT+ Broadcast =============================================================

    if (menu->parent->number_value == 0xFD) {  // 0xFD = Forget Device Yes/No 頁面
        DescriptionBlock_SetString((char *)get_str_by_lang("Are you sure you want to remove this device?", sys_lang));

        if (menu->title_id == 1) {
            if (menu->title) {  // 把 {options n} 替換掉
                free(menu->title);
                menu->title = strdup("Yes");
            }
            sprintf(option_text, "%s", get_str_by_lang(menu->title, sys_lang));
        }

        if (menu->title_id == 2) {
            if (menu->title) {  // 把 {options n} 替換掉
                free(menu->title);
                menu->title = strdup("No");
            }
            sprintf(option_text, "%s", get_str_by_lang(menu->title, sys_lang));
        }
    }
}

void Set_MostOptionText_ByMenuItem(char *option_text, uint16_t size_of_value, MenuItem *menu) {
    // ========================================== Screen backlight/Brightness Mode ========================================================
    if (strcmp(menu->parent->title, "Brightness Mode") == 0) {
        DescriptionBlock_SetString((char *)get_str_by_lang("Choose a brightness mode that either adjusts automatically or remains constant.", sys_lang));

        uint8_t select_brightnessMode_idx = menu->parent->number_value;

        if (select_brightnessMode_idx == 1) {       // Auto = 1
            sprintf(option_text, "%s", (char *)get_str_by_lang("Auto", sys_lang));
        }
        else if (select_brightnessMode_idx == 2) {  // Day  = 2
            sprintf(option_text, "%s", (char *)get_str_by_lang("Day mode", sys_lang));
        }
        else if (select_brightnessMode_idx == 3) {  // Night = 3
            sprintf(option_text, "%s", (char *)get_str_by_lang("Night mode", sys_lang));
        }
    }
    // ========================================== Screen backlight/Brightness Mode ========================================================

    // ============== Settings/Data Screen/Edit Screen N/Field N ===============================
    if (strcmp(menu->parent->title, "Field ") == 0) {
        if (strcmp(menu->parent->retMenu->title, "Edit screen") == 0) {
            DescriptionBlock_SetString((char *)get_str_by_lang("Select the information to be displayed", sys_lang));

            uint8_t     fd_idx    = menu->parent->number_value;
            const char *fieldName = FieldData_Strings[fd_idx];

            if (fd_idx == 0) {
                IncArrow_icon_container->widget.alpha = 255 * 0.3;
            }
            else if (fd_idx == (FD_TOTAL_NUM - 1)) {
                DecArrow_icon_container->widget.alpha = 255 * 0.3;
            }

            if (menu->title) {  // 把 {Options N} 替換掉
                free(menu->title);
                menu->title = strdup(fieldName);
            }

            sprintf(option_text, "%s", get_str_by_lang(menu->title, sys_lang));
        }
    }
    // ============== Settings/Data Screen/Edit Screen N/Field N ===============================

    // ============== Settings/System/Language ==================================================
    if (strcmp(menu->parent->title, "Language") == 0) {
        if (strcmp(menu->parent->retMenu->title, "Settings") == 0 || strcmp(menu->parent->retMenu->title, "Welcome") == 0) {
            DescriptionBlock_SetString((char *)get_str_by_lang("Select your language", sys_lang));

            if (sys_lang == 0) {
                IncArrow_icon_container->widget.alpha = 255 * 0.3;
            }
            else if (sys_lang == (NUM_LANGUAGES - 1)) {
                DecArrow_icon_container->widget.alpha = 255 * 0.3;
            }

            sprintf(option_text, "%s", get_language_string(sys_lang));
        }
    }
    // ============== Settings/System/Language ==================================================

    // ================================== Settings/Accessories/Add accessories =================================================
    if (strcmp(menu->parent->title, "Add accessories") == 0) {
        if (strcmp(menu->parent->retMenu->title, "Settings") == 0 && menu->parent->number_value == 0x4CA1) {
            DescriptionBlock_SetString((char *)get_str_by_lang("Select your accessory", sys_lang));

            if (options_select_index == 0) {
                IncArrow_icon_container->widget.alpha = 255 * 0.3;
            }
            else if (options_select_index == (ACCESSORY_TYPE_NUM - 1)) {
                DecArrow_icon_container->widget.alpha = 255 * 0.3;
            }

            // 重刷 type選擇頁面(0x4CA1) 同時reset配對目標參數
            memset(&bond_accessory, 0x00, sizeof(AccessoryModule));

            sprintf(option_text, "%s", get_str_by_lang((char *)Acc_type_List[options_select_index], sys_lang));
        }
    }

    if (menu->parent->number_value == 0x4CDE1) {  // 0x4CDE1 選擇 Aegis Model
        DescriptionBlock_SetString((char *)get_str_by_lang("Select your accessory", sys_lang));

        if (AEGIS_MODEL_NUM == 1) {
            IncArrow_icon_container->widget.alpha = 255 * 0.3;
            DecArrow_icon_container->widget.alpha = 255 * 0.3;
        }
        else if (AEGIS_MODEL_NUM > 1) {
            if (options_select_index == 0) {
                IncArrow_icon_container->widget.alpha = 255 * 0.3;
            }
            else if (options_select_index == (AEGIS_MODEL_NUM - 1)) {
                DecArrow_icon_container->widget.alpha = 255 * 0.3;
            }
        }

        sprintf(option_text, "%s", get_str_by_lang((char *)aegis_model_List[options_select_index], sys_lang));
    }

    if (menu->parent->number_value == 0x4CDE2) {  // 0x4CDE2 選擇 RideControl Model
        DescriptionBlock_SetString((char *)get_str_by_lang("Select your accessory", sys_lang));

        if (RIDECONTROL_MODEL_NUM == 1) {
            IncArrow_icon_container->widget.alpha = 255 * 0.3;
            DecArrow_icon_container->widget.alpha = 255 * 0.3;
        }
        else if (RIDECONTROL_MODEL_NUM > 1) {
            if (options_select_index == 0) {
                IncArrow_icon_container->widget.alpha = 255 * 0.3;
            }
            else if (options_select_index == (RIDECONTROL_MODEL_NUM - 1)) {
                DecArrow_icon_container->widget.alpha = 255 * 0.3;
            }
        }

        sprintf(option_text, "%s", get_str_by_lang((char *)ridecontrol_model_List[options_select_index], sys_lang));
    }
    // ================================== Settings/Accessories/Add accessories =================================================
}

void RefreshCardsByMenuItem(MenuItem *menu) {
    static uint32_t option_idx;
    static int      pos_y;

    while (menu != NULL) {
        // xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
        if (menu->parent == NULL && menu->root == 1) {
            // ===== [Cards Reset] =====
            destroy_all_cards();

            // ====================== MENU 標題預設白色 ==================================
            Slf_Title_Text1->widget.color            = (ITUColor){255, 255, 255, 255};
            Slf_Title_ScrollText1->text.widget.color = (ITUColor){255, 255, 255, 255};
            // ====================== MENU 標題預設白色 ==================================

            ituWidgetSetPosition(IncArrow_icon_container, 240, 320);   // 上箭頭 先移到畫面外
            ituWidgetSetPosition(DecArrow_icon_container, 240, 320);   // 下箭頭 先移到畫面外

            ituWidgetSetPosition(Slf_Description_TextBox8, 240, 320);  // 描述區塊 先移到畫面外
            Slf_hideMultiLinesText();                                  // New 描述區塊 先移到畫面外

            // 確認大圖是否要 釋放
            uint8_t release_icon128px = 1;
            if (strcmp(menu->title, "Welcome") == 0 && menu->refresh == 0) {
                release_icon128px = 0;  // do not release icon128px
            }

            if (strcmp(menu->title, "Auto Lock") == 0 && menu->number_value == 0xBF0 && menu->refresh == 0) {
                release_icon128px = 0;  // do not release icon128px
            }

            if (release_icon128px) {
                destroy_container_icon(Slf_icon128px_Container);
                ituWidgetSetPosition(Slf_icon128px_Container, 240, 320);  // icon128px  先移到畫面外
            }

            ituWidgetSetPosition(Slf_SymbolText1, 240, 320);              // 顯示符號 SymbolText (. : -) 先移到畫面外

            ituWidgetSetPosition(Slf_SubTitle_Text1, 240, 320);           // 先移到畫面外
            ituWidgetSetPosition(Slf_SubTitle_Text2, 240, 320);           // 先移到畫面外

            // ================================ MENU Title =========================================================
            static const char *title_chk;

            if (title_chk != get_str_by_lang(menu->title, sys_lang)) {
                title_chk = get_str_by_lang(menu->title, sys_lang);

                char text[256];
                if (menu->title_id)
                    sprintf(text, "%s%d", get_str_by_lang(menu->title, sys_lang), menu->title_id);
                else
                    sprintf(text, "%s", get_str_by_lang(menu->title, sys_lang));

                // Change Menu Title
                ituTextSetString(&Slf_Title_ScrollText1->text, text);
                ituTextSetString(Slf_Title_Text1, text);

                // 確認標題長度是否過長,如果過常需要啟動 ScrollText
                int w_chk, h_chk;
                ituFtGetTextDimension(text, &w_chk, &h_chk);

                if (w_chk >= Slf_Title_ScrollText1->text.widget.rect.width) {  // Show ScrollText
                    ituWidgetSetVisible(Slf_Title_ScrollText1, true);
                    ituWidgetSetVisible(Slf_Title_Text1, false);
                }
                else {
                    ituWidgetSetVisible(Slf_Title_ScrollText1, false);
                    ituWidgetSetVisible(Slf_Title_Text1, true);
                }
            }
            // ================================ MENU Title =========================================================

            pos_y      = 0;
            option_idx = 1;
        }

        char text[256];
        if (menu->indent)
            sprintf(text, "- %s", get_str_by_lang(menu->title, sys_lang));
        else
            sprintf(text, "%s", get_str_by_lang(menu->title, sys_lang));

        if (menu->title_id) sprintf(text, "%s%d", text, menu->title_id);

        if (menu->type == MENU_OPTION_RETURN) {
            add_return_option((uint32_t *)&option_idx, (ITUWidget **)&card_arr[option_idx], (ITUWidget *)Slf_Cards_Background, &pos_y);
        }

        if (menu->type == MENU_GROUP && menu->root == 0) {
            add_item_option((uint32_t *)&option_idx, (ITUWidget **)&card_arr[option_idx], (ITUWidget *)Slf_Cards_Background, text, &pos_y, menu->focus);

            if (menu->isExpanded) {                                                   // 展開
                set_card_icon((ITUContainer *)card_arr[option_idx - 1], 195, 6, 30);  // 30: icon28px_31-down.png
                set_card_background_alpha((ITUContainer *)card_arr[option_idx - 1], 0);
            }
            else {                                                                    // 未展開
                set_card_icon((ITUContainer *)card_arr[option_idx - 1], 195, 6, 21);  // 21: icon28px_22-right.png
                set_card_background_alpha((ITUContainer *)card_arr[option_idx - 1], DEFAULT_CARD_ALPHA);
            }
        }

        if (menu->type == MENU_OPTION) {
            add_item_option((uint32_t *)&option_idx, (ITUWidget **)&card_arr[option_idx], (ITUWidget *)Slf_Cards_Background, text, &pos_y, menu->focus);
        }

        if (menu->type == MENU_OPTION_WITH_VALUE) {
            char value_text[300] = "{value}";

            Set_OptionValueByMenuItem(value_text, sizeof(value_text), menu);

            add_item_with_value_option((uint32_t *)&option_idx, (ITUWidget **)&card_arr[option_idx], (ITUWidget *)Slf_Cards_Background, text, value_text, &pos_y, menu->focus);
        }

        if (menu->type == MENU_OPTION_WITH_VALUE_NO_ICON) {
            char value_text[300] = "{value}";

            Set_OptionValueByMenuItem(value_text, sizeof(value_text), menu);

            add_item_with_value_option_no_icon((uint32_t *)&option_idx, (ITUWidget **)&card_arr[option_idx], (ITUWidget *)Slf_Cards_Background, text, (char *)get_str_by_lang(value_text, sys_lang), &pos_y, menu->focus);
        }

        if (menu->type == MENU_OPTION_WITH_SWITCH) {
            uint8_t sw = 0;  // 0:OFF  1:ON

            Set_OptionSwitchByMenuItem(&sw, menu);

            add_sw_option((uint32_t *)&option_idx, (ITUWidget **)&card_arr[option_idx], (ITUWidget *)Slf_Cards_Background, text, sw, &pos_y, menu->focus);
        }

        if (menu->type == MOST_OPTIONS) {
            displayDefault_DescriptionBlock();

            if (menu->focus) {
                displayDefault_IncDecArrowIcon();
            }

            char option_text[300] = "{Options N}";

            Set_MostOptionText_ByMenuItem(option_text, sizeof(option_text), menu);

            add_most_option((uint32_t *)&option_idx, (ITUWidget **)&card_arr[option_idx], (ITUWidget *)Slf_Cards_Background, option_text, &pos_y, menu->focus);
        }

        if (menu->type == MOST_OPTIONS_WITH_ICON) {
            int icon_index = -1;  // 預設不顯示 icon

            displayDefault_DescriptionBlock();

            if (menu->focus) {
                displayDefault_IncDecArrowIcon();
            }

            char option_text[300] = "{Options}";

            // =========================================== Front TPMS Bluetooth ====================================================================
            if (strcmp(menu->parent->title, "Front TPMS Bluetooth") == 0) {
                DescriptionBlock_SetString((char *)get_str_by_lang("Turn on your device and make it available for connection or pairing", sys_lang));

                if (scan_index == 0) {
                    IncArrow_icon_container->widget.alpha = 255 * 0.3;
                }
                else if (scan_index == (SCAN_DEVICE_NUM - 1)) {
                    DecArrow_icon_container->widget.alpha = 255 * 0.3;
                }

                if (scan_index > 0 && scan_index < (SCAN_DEVICE_NUM - 1)) {
                    icon_index = 34;  // 34: icon28px_35-signal2.png
                }

                if (menu->title) {    // 把 {Options N} 替換掉
                    free(menu->title);
                    menu->title = strdup(Scan_List_Demo[scan_index]);
                }
                sprintf(option_text, "%s", get_str_by_lang(menu->title, sys_lang));
            }
            // =========================================== Front TPMS Bluetooth ====================================================================

            if (strcmp(menu->parent->title, "Add accessories") == 0) {
                if (menu->parent->number_value == 0x4CAF) {  // 0x4CAF 掃描中 Scanning...
                    DescriptionBlock_SetString((char *)get_str_by_lang("Turn on your accessory to activate the connection.", sys_lang));

                    IncArrow_icon_container->widget.alpha = 255 * 0.3;
                    DecArrow_icon_container->widget.alpha = 255 * 0.3;

                    icon_index = -1;

                    if (menu->title) {  // 把 {Options N} 替換掉
                        free(menu->title);
                        menu->title = strdup("Scanning...");
                    }
                    sprintf(option_text, "%s", get_str_by_lang(menu->title, sys_lang));
                }
            }

            if (strcmp(menu->parent->title, "Add accessories") == 0) {
                if (menu->parent->number_value == 0x404FD) {  // 0x404FD Not Found 掃描 Timeout
                    DescriptionBlock_SetString((char *)get_str_by_lang("Turn on your accessory to activate the connection.", sys_lang));

                    IncArrow_icon_container->widget.alpha = 255 * 0.3;
                    DecArrow_icon_container->widget.alpha = 255 * 0.3;

                    icon_index = -1;

                    if (menu->title) {  // 把 {Options N} 替換掉
                        free(menu->title);
                        menu->title = strdup("Accessory not found");
                    }
                    sprintf(option_text, "%s", get_str_by_lang(menu->title, sys_lang));
                }
            }

            if (strcmp(menu->parent->title, "Add accessories") == 0) {
                if (menu->parent->number_value == 0x200FD) {  // 0x200FD Device Found 顯示裝置列表
                    DescriptionBlock_SetString((char *)get_str_by_lang("Select your accessory", sys_lang));

                    char scanned_dev_info[64];

                    sprintf(scanned_dev_info, "%s (%s)", scan_result.devices[options_select_index].name, scan_result.devices[options_select_index].mac_id);

                    if (menu->title) {  // 把 {Options N} 替換掉
                        free(menu->title);
                        menu->title = strdup(scanned_dev_info);
                    }
                    sprintf(option_text, "%s", get_str_by_lang(menu->title, sys_lang));
                }
            }

            add_most_option_with_icon((uint32_t *)&option_idx, (ITUWidget **)&card_arr[option_idx], (ITUWidget *)Slf_Cards_Background, option_text, &pos_y, menu->focus, icon_index);
        }

        if (menu->type == CONFIRM_OPTION) {
            char option_text[300] = "Confirm";

            uint8_t ret_option = false;

            if (strcmp(menu->parent->child->title, "Scanning...") == 0) {
                if (menu->title) {  // 如果是 Scanning... 把 Confirm 換成 Return
                    free(menu->title);
                    menu->title = strdup("Return");
                }
                ret_option = true;
            }

            add_confirm_option((uint32_t *)&option_idx, (ITUWidget **)&card_arr[option_idx], (ITUWidget *)Slf_Cards_Background, (char *)get_str_by_lang((char *)option_text, sys_lang), &pos_y, menu->focus, ret_option);
        }

        if (menu->type == FEW_OPTIONS) {
            displayDefault_DescriptionBlock();

            char option_text[300] = "{Options N}";

            Set_FewOptionText_ByMenuItem(option_text, sizeof(option_text), menu);

            uint8_t options_amount = RefreshMenuIndex(menu->parent) - 1;  // 確認有幾個選項
            uint8_t ret_option     = false;                               // 預設沒有 Return Option

            // ======= Settings/Accessories/Add accessories -> Protocol ==========
            if (strcmp(menu->parent->title, "Protocol") == 0) {
                ret_option = 1;  // Protocol 選單 第一個選項需要替換成 Return Icon
            }
            // ======= Settings/Accessories/Add accessories -> Protocol ==========

            add_few_option((uint32_t *)&option_idx, (ITUWidget **)&card_arr[option_idx], (ITUWidget *)Slf_Cards_Background, option_text, &pos_y, menu->focus, options_amount, ret_option);
        }

        if (menu->type == NUMBER_OPTIONS) {
            uint8_t options_amount   = RefreshMenuIndex(menu->parent) - 1;  // 確認有幾個選項
            uint8_t value_box_amount = options_amount - 1;                  // -1 扣除 [Confirm Option]

            displayDefault_DescriptionBlock();

            // ============================ 上下箭頭 ==========================================
            if (menu->focus) {
                int arrow_pos_x = 0;

                if (value_box_amount == 4) arrow_pos_x = 18 + (menu->title_id - 1) * 59;
                if (value_box_amount == 3) arrow_pos_x = 28 + (menu->title_id - 1) * 78;
                if (value_box_amount == 2) arrow_pos_x = 48 + (menu->title_id - 1) * 117;
                if (value_box_amount == 1) arrow_pos_x = 106;

                ituWidgetSetPosition(IncArrow_icon_container, arrow_pos_x, 124);  // 顯示上箭頭
                ituWidgetSetPosition(DecArrow_icon_container, arrow_pos_x, 222);  // 顯示下箭頭
                IncArrow_icon_container->widget.alpha = 255;
                DecArrow_icon_container->widget.alpha = 255;
            }
            // ============================ 上下箭頭 ==========================================

            // ========================================== Screen backlight/Day Brightness ========================================================
            if (strcmp(menu->parent->title, "Day Brightness") == 0) {
                DescriptionBlock_SetString((char *)get_str_by_lang("Please select the day mode backlight brightness.", sys_lang));
            }
            // ========================================== Screen backlight/Day Brightness ========================================================

            // ========================================== Screen backlight/Night Brightness ========================================================
            if (strcmp(menu->parent->title, "Night Brightness") == 0) {
                DescriptionBlock_SetString((char *)get_str_by_lang("Please select the night mode backlight brightness.", sys_lang));
            }
            // ========================================== Screen backlight/Night Brightness ========================================================

            // ======================================= Screen backlight/Fixed backlight =============================================
            if (strcmp(menu->parent->title, "Fixed backlight") == 0) {
                DescriptionBlock_SetString((char *)get_str_by_lang("Please select the desired Fixed backlight brightness", sys_lang));
            }
            // ======================================= Screen backlight/Fixed backlight =============================================

            if (strcmp(menu->parent->title, "Tire pressure upper limit") == 0 || strcmp(menu->parent->title, "Tire pressure lower limit") == 0) {
                DescriptionBlock_SetString((char *)get_str_by_lang("Please refer to the pressure range on the tire sidewall and setup a proper value of alarm.", sys_lang));
                Slf_Description_TextBox8->text.letterSpacing = 0;
                // ituWidgetSetPosition(Slf_Description_TextBox8, 7, 48);
            }

            char option_text[300] = "N";

            sprintf(option_text, "%d", menu->number_value);

            add_number_option((uint32_t *)&option_idx, (ITUWidget **)&card_arr[option_idx], (ITUWidget *)Slf_Cards_Background, option_text, &pos_y, menu->focus, options_amount);
        }

        if (menu->type == PINCODE_OPTIONS) {
            uint8_t options_amount   = RefreshMenuIndex(menu->parent) - 1;  // 確認有幾個選項
            uint8_t value_box_amount = options_amount - 1;                  // -1 扣除 [Confirm Option]

            displayDefault_DescriptionBlock();

            // ============================ 上下箭頭 ==========================================
            if (menu->focus) {
                int arrow_pos_x = 0;

                if (value_box_amount == 4) arrow_pos_x = 18 + (menu->title_id - 1) * 59;
                if (value_box_amount == 3) arrow_pos_x = 28 + (menu->title_id - 1) * 78;
                if (value_box_amount == 2) arrow_pos_x = 48 + (menu->title_id - 1) * 117;
                if (value_box_amount == 1) arrow_pos_x = 106;

                ituWidgetSetPosition(IncArrow_icon_container, arrow_pos_x, 124);  // 顯示上箭頭
                ituWidgetSetPosition(DecArrow_icon_container, arrow_pos_x, 222);  // 顯示下箭頭
                IncArrow_icon_container->widget.alpha = 255;
                DecArrow_icon_container->widget.alpha = 255;
            }
            // ============================ 上下箭頭 ==========================================

            // ========================================== Screen backlight/Day mode ========================================================
            if (strcmp(menu->parent->title, "Enter Code") == 0) {
                DescriptionBlock_SetString((char *)get_str_by_lang("Enter your personal 4-digit code to unlock this eBike.", sys_lang));
            }
            // ========================================== Screen backlight/Day mode ========================================================

            // #define BLANK_IF_NOT_ENTERED
#ifdef BLANK_IF_NOT_ENTERED
            char option_text[300] = "";
#else
            char option_text[300] = "•";
#endif
            // char option_text[300] = "＊";
            // char option_text[300] = "*";
            // char option_text[300] = "•";
            // char option_text[300] = "";

#ifdef BLANK_IF_NOT_ENTERED
            if (menu->isExpanded == true) sprintf(option_text, "%s", "•");  // 已編輯才顯示 •
#endif

            if (menu->focus) {
                sprintf(option_text, "%d", menu->number_value);          // 顯示編輯中的PIN Code

#ifdef BLANK_IF_NOT_ENTERED
                if (menu->isExpanded == false) menu->isExpanded = true;  // 紀錄是否已編輯
#endif
            }

            add_pincode_option((uint32_t *)&option_idx, (ITUWidget **)&card_arr[option_idx], (ITUWidget *)Slf_Cards_Background, option_text, &pos_y, menu->focus, options_amount);
        }

        if (menu->type == NUMBER_WITH_DECIMAL_OPTIONS) {
            // ========= 顯示符號 SymbolText (. : -)==========
            ituTextSetFontSize(Slf_SymbolText1, 60);
            ituTextSetString(Slf_SymbolText1, ".");
            // ========= 顯示符號 SymbolText (. : -)==========

            uint8_t options_amount   = RefreshMenuIndex(menu->parent) - 1;  // 確認有幾個選項
            uint8_t value_box_amount = options_amount - 1;                  // -1 扣除 [Confirm Option]

            // ============================ 上下箭頭 ==========================================
            if (menu->focus) {
                int arrow_pos_x = 0;

                if (value_box_amount == 4) {
                    arrow_pos_x = 18 + (menu->title_id - 1) * 54;
                    if (menu->title_id - 1 == 3) arrow_pos_x += 12;
                }

                if (value_box_amount == 3) {
                    arrow_pos_x = 28 + (menu->title_id - 1) * 74;
                    if (menu->title_id - 1 == 2) arrow_pos_x += 12;
                }

                if (value_box_amount == 2) {
                    arrow_pos_x = 48 + (menu->title_id - 1) * 123;
                }

                ituWidgetSetPosition(IncArrow_icon_container, arrow_pos_x, 124);  // 顯示上箭頭
                ituWidgetSetPosition(DecArrow_icon_container, arrow_pos_x, 222);  // 顯示下箭頭
                IncArrow_icon_container->widget.alpha = 255;
                DecArrow_icon_container->widget.alpha = 255;
            }
            // ============================ 上下箭頭 ==========================================

            if (value_box_amount == 4) {
                ituWidgetSetPosition(Slf_SymbolText1, 163, 150);  // 符號位置 SymbolText (. : -)
            }
            if (value_box_amount == 3) {
                ituWidgetSetPosition(Slf_SymbolText1, 148, 150);  // 符號位置 SymbolText (. : -)
            }
            if (value_box_amount == 2) {
                ituWidgetSetPosition(Slf_SymbolText1, 111, 150);  // 符號位置 SymbolText (. : -)
            }

            char option_text[300] = "N";

            sprintf(option_text, "%d", menu->number_value);

            add_number_with_decimal_option((uint32_t *)&option_idx, (ITUWidget **)&card_arr[option_idx], (ITUWidget *)Slf_Cards_Background, option_text, &pos_y, menu->focus, options_amount);
        }

        if (menu->type == NUMBER_WITH_2DECIMAL_OPTIONS) {
            // ========= 顯示符號 SymbolText (. : -)==========
            ituTextSetFontSize(Slf_SymbolText1, 60);
            ituTextSetString(Slf_SymbolText1, ".");
            // ========= 顯示符號 SymbolText (. : -)==========

            uint8_t options_amount   = RefreshMenuIndex(menu->parent) - 1;  // 確認有幾個選項
            uint8_t value_box_amount = options_amount - 1;                  // -1 扣除 [Confirm Option]

            displayDefault_DescriptionBlock();

            // ============================ 上下箭頭 ==========================================
            if (menu->focus) {
                int arrow_pos_x = 0;

                if (value_box_amount == 4) {
                    arrow_pos_x = 18 + (menu->title_id - 1) * 54;
                    if (menu->title_id - 1 >= 2) arrow_pos_x += 12;
                }

                if (value_box_amount == 3) {
                    arrow_pos_x = 28 + (menu->title_id - 1) * 74;
                    if (menu->title_id - 1 >= 1) arrow_pos_x += 12;
                }

                if (value_box_amount == 2) {
                    arrow_pos_x = 48 + (menu->title_id - 1) * 123;
                }

                ituWidgetSetPosition(IncArrow_icon_container, arrow_pos_x, 124);  // 顯示上箭頭
                ituWidgetSetPosition(DecArrow_icon_container, arrow_pos_x, 222);  // 顯示下箭頭
                IncArrow_icon_container->widget.alpha = 255;
                DecArrow_icon_container->widget.alpha = 255;
            }
            // ============================ 上下箭頭 ==========================================

            if (value_box_amount == 4) {
                ituWidgetSetPosition(Slf_SymbolText1, 109, 150);  // 符號位置 SymbolText (. : -)
            }
            if (value_box_amount == 3) {
                ituWidgetSetPosition(Slf_SymbolText1, 73, 150);   // 符號位置 SymbolText (. : -)
            }
            if (value_box_amount == 2) {
                ituWidgetSetPosition(Slf_SymbolText1, 111, 150);  // 符號位置 SymbolText (. : -)
            }

            if (strcmp(menu->parent->title, "Tire pressure upper limit") == 0 || strcmp(menu->parent->title, "Tire pressure lower limit") == 0) {
                DescriptionBlock_SetString((char *)get_str_by_lang("Please refer to the pressure range on the tire sidewall and setup a proper value of alarm.", sys_lang));
                Slf_Description_TextBox8->text.letterSpacing = 0;
            }

            char option_text[300] = "N";

            sprintf(option_text, "%d", menu->number_value);

            add_number_with_2decimal_option((uint32_t *)&option_idx, (ITUWidget **)&card_arr[option_idx], (ITUWidget *)Slf_Cards_Background, option_text, &pos_y, menu->focus, options_amount);
        }

        if (menu->type == DATE_OPTIONS) {
            displayDefault_DescriptionBlock();

            DescriptionBlock_SetString((char *)get_str_by_lang("Set the date", sys_lang));

            // ========= 顯示符號 SymbolText (. : -)==========
            ituTextSetFontSize(Slf_SymbolText1, 40);
            ituTextSetString(Slf_SymbolText1, "-");
            ituWidgetSetPosition(Slf_SymbolText1, 111, 158);
            // ========= 顯示符號 SymbolText (. : -)==========

            // ============================ 上下箭頭 ============================================
            if (menu->focus) {
                int arrow_pos_x = 0;
                arrow_pos_x     = 45 + (menu->title_id - 1) * 123;

                ituWidgetSetPosition(IncArrow_icon_container, arrow_pos_x, 124);  // 顯示上箭頭
                ituWidgetSetPosition(DecArrow_icon_container, arrow_pos_x, 222);  // 顯示下箭頭
                IncArrow_icon_container->widget.alpha = 255;
                DecArrow_icon_container->widget.alpha = 255;
            }
            // ============================ 上下箭頭 ============================================

            char option_text[300] = "DAT";

            if (menu->title_id == 1) {
                sprintf(option_text, "%s", getMonth_str(menu->number_value));
            }
            else if (menu->title_id == 2) {
                sprintf(option_text, "%d", menu->number_value);
            }

            add_date_option((uint32_t *)&option_idx, (ITUWidget **)&card_arr[option_idx], (ITUWidget *)Slf_Cards_Background, option_text, &pos_y, menu->focus);
        }

        if (menu->type == ESHIFT_ADJUST_OPTIONS) {
            displayDefault_DescriptionBlock();

            // xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx 確認 E-Shift Adjustment 要顯示哪一種描述 xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
            uint8_t is_remote2_exist = 0;
            SLF_EVENT_HANDLER(SLF_EVT_CHECK_REMOTE2_EXIST, (void *)&is_remote2_exist);

            uint8_t is_r_ring_exist = 0;
            SLF_EVENT_HANDLER(SLF_EVT_CHECK_RIGHT_RING_EXIST, (void *)&is_r_ring_exist);

            uint8_t is_remote1_exist = 0;
            SLF_EVENT_HANDLER(SLF_EVT_CHECK_REMOTE1_EXIST, (void *)&is_remote1_exist);

            // (1) 顯示: Right ▲/▼ to adjust. Right middle button to switch Gear/Offset.
            // (2) 顯示: ◀/▶ to adjust. ▲/▼ to switch Gear/Offset.
            uint8_t eShift_adj_description_type = 1;

            if (is_remote2_exist) {
                if (is_r_ring_exist) {
                    eShift_adj_description_type = 1;
                }
                else if (is_remote1_exist) {
                    eShift_adj_description_type = 2;
                }
            }
            else if (is_remote1_exist) {
                eShift_adj_description_type = 2;
            }

            if (eShift_adj_description_type == 1) {
                DescriptionBlock_SetString((char *)get_str_by_lang("Right ▲/▼ to adjust. Right middle button to switch Gear/Offset.", sys_lang));
            }
            else if (eShift_adj_description_type == 2) {
                DescriptionBlock_SetString((char *)get_str_by_lang("◀/▶ to adjust. ▲/▼ to switch Gear/Offset.", sys_lang));
            }
            // xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx 確認 E-Shift Adjustment 要顯示哪一種描述 xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

            ituTextSetString(Slf_SubTitle_Text1, (char *)get_str_by_lang("Offset", sys_lang));
            ituWidgetSetPosition(Slf_SubTitle_Text1, -60, 110);
            ituTextSetFontSize(Slf_SubTitle_Text1, 16);

            ituTextSetString(Slf_SubTitle_Text2, (char *)get_str_by_lang("Gear", sys_lang));
            ituWidgetSetPosition(Slf_SubTitle_Text2, 60, 110);
            ituTextSetFontSize(Slf_SubTitle_Text2, 16);

            // ============================ 上下箭頭 ==========================================
            uint8_t value_box_amount = 2;

            if (menu->focus) {
                int arrow_pos_x = 0;
                if (value_box_amount == 4) arrow_pos_x = 18 + (menu->title_id - 1) * 59;
                if (value_box_amount == 3) arrow_pos_x = 28 + (menu->title_id - 1) * 78;
                if (value_box_amount == 2) arrow_pos_x = 48 + (menu->title_id - 1) * 117;
                if (value_box_amount == 1) arrow_pos_x = 106;

                ituWidgetSetPosition(IncArrow_icon_container, arrow_pos_x, 124);  // 顯示上箭頭
                ituWidgetSetPosition(DecArrow_icon_container, arrow_pos_x, 222);  // 顯示下箭頭
                IncArrow_icon_container->widget.alpha = 255;
                DecArrow_icon_container->widget.alpha = 255;
            }
            // ============================ 上下箭頭 ==========================================

            int8_t  offset = 0;  // 負數顯示 "-"   正數不顯示"+"
            uint8_t gear   = 0;

            // --------- 取得 SG 64F E-Shift 校正檔位相關即時數值 ----------------
            SLF_EVENT_HANDLER(SLF_EVT_GET_SG_ESHIFT_GEAR_OFFSET, (void *)&offset);
            SLF_EVENT_HANDLER(SLF_EVT_GET_SG_ESHIFT_GEAR_INDEX, (void *)&gear);

            char option_text[300] = "--";

            if (menu->title_id == 1) {
                if (offset != -128) sprintf(option_text, "%d", offset);  // offset = -128 : 顯示 "--"
            }
            else if (menu->title_id == 2) {
                if (gear != 0) sprintf(option_text, "%d", gear);         // gear = 0      : 顯示 "--"
            }

            add_eshift_adj_option((uint32_t *)&option_idx, (ITUWidget **)&card_arr[option_idx], (ITUWidget *)Slf_Cards_Background, option_text, &pos_y, menu->focus);
        }

        if (menu->type == YEAR_OPTIONS) {
            displayDefault_DescriptionBlock();

            DescriptionBlock_SetString((char *)get_str_by_lang("Set the date", sys_lang));

            // ========= 顯示符號 SymbolText (. : -)==========
            ituTextSetFontSize(Slf_SymbolText1, 40);
            ituTextSetString(Slf_SymbolText1, "");
            ituWidgetSetPosition(Slf_SymbolText1, 111, 158);
            // ========= 顯示符號 SymbolText (. : -)==========

            // ============================ 上下箭頭 ============================================
            if (menu->focus) {
                int arrow_pos_x = 0;
                arrow_pos_x     = 45 + (menu->title_id - 1) * 123;

                ituWidgetSetPosition(IncArrow_icon_container, arrow_pos_x, 124);  // 顯示上箭頭
                ituWidgetSetPosition(DecArrow_icon_container, arrow_pos_x, 222);  // 顯示下箭頭
                IncArrow_icon_container->widget.alpha = 255;
                DecArrow_icon_container->widget.alpha = 255;
            }
            // ============================ 上下箭頭 ============================================

            char option_text[300] = "YY";

            if (menu->title_id == 1) {
                sprintf(option_text, "%d", menu->number_value);
            }
            else if (menu->title_id == 2) {
                sprintf(option_text, "%02d", menu->number_value);
            }

            add_date_year_option((uint32_t *)&option_idx, (ITUWidget **)&card_arr[option_idx], (ITUWidget *)Slf_Cards_Background, option_text, &pos_y, menu->focus);
        }

        if (menu->type == TIME_OPTIONS) {
            displayDefault_DescriptionBlock();

            DescriptionBlock_SetString((char *)get_str_by_lang("Set the time", sys_lang));

            // ========= 顯示符號 SymbolText (. : -)==========
            ituTextSetFontSize(Slf_SymbolText1, 60);
            ituTextSetString(Slf_SymbolText1, ":");
            ituWidgetSetPosition(Slf_SymbolText1, 111, 150);
            // ========= 顯示符號 SymbolText (. : -)==========

            // ============================ 上下箭頭 ============================================
            if (menu->focus) {
                int arrow_pos_x = 0;
                arrow_pos_x     = 45 + (menu->title_id - 1) * 123;

                ituWidgetSetPosition(IncArrow_icon_container, arrow_pos_x, 124);  // 顯示上箭頭
                ituWidgetSetPosition(DecArrow_icon_container, arrow_pos_x, 222);  // 顯示下箭頭
                IncArrow_icon_container->widget.alpha = 255;
                DecArrow_icon_container->widget.alpha = 255;
            }
            // ============================ 上下箭頭 ============================================

            char option_text[300] = "TT";

            if (menu->title_id == 1) {       // hour
                sprintf(option_text, "%02d", menu->number_value);
            }
            else if (menu->title_id == 2) {  // minute
                sprintf(option_text, "%02d", menu->number_value);
            }

            add_time_option((uint32_t *)&option_idx, (ITUWidget **)&card_arr[option_idx], (ITUWidget *)Slf_Cards_Background, option_text, &pos_y, menu->focus);
        }

        if (strcmp(menu->title, "Restore default") == 0) {
            set_card_item_color((ITUContainer *)card_arr[option_idx - 1], (ITUColor){255, 255, 0, 0});
        }

        if (menu->focus) {
            set_card_background_alpha((ITUContainer *)card_arr[option_idx - 1], FOCUSED_CARD_ALPHA);
        }
        else {
            if ((menu->type == MENU_GROUP && menu->root == 0) && menu->isExpanded) {
                set_card_background_alpha((ITUContainer *)card_arr[option_idx - 1], 0);
            }
            else {
                set_card_background_alpha((ITUContainer *)card_arr[option_idx - 1], DEFAULT_CARD_ALPHA);
            }
        }

        if (menu->type == CONFIRM_OPTION) {  // "E-Shift Adjustment 畫面 Confirm Always Focus 因為 按L2或 L1+L3就可以離開"
            if (strcmp(menu->parent->title, "E-Shift Adjustments") == 0) {
                if (menu->parent->number_value == 0xEA3) {
                    set_card_background_alpha((ITUContainer *)card_arr[option_idx - 1], FOCUSED_CARD_ALPHA);
                }
            }
        }

        Slf_Cards_Background->icon.widget.rect.height = pos_y + 10;
        // xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

        if (menu->type == MENU_GROUP && menu->isExpanded) {
            RefreshCardsByMenuItem(menu->child);
        }
        menu = menu->next;
    }
}
// ---------------------------------------------------------------------------------------------

void adjustBodyPosY_by_focus_index_posY(MenuItem *menu, uint32_t focus_idx) {
    if (menu != NULL) {
        int view_height = Slf_Cards_Container->widget.rect.height;
        int focus_y     = card_arr[focus_idx]->widget.rect.y + card_arr[focus_idx]->widget.rect.height;

        int  body_height = Slf_Cards_Background->icon.widget.rect.height;
        int *body_y      = &Slf_Cards_Background->icon.widget.rect.y;

        if (body_height > view_height) {  // 需要調整 body_y

            int max_scroll_pos = body_height - view_height;

            if (focus_y >= ((view_height * 3) / 4)) {
                *body_y = ((view_height * 3) / 4) - focus_y;
                if (*body_y < -max_scroll_pos) {
                    *body_y = -max_scroll_pos;
                }
            }
            else {
                *body_y = 0;
            }

            // xxxxxxxxxxxxxxxxxxxxxxxxxx ScrollBar xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
            int  track_height = Slf_ScrollBar_Track_Background->icon.widget.rect.height;
            int *thumb_height = &Slf_ScrollBar_Thumb_Background->icon.widget.rect.height;
            int *thumb_y      = &Slf_ScrollBar_Thumb_Background->icon.widget.rect.y;

            *thumb_height = (track_height * view_height) / body_height;
            *thumb_y      = (-(*body_y) * (track_height - (*thumb_height))) / max_scroll_pos;

            ituWidgetSetVisible(Slf_ScrollBar_Track_Background, true);
            // xxxxxxxxxxxxxxxxxxxxxxxxxx ScrollBar xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
        }
        else {
            // xxxxxxxxxxxxxxxxxx ScrollBar xxxxxxxxxxxxxxxxxxxxxxxxxxxx
            ituWidgetSetVisible(Slf_ScrollBar_Track_Background, false);
            // xxxxxxxxxxxxxxxxxx ScrollBar xxxxxxxxxxxxxxxxxxxxxxxxxxxx
            *body_y = 0;
        }

        // printf("body_y:%d, body_height:%d, view_height:%d, ((view_height * 3) / 4):%d , focus_y: %d\n", *body_y, body_height, view_height, ((view_height * 3) / 4), focus_y);
    }
}

void RefreshNewFocusIndex(uint8_t new_focus_idx) {
    focus_idx = new_focus_idx;

    options_num = RefreshMenuIndex(menu);
    // printf("options_num: %d\n", options_num);

    setFocusToMenuItemByIndex(menu, focus_idx);

    // 刷新 Menu UI
    RefreshCardsByMenuItem(menu);
    adjustBodyPosY_by_focus_index_posY(menu, focus_idx);
}

void EnterNextMenu(MenuItem *next_menu) {
    // 暫存目前的選單 & 索引
    return_menu    = menu;
    menu->retIndex = focus_idx;

    // 全域 menu 指向 新選單
    menu          = next_menu;
    menu->retMenu = return_menu;
}

void ReturnPreviousMenu() {
    return_menu = menu->retMenu;

    // 釋放目前的選單
    destroyMenuItem(menu);

    // 全域 menu 指向 上一層選單
    menu      = return_menu;
    focus_idx = menu->retIndex;
}

void Slf_MENU_EXIT() {
    slf_ui_visible = false;
    Slf_ui_hide();
    if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_MENU_EXIT, NULL);
}

void Slf_MENU_RETURN() {
    MenuItem *focus_item;
    ReturnPreviousMenu();
    RefreshNewFocusIndex(focus_idx);
    focus_item = getMenuItemByIndex(menu, focus_idx);
}

uint32_t get_output_value_from_boxes(MenuItem *focus_item, uint8_t value_box_amount) {
    uint32_t output_value = 0;

    if (value_box_amount == 4) {
        output_value = (1000 * focus_item->parent->child->number_value)
                     + (100 * focus_item->parent->child->next->number_value)
                     + (10 * focus_item->parent->child->next->next->number_value)
                     + (1 * focus_item->parent->child->next->next->next->number_value);
    }
    else if (value_box_amount == 3) {
        output_value = (100 * focus_item->parent->child->number_value)
                     + (10 * focus_item->parent->child->next->number_value)
                     + (1 * focus_item->parent->child->next->next->number_value);
    }
    else if (value_box_amount == 2) {
        output_value = (10 * focus_item->parent->child->number_value)
                     + (1 * focus_item->parent->child->next->number_value);
    }
    else if (value_box_amount == 1) {
        output_value = focus_item->parent->child->number_value;
    }

    return output_value;
}

void FocusItem_Action_Process(MenuItem *focus_item, FocusItem_Action_t action) {
    if (!focus_item) return;

    bool execute_default = false;
    bool execute_numbers = false;

    if (strcmp(menu->title, "Welcome") == 0) {
        if (action == Focus_OnEnter) {
            if (strcmp(focus_item->title, "Confirm") == 0) {
                EnterNextMenu(create_mostOptions_menu("Language", 0, sys_lang));
                RefreshNewFocusIndex(1);
                return;
            }
        }
    }

    if (strcmp(menu->title, "Settings") == 0) {
        if (action == Focus_Previous)
            execute_default = true;
        else if (action == Focus_Next)
            execute_default = true;
        else if (action == Focus_Return) {
            Slf_MENU_EXIT();
            return;
        }
        else if (action == Focus_OnEnter) {
            if (strcmp(focus_item->title, "Return") == 0) {
                Slf_MENU_EXIT();
                return;
            }
            else if (focus_item->type == MENU_GROUP) {
                toggleGroup(focus_item);
                RefreshNewFocusIndex(focus_idx);
                printMenu(menu, 0);
                return;
            }
#pragma region Bike_light
            else if (strcmp(focus_item->title, "Bike light") == 0) {
                EnterNextMenu(create_bike_light_menu());
                RefreshNewFocusIndex(1);
                return;
            }
#pragma endregion

#pragma region Riding
            else if (strcmp(focus_item->title, "Trip data") == 0) {
                EnterNextMenu(create_trip_menu());
                RefreshNewFocusIndex(1);
                return;
            }
            else if (strcmp(focus_item->title, "Brightness") == 0) {
                EnterNextMenu(create_screen_backlight_menu());
                RefreshNewFocusIndex(1);
                return;
            }
            else if (strcmp(focus_item->title, "E-Shift") == 0) {
                EnterNextMenu(create_eShift_menu());
                RefreshNewFocusIndex(1);
                return;
            }
            else if (strcmp(focus_item->title, "Radar") == 0) {
                EnterNextMenu(create_radar_menu());
                RefreshNewFocusIndex(1);
                return;
            }
#pragma endregion

#pragma region ELock
            else if (strcmp(focus_item->title, "Lock My eBike") == 0) {
                EnterNextMenu(create_fewOptions_menu(focus_item->title, focus_item->title_id, 2));
                RefreshNewFocusIndex(1);
                return;
            }
            else if (strcmp(focus_item->title, "E-Lock Settings") == 0) {
                storeCurrentElockSettingsToBuffer();  // 進入 E-Lock Settings 選單先把設定前的參數暫存
                EnterNextMenu(create_elockSettings_menu());
                RefreshNewFocusIndex(1);
                return;
            }
#pragma endregion

#pragma region Screen_layout
            else if (strcmp(focus_item->title, "Add screen") == 0) {
                EnterNextMenu(create_add_screen_menu());
                RefreshNewFocusIndex(1);
                return;
            }
            else if (strcmp(focus_item->title, "Screen ") == 0) {  // Edit screen <index>
                uint8_t index = focus_item->title_id - 1;
                EnterNextMenu(create_edit_screen_menu(index + 1, data_screens[index]));
                RefreshNewFocusIndex(1);
                return;
            }
            else if (strcmp(focus_item->title, "Restore default ") == 0) {  // Restore default (Only Screen layout)
                EnterNextMenu(create_fewOptions_menu(focus_item->title, focus_item->title_id, 2));
                RefreshNewFocusIndex(1);
                return;
            }
#pragma endregion

#pragma region Accessories
            else if (strcmp(focus_item->title, "Add accessories") == 0) {
                EnterNextMenu(create_mostOptions_menu(focus_item->title, focus_item->title_id, 0));
                menu->number_value   = 0x4CA1;  // 0x4CA1 選擇Scan類型
                options_select_index = 0;
                RefreshNewFocusIndex(1);
                return;
            }
            else if (strcmp(focus_item->title, "Front Tire Checker") == 0) {
                EnterNextMenu(create_giant_tpms_front_menu());
                RefreshNewFocusIndex(1);
                return;
            }
            else if (strcmp(focus_item->title, "Rear Tire Checker") == 0) {
                EnterNextMenu(create_giant_tpms_rear_menu());
                RefreshNewFocusIndex(1);
                return;
            }
            else if (strcmp(focus_item->title, "Left RideControl") == 0) {
                EnterNextMenu(create_left_ridecontrol_menu());
                RefreshNewFocusIndex(1);
                return;
            }
            else if (strcmp(focus_item->title, "Right RideControl") == 0) {
                EnterNextMenu(create_right_ridecontrol_menu());
                RefreshNewFocusIndex(1);
                return;
            }
#pragma endregion

#pragma region System
            else if (strcmp(focus_item->title, "ANT+ Broadcast") == 0) {
                EnterNextMenu(create_fewOptions_menu(focus_item->title, focus_item->title_id, 2));

                // ===================== get ant_broadcast =============================
                uint8_t ant_broadcast = 0;
                SLF_EVENT_HANDLER(SLF_EVT_GET_ANT_BROADCAST, (void *)&ant_broadcast);
                // ===================== get ant_broadcast =============================

                if (ant_broadcast == false) {
                    RefreshNewFocusIndex(2);
                }
                else if (ant_broadcast == true) {
                    RefreshNewFocusIndex(1);
                }
                return;
            }

            else if (strcmp(focus_item->title, "Language") == 0) {
                EnterNextMenu(create_mostOptions_menu(focus_item->title, focus_item->title_id, sys_lang));
                RefreshNewFocusIndex(1);
                return;
            }
            else if (strcmp(focus_item->title, "Date & Time") == 0) {
                EnterNextMenu(create_dateTime_menu());
                RefreshNewFocusIndex(1);
                return;
            }
            else if (strcmp(focus_item->title, "Unit") == 0) {
                EnterNextMenu(create_fewOptions_menu(focus_item->title, focus_item->title_id, 2));
                if (sys_unit == 0) {       // Metric
                    RefreshNewFocusIndex(1);
                }
                else if (sys_unit == 1) {  // Imperial
                    RefreshNewFocusIndex(2);
                }
                return;
            }
            else if (strcmp(focus_item->title, "Restore default") == 0) {
                EnterNextMenu(create_fewOptions_menu(focus_item->title, focus_item->title_id, 2));
                RefreshNewFocusIndex(1);
            }
#pragma endregion

#pragma region EBike_details
            else if (strcmp(focus_item->title, "Bike details") == 0) {
                EnterNextMenu(create_bike_menu());
                RefreshNewFocusIndex(1);
                return;
            }
            else if (strcmp(focus_item->title, "E-Parts") == 0) {
                EnterNextMenu(create_eparts_menu());
                RefreshNewFocusIndex(1);
                return;
            }
#pragma endregion
        }
    }

#pragma region Bike_light
    else if (strcmp(menu->title, "Bike light") == 0) {
        if (action == Focus_Previous)
            execute_default = true;
        else if (action == Focus_Next)
            execute_default = true;
        else if (action == Focus_Return) {
            Slf_MENU_RETURN();
            return;
        }
        else if (action == Focus_OnEnter) {
            if (strcmp(focus_item->title, "Return") == 0) {
                Slf_MENU_RETURN();
                return;
            }
            else if (strcmp(focus_item->title, "Front light") == 0) {
                SLF_EVENT_HANDLER(SLF_EVT_TURN_ON_OFF_FRONT_LIGHT, NULL);
                return;
            }
        }
    }
#pragma endregion

#pragma region Riding
    else if (strcmp(menu->title, "Trip data") == 0) {
        if (action == Focus_Previous)
            execute_default = true;
        else if (action == Focus_Next)
            execute_default = true;
        else if (action == Focus_Return) {
            Slf_MENU_RETURN();
            return;
        }
        else if (action == Focus_OnEnter) {
            if (strcmp(focus_item->title, "Return") == 0) {
                Slf_MENU_RETURN();
                return;
            }
            else if (strcmp(focus_item->title, "Reset Trip distance") == 0) {
                EnterNextMenu(create_fewOptions_menu(focus_item->title, focus_item->title_id, 2));
                RefreshNewFocusIndex(1);
                return;
            }
        }
    }

    else if (strcmp(menu->title, "Reset Trip distance") == 0) {
        if (action == Focus_Previous)
            execute_default = true;
        else if (action == Focus_Next)
            execute_default = true;
        else if (action == Focus_Return) {
            Slf_MENU_RETURN();
            return;
        }
        else if (action == Focus_OnEnter) {
            if (strcmp(focus_item->title, "Yes") == 0) {
                if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_RESET_TRIP, NULL);
            }
            Slf_MENU_RETURN();
            return;
        }
    }

    else if (strcmp(menu->title, "Brightness") == 0) {
        if (action == Focus_Previous)
            execute_default = true;
        else if (action == Focus_Next)
            execute_default = true;
        else if (action == Focus_Return) {
            Slf_MENU_RETURN();
            return;
        }
        else if (action == Focus_OnEnter) {
            if (strcmp(focus_item->title, "Return") == 0) {
                Slf_MENU_RETURN();
                return;
            }
            else if (strcmp(focus_item->title, "Brightness Mode") == 0) {
                uint8_t brightnessMode = 0;
                SLF_EVENT_HANDLER(SLF_EVT_GET_BRIGHTNESS_MODE, (void *)&brightnessMode);
                EnterNextMenu(create_mostOptions_menu(focus_item->title, focus_item->title_id, brightnessMode));
                RefreshNewFocusIndex(1);
                return;
            }
            else if (strcmp(focus_item->title, "Day Brightness") == 0) {
                EnterNextMenu(create_numOptions_menu(focus_item->title, focus_item->title_id, 1, dayMode_value));
                RefreshNewFocusIndex(1);
                return;
            }
            else if (strcmp(focus_item->title, "Night Brightness") == 0) {
                EnterNextMenu(create_numOptions_menu(focus_item->title, focus_item->title_id, 1, nightMode_value));
                RefreshNewFocusIndex(1);
                return;
            }
        }
    }

    else if (strcmp(menu->title, "Brightness Mode") == 0) {
        if (focus_item->type == MOST_OPTIONS) {
            uint8_t is_remote2_exist = 0;
            SLF_EVENT_HANDLER(SLF_EVT_CHECK_REMOTE2_EXIST, (void *)&is_remote2_exist);
            uint8_t opt_base = 2;
            if (is_remote2_exist == 1)
                opt_base = 1;  // 有Auto(0x1), Day(0x2), Night(0x3)選項
            else if (is_remote2_exist == 0)
                opt_base = 2;  // 只有 Day(0x2), Night(0x3)選項

            if (action == Focus_Previous) {
                uint8_t select_brightnessMode_idx = menu->number_value;
                if (select_brightnessMode_idx < 3)
                    select_brightnessMode_idx++;
                else
                    select_brightnessMode_idx = opt_base;  // cycle
                menu->number_value = select_brightnessMode_idx;
                RefreshNewFocusIndex(focus_idx);
                return;
            }
            else if (action == Focus_Next) {
                uint8_t select_brightnessMode_idx = menu->number_value;
                if (select_brightnessMode_idx > opt_base)
                    select_brightnessMode_idx--;
                else
                    select_brightnessMode_idx = 3;  // cycle
                menu->number_value = select_brightnessMode_idx;
                RefreshNewFocusIndex(focus_idx);
                return;
            }
            else if (action == Focus_Return) {
                Slf_MENU_RETURN();
                return;
            }
            else if (action == Focus_OnEnter) {
                action          = Focus_Next;
                execute_default = true;
            }
        }
        else if (focus_item->type == CONFIRM_OPTION) {
            if (action == Focus_Return) {
                action          = Focus_Previous;
                execute_default = true;
            }
            else if (action == Focus_OnEnter) {
                uint8_t select_brightnessMode_idx = menu->number_value;
                SLF_EVENT_HANDLER(SLF_EVT_SET_BRIGHTNESS_MODE_TO_SG, &select_brightnessMode_idx);
                Slf_MENU_RETURN();
            }
        }
    }

    else if (strcmp(menu->title, "Day Brightness") == 0) {
        if (focus_item->type == NUMBER_OPTIONS) {
            if (action == Focus_Previous) {
                if (focus_item->number_value < 10)
                    focus_item->number_value++;
                else
                    focus_item->number_value = 1;  // cycle
                RefreshNewFocusIndex(focus_idx);
                return;
            }
            else if (action == Focus_Next) {
                if (focus_item->number_value > 1)
                    focus_item->number_value--;
                else
                    focus_item->number_value = 10;  // cycle
                RefreshNewFocusIndex(focus_idx);
                return;
            }
            else if (action == Focus_Return) {
                Slf_MENU_RETURN();
                return;
            }
            else if (action == Focus_OnEnter) {
                action          = Focus_Next;
                execute_default = true;
            }
        }
        else if (focus_item->type == CONFIRM_OPTION) {
            if (action == Focus_Return) {
                action          = Focus_Previous;
                execute_default = true;
            }
            else if (action == Focus_OnEnter) {
                uint32_t output_value = focus_item->parent->child->number_value;
                dayMode_value         = (uint8_t)output_value;
                SLF_EVENT_HANDLER(SLF_EVT_SET_BacklightDayMode_TO_SG, NULL);
                Slf_MENU_RETURN();
            }
        }
    }

    else if (strcmp(menu->title, "Night Brightness") == 0) {
        if (focus_item->type == NUMBER_OPTIONS) {
            if (action == Focus_Previous) {
                if (focus_item->number_value < 10)
                    focus_item->number_value++;
                else
                    focus_item->number_value = 1;  // cycle
                RefreshNewFocusIndex(focus_idx);
                return;
            }
            else if (action == Focus_Next) {
                if (focus_item->number_value > 1)
                    focus_item->number_value--;
                else
                    focus_item->number_value = 10;  // cycle
                RefreshNewFocusIndex(focus_idx);
                return;
            }
            else if (action == Focus_Return) {
                Slf_MENU_RETURN();
                return;
            }
            else if (action == Focus_OnEnter) {
                action          = Focus_Next;
                execute_default = true;
            }
        }
        else if (focus_item->type == CONFIRM_OPTION) {
            if (action == Focus_Return) {
                action          = Focus_Previous;
                execute_default = true;
            }
            else if (action == Focus_OnEnter) {
                uint32_t output_value = focus_item->parent->child->number_value;
                nightMode_value       = (uint8_t)output_value;
                SLF_EVENT_HANDLER(SLF_EVT_SET_BacklightNightMode_TO_SG, NULL);
                Slf_MENU_RETURN();
            }
        }
    }

    else if (strcmp(menu->title, "E-Shift") == 0) {
        if (action == Focus_Previous)
            execute_default = true;
        else if (action == Focus_Next)
            execute_default = true;
        else if (action == Focus_Return) {
            Slf_MENU_RETURN();
            return;
        }
        else if (action == Focus_OnEnter) {
            if (strcmp(focus_item->title, "Return") == 0) {
                Slf_MENU_RETURN();
                return;
            }
            else if (strcmp(focus_item->title, "E-Shift Adjustments") == 0) {
                EnterNextMenu(create_fewOptions_menu(focus_item->title, focus_item->title_id, 2));
                menu->number_value = 0xEA1;  // 確認是否要開始校正
                RefreshNewFocusIndex(1);
                return;
            }
        }
    }

    else if (strcmp(menu->title, "E-Shift Adjustments") == 0) {
        if (menu->number_value == 0xEA1) {
            if (action == Focus_Previous)
                execute_default = true;
            else if (action == Focus_Next)
                execute_default = true;
            else if (action == Focus_Return) {
                Slf_MENU_RETURN();
                return;
            }
            else if (action == Focus_OnEnter) {
                if (strcmp(focus_item->title, "Yes") == 0) {
                    // ui_status  0x7 => 0x10 (Eshift Calibrating)
                    SLF_EVENT_HANDLER(SLF_EVT_SET_UI_STATUS_ESHIFT_CAL, NULL);  // 告訴SG HMI已經進入 ui_status = 0x10 (E-Shift Calicration)

                    return_delay_cnt = 295;                                     // 295 = 5 sec
                    return;
                }
                else if (strcmp(focus_item->title, "No") == 0) {
                    Slf_MENU_RETURN();
                    return;
                }
            }
        }

        if (menu->number_value == 0xEA2) {
            if (action == Focus_Previous)
                execute_default = true;
            else if (action == Focus_Next)
                execute_default = true;
            else if (action == Focus_Return) {
                if (menu->retMenu->number_value == 0xEA1) {
                    Slf_MENU_RETURN();
                    Slf_MENU_RETURN();
                }
                else if (menu->retMenu->number_value == 0xEA3) {
                    Slf_MENU_RETURN();
                    Slf_MENU_RETURN();
                    Slf_MENU_RETURN();
                }
                return;
            }
            else if (action == Focus_OnEnter) {
                if (strcmp(focus_item->title, "Confirm") == 0) {
                    if (menu->retMenu->number_value == 0xEA1) {
                        Slf_MENU_RETURN();
                        Slf_MENU_RETURN();
                    }
                    else if (menu->retMenu->number_value == 0xEA3) {
                        Slf_MENU_RETURN();
                        Slf_MENU_RETURN();
                        Slf_MENU_RETURN();
                    }
                    return;
                }
            }
        }

        if (menu->number_value == 0xEA3) {
            uint8_t exit_eshift_cal = 0;

            if (action == Focus_Previous)
                return;
            else if (action == Focus_Next)
                return;
            else if (action == Focus_Return) {
                exit_eshift_cal = 1;
            }
            else if (action == Focus_OnEnter) {
                exit_eshift_cal = 1;
            }
            if (exit_eshift_cal) {
                // ui_status  0x10 => 0x7 (Menu)
                SLF_EVENT_HANDLER(SLF_EVT_SET_UI_STATUS_MENU, NULL);  // 告訴SG HMI已經進入 ui_status = 0x7 (Menu)
                Slf_MENU_RETURN();
                Slf_MENU_RETURN();
                Slf_MENU_RETURN();
                return;
            }
        }
    }

    else if (strcmp(menu->title, "Radar") == 0) {
        if (action == Focus_Previous)
            execute_default = true;
        else if (action == Focus_Next)
            execute_default = true;
        else if (action == Focus_Return) {
            Slf_MENU_RETURN();
            return;
        }
        else if (action == Focus_OnEnter) {
            if (strcmp(focus_item->title, "Return") == 0) {
                Slf_MENU_RETURN();
                return;
            }
            else if (strcmp(focus_item->title, "Alarm") == 0) {
                sys_radar_alarm_func = (sys_radar_alarm_func + 1) % 2;
                SLF_EVENT_HANDLER(SLF_EVT_SET_RadarConfig_TO_SG, NULL);
                RefreshNewFocusIndex(focus_idx);
                return;
            }
            else if (strcmp(focus_item->title, "Alarm beep") == 0) {
                sys_radar_alarm_sound = (sys_radar_alarm_sound + 1) % 2;
                SLF_EVENT_HANDLER(SLF_EVT_SET_RadarConfig_TO_SG, NULL);
                RefreshNewFocusIndex(focus_idx);
                return;
            }
        }
    }
#pragma endregion

#pragma region ELock
    else if (strcmp(menu->title, "Lock My eBike") == 0) {
        if (action == Focus_Previous)
            execute_default = true;
        else if (action == Focus_Next)
            execute_default = true;
        else if (action == Focus_Return) {
            Slf_MENU_RETURN();
            return;
        }
        else if (action == Focus_OnEnter) {
            if (strcmp(focus_item->title, "Yes") == 0) {
                SLF_EVENT_HANDLER(SLF_EVT_SEND_ELOCK_LOCK_NOW_TO_SG, NULL);  // 告訴SG馬上上鎖
                return_delay_cnt = 41;                                       // 41 = 0.7s,
            }
            Slf_MENU_RETURN();
            return;
        }
    }
    else if (strcmp(menu->title, "E-Lock Settings") == 0) {
        if (action == Focus_Previous)
            execute_default = true;
        else if (action == Focus_Next)
            execute_default = true;
        else if (action == Focus_Return) {
            slf_send_eLock_setting_protobuf_to_sg20();
            Slf_MENU_RETURN();
            return;
        }
        else if (action == Focus_OnEnter) {
            if (strcmp(focus_item->title, "Return") == 0) {
                slf_send_eLock_setting_protobuf_to_sg20();
                Slf_MENU_RETURN();
                return;
            }
            else if (strcmp(focus_item->title, "Power Lock") == 0) {
                EnterNextMenu(create_fewOptions_menu(focus_item->title, focus_item->title_id, 2));
                if (sys_power_lock == 1) RefreshNewFocusIndex(1);
                if (sys_power_lock == 0) RefreshNewFocusIndex(2);
                return;
            }
            else if (strcmp(focus_item->title, "Auto Lock") == 0) {
                EnterNextMenu(create_fewOptions_menu(focus_item->title, focus_item->title_id, 1));
                menu->number_value = 0xAF8;  // MENU選單 -> Auto Lock 功能描述頁面
                RefreshNewFocusIndex(1);
                return;
            }
            else if (strcmp(focus_item->title, "Operation Sound") == 0) {
                sys_op_sound_of_lock = (sys_op_sound_of_lock == true) ? false : true;
                RefreshNewFocusIndex(focus_idx);
                return;
            }
            else if (strcmp(focus_item->title, "Motion Alarm") == 0) {
                sys_motion_alarm_of_lock = (sys_motion_alarm_of_lock == true) ? false : true;
                RefreshNewFocusIndex(focus_idx);
                return;
            }
        }
    }
    else if (strcmp(menu->title, "Power Lock") == 0) {
        if (action == Focus_Previous)
            execute_default = true;
        else if (action == Focus_Next)
            execute_default = true;
        else if (action == Focus_Return) {
            Slf_MENU_RETURN();
            return;
        }
        else if (action == Focus_OnEnter) {
            if (strcmp(focus_item->title, "Yes") == 0)
                sys_power_lock = 1;
            else
                sys_power_lock = 0;
            Slf_MENU_RETURN();
            return;
        }
    }
    else if (strcmp(menu->title, "Auto Lock") == 0) {
        if (menu->number_value == 0xAF8) {  // MENU選單 -> Auto Lock 功能描述頁面
            if (action == Focus_Return) {
                Slf_MENU_RETURN();
                return;
            }
            else if (action == Focus_OnEnter) {
                if (strcmp(focus_item->title, "Confirm") == 0) {
                    EnterNextMenu(create_fewOptions_menu(focus_item->parent->title, focus_item->parent->title_id, 4));
                    menu->number_value = 0xAF9;
                    RefreshNewFocusIndex(sys_auto_lock + 1);  // sys_auto_lock  {0: 30s}, {1: 60s}, {2: 120s}, {3: Off}
                }
                return;
            }
        }
        else if (menu->number_value == 0xAF9) {  // MENU選單 -> Auto Lock "選擇秒數" or "關閉功能"
            if (action == Focus_Previous)
                execute_default = true;
            else if (action == Focus_Next)
                execute_default = true;
            else if (action == Focus_Return) {
                Slf_MENU_RETURN();
                return;
            }
            else if (action == Focus_OnEnter) {
                if (focus_item->type == FEW_OPTIONS) {
                    sys_auto_lock = focus_item->title_id - 1;
                    Slf_MENU_RETURN();  // 回上一層 (1/2)次
                    Slf_MENU_RETURN();  // 回上一層 (2/2)次
                }
                return;
            }
        }
        else if (menu->number_value == 0xBF0) {  // 自動上鎖 倒數計時畫面
            if (strcmp(focus_item->title, "Confirm") == 0) {
                // 告訴SG20取消上鎖 回到Riding Page
            }
            return;
        }
    }
    else if (strcmp(menu->title, "Enter Code") == 0) {
        if (focus_item->type == PINCODE_OPTIONS) {
            if (action == Focus_Previous)
                execute_numbers = true;
            else if (action == Focus_Next)
                execute_numbers = true;
            else if (action == Focus_Return) {
                if (focus_item->index > 1) {
                    action          = Focus_Previous;
                    execute_default = true;
                }
            }
            else if (action == Focus_OnEnter) {
                action          = Focus_Next;
                execute_default = true;
            }
        }
        else if (focus_item->type == CONFIRM_OPTION) {
            if (action == Focus_Return) {
                action          = Focus_Previous;
                execute_default = true;
            }
            else if (action == Focus_OnEnter) {                                       // 按下 Confirm  輸出 PIN Code
                uint8_t options_amount   = RefreshMenuIndex(focus_item->parent) - 1;  // 確認有幾個選項
                uint8_t value_box_amount = options_amount - 1;                        // -1 扣除 [Confirm Option]

                uint32_t output_value = get_output_value_from_boxes(focus_item, value_box_amount);

                // 發 Protobuf 給 SG20 確認密碼是否正確
                uint32_t pin_code = output_value;
                printf("pin code: %04d\n", pin_code);

                uint8_t pin_arr[4];
                pin_arr[0] = pin_code / 1000;
                pin_arr[1] = pin_code % 1000 / 100;
                pin_arr[2] = pin_code % 100 / 10;
                pin_arr[3] = pin_code % 10;

                SLF_EVENT_HANDLER(SLF_EVT_SEND_ELOCK_ENTERED_PASSWORD_TO_SG, (void *)pin_arr);
                return_delay_cnt = 41;  // 41 = 0.7s,
                return;
            }
        }
    }
#pragma endregion

#pragma region Screen_layout
    else if (strcmp(menu->title, "Add screen") == 0) {
        if (action == Focus_Previous)
            execute_default = true;
        else if (action == Focus_Next)
            execute_default = true;
        else if (action == Focus_Return) {
            ReturnPreviousMenu();
            refresh_Menu_DataScreen(menu);  // Data Screen 有新增或減少需要重新建立menu結構
            RefreshNewFocusIndex(focus_idx);
            return;
        }
        else if (action == Focus_OnEnter) {
            if (strcmp(focus_item->title, "Return") == 0) {
                ReturnPreviousMenu();
                refresh_Menu_DataScreen(menu);  // Data Screen 有新增或減少需要重新建立menu結構
                RefreshNewFocusIndex(focus_idx);
                return;
            }
            else if (strcmp(focus_item->title, "Screen ") == 0) {
                uint8_t index      = focus_item->title_id - 1;
                uint8_t enable_num = 0;

                // 先確認目前有幾個 datascreen是 enable 狀態
                for (int i = 0; i < DATA_SCREENS_NUM_MAX; i++)
                    if (data_screens[i].enable == true) enable_num++;

                // 確認至少還有一個 enable 否則不給關
                if (enable_num > 1)
                    data_screens[index].enable = (data_screens[index].enable == false) ? true : false;
                else if (enable_num == 1)
                    data_screens[index].enable = true;

                RefreshNewFocusIndex(focus_idx);
                return;
            }
        }
    }
    else if (strcmp(menu->title, "Edit screen") == 0) {
        if (action == Focus_Previous)
            execute_default = true;
        else if (action == Focus_Next)
            execute_default = true;
        else if (action == Focus_Return) {
            Slf_MENU_RETURN();
            return;
        }
        else if (action == Focus_OnEnter) {
            if (strcmp(focus_item->title, "Return") == 0) {
                Slf_MENU_RETURN();
                return;
            }
            else if (strcmp(focus_item->title, "Display") == 0) {
                uint8_t s_idx       = focus_item->parent->title_id - 1;
                uint8_t visible_num = 0;

                // 先確認目前有幾個 enable 的 datascreen 裡面有幾個 visible 狀態
                for (int i = 0; i < DATA_SCREENS_NUM_MAX; i++)
                    if (data_screens[i].enable == true && data_screens[i].visible == true) visible_num++;

                // 確認至少還有一個 visible 否則不給關
                if (visible_num > 1)
                    data_screens[s_idx].visible = (data_screens[s_idx].visible == false) ? true : false;
                else if (visible_num == 1)
                    data_screens[s_idx].visible = true;

                RefreshNewFocusIndex(focus_idx);
                return;
            }
            else if (strcmp(focus_item->title, "Style") == 0) {
                uint8_t index = focus_item->parent->title_id - 1;

                data_screens[index].field_num = data_screens[index].field_num % FIELD_NUM_LIMIT;
                data_screens[index].field_num++;

                // 只要任一個 field設定成 前or後 TPMS 就強制設置成 2 Field TPMS
                if (data_screens[index].field_data[0] == FieldData_Strings[FD_FRONT_TPMS] || data_screens[index].field_data[0] == FieldData_Strings[FD_REAR_TPMS]) {
                    data_screens[index].field_num = 2;
                }
                if (data_screens[index].field_data[1] == FieldData_Strings[FD_FRONT_TPMS] || data_screens[index].field_data[1] == FieldData_Strings[FD_REAR_TPMS]) {
                    data_screens[index].field_num = 2;
                }

                // 只要任一個 field設定成 Navigation 就強制設置成 1 Field
                if (data_screens[index].field_data[0] == FieldData_Strings[FD_NAVIGATION]) {
                    data_screens[index].field_num = 1;
                }

                // 因為 field 數量改變了 先回上一層
                Slf_MENU_RETURN();

                // 用修改後的 data_screens 重新進入 Edit Screen 並將索引框在 Style 選項
                EnterNextMenu(create_edit_screen_menu(index + 1, data_screens[index]));
                RefreshNewFocusIndex(3);
                return;
            }
            else if (strcmp(focus_item->title, "Field ") == 0) {
                uint8_t s_idx = focus_item->parent->title_id - 1;  // sceen index
                uint8_t f_idx = focus_item->title_id - 1;          // field index

                // 取得目前 Field Data 的種類索引 fd_idx
                const char *fieldName = data_screens[s_idx].field_data[f_idx];
                uint8_t     fd_idx    = getFieldIndex(fieldName);  // field data index

                EnterNextMenu(create_mostOptions_menu(focus_item->title, focus_item->title_id, fd_idx));
                RefreshNewFocusIndex(1);
                return;
            }
        }
    }
    else if (strcmp(menu->title, "Field ") == 0) {
        if (focus_item->type == MOST_OPTIONS) {
            if (action == Focus_Previous) {
                // Field Data 切換到上一個種類
                if (focus_item->parent->number_value > 0) {
                    focus_item->parent->number_value--;

                    // 暫時跳過的 Field 類型
                    if (focus_item->parent->number_value == FD_MAX_POWER) focus_item->parent->number_value--;
                    if (focus_item->parent->number_value == FD_HEART_RATE) focus_item->parent->number_value--;
                    if (focus_item->parent->number_value == FD_BATTERY_SUB) focus_item->parent->number_value--;
                    if (focus_item->parent->number_value == FD_BATTERY_MAIN) focus_item->parent->number_value--;
                    if (focus_item->parent->number_value == FD_AVG_POWER) focus_item->parent->number_value--;
                    if (focus_item->parent->number_value == FD_POWER) focus_item->parent->number_value--;
                    if (focus_item->parent->number_value == FD_PHONE_BATTERY) focus_item->parent->number_value--;
                    if (focus_item->parent->number_value == FD_ELEVATION) focus_item->parent->number_value--;
                    if (focus_item->parent->number_value == FD_CALORIES) focus_item->parent->number_value--;
                }
                else {
                    // focus_item->parent->number_value = FD_TOTAL_NUM - 1;  // cycle
                }

                RefreshNewFocusIndex(focus_idx);
                return;
            }
            else if (action == Focus_Next) {
                // Field Data 切換到下一個種類
                if (focus_item->parent->number_value < (FD_TOTAL_NUM - 1)) {
                    focus_item->parent->number_value++;

                    // 暫時跳過的 Field 類型
                    if (focus_item->parent->number_value == FD_CALORIES) focus_item->parent->number_value++;
                    if (focus_item->parent->number_value == FD_ELEVATION) focus_item->parent->number_value++;
                    if (focus_item->parent->number_value == FD_PHONE_BATTERY) focus_item->parent->number_value++;
                    if (focus_item->parent->number_value == FD_POWER) focus_item->parent->number_value++;
                    if (focus_item->parent->number_value == FD_AVG_POWER) focus_item->parent->number_value++;
                    if (focus_item->parent->number_value == FD_BATTERY_MAIN) focus_item->parent->number_value++;
                    if (focus_item->parent->number_value == FD_BATTERY_SUB) focus_item->parent->number_value++;
                    if (focus_item->parent->number_value == FD_HEART_RATE) focus_item->parent->number_value++;
                    if (focus_item->parent->number_value == FD_MAX_POWER) focus_item->parent->number_value++;
                }
                else {
                    // focus_item->parent->number_value = 0;  // cycle
                }

                RefreshNewFocusIndex(focus_idx);
                return;
            }
            else if (action == Focus_Return) {
                Slf_MENU_RETURN();
                return;
            }
            else if (action == Focus_OnEnter) {
                action          = Focus_Next;
                execute_default = true;
            }
        }
        else if (focus_item->type == CONFIRM_OPTION) {
            if (action == Focus_Return) {
                action          = Focus_Previous;
                execute_default = true;
            }
            else if (action == Focus_OnEnter) {
                uint8_t s_idx = focus_item->parent->retMenu->title_id - 1;  // sceen index
                uint8_t f_idx = focus_item->parent->title_id - 1;           // field index

                uint8_t fd_idx = focus_item->parent->number_value;

                data_screens[s_idx].field_data[f_idx] = FieldData_Strings[fd_idx];

                // 當其中一個不是 TPMS 另外一個也要自動切換成一般 Field
                if (data_screens[s_idx].field_data[f_idx] != FieldData_Strings[FD_FRONT_TPMS] || data_screens[s_idx].field_data[f_idx] != FieldData_Strings[FD_REAR_TPMS]) {
                    if (data_screens[s_idx].field_data[0] == FieldData_Strings[FD_FRONT_TPMS] || data_screens[s_idx].field_data[0] == FieldData_Strings[FD_REAR_TPMS]) {
                        data_screens[s_idx].field_data[0] = FieldData_Strings[fd_idx];
                    }
                    if (data_screens[s_idx].field_data[1] == FieldData_Strings[FD_FRONT_TPMS] || data_screens[s_idx].field_data[1] == FieldData_Strings[FD_REAR_TPMS]) {
                        data_screens[s_idx].field_data[1] = FieldData_Strings[fd_idx];
                    }
                    if (data_screens[s_idx].field_data[2] == FieldData_Strings[FD_FRONT_TPMS] || data_screens[s_idx].field_data[0] == FieldData_Strings[FD_REAR_TPMS]) {
                        data_screens[s_idx].field_data[2] = FieldData_Strings[fd_idx];
                    }
                    if (data_screens[s_idx].field_data[3] == FieldData_Strings[FD_FRONT_TPMS] || data_screens[s_idx].field_data[1] == FieldData_Strings[FD_REAR_TPMS]) {
                        data_screens[s_idx].field_data[3] = FieldData_Strings[fd_idx];
                    }
                }

                // 只要任一個 field設定成 前or後 TPMS 就強制設置成 2 Field TPMS
                if (fd_idx == FD_FRONT_TPMS || fd_idx == FD_REAR_TPMS) {
                    data_screens[s_idx].field_num     = 2;
                    data_screens[s_idx].field_data[0] = FieldData_Strings[FD_FRONT_TPMS];
                    data_screens[s_idx].field_data[1] = FieldData_Strings[FD_REAR_TPMS];

                    data_screens[s_idx].field_data[2] = FieldData_Strings[FD_SPEED];
                    data_screens[s_idx].field_data[3] = FieldData_Strings[FD_SPEED];

                    MenuItem *new_retMenu = create_edit_screen_menu(s_idx + 1, data_screens[s_idx]);

                    new_retMenu->retIndex = menu->retMenu->retIndex;
                    if (new_retMenu->retIndex > 5) {
                        new_retMenu->retIndex = 5;
                    }
                    new_retMenu->retMenu = menu->retMenu->retMenu;

                    free(menu->retMenu);
                    menu->retMenu = new_retMenu;
                }

                // 只要任一個 field設定成 Navigation 就強制設置成 1 Field
                if (fd_idx == FD_NAVIGATION) {
                    data_screens[s_idx].field_num     = 1;
                    data_screens[s_idx].field_data[0] = FieldData_Strings[FD_NAVIGATION];

                    data_screens[s_idx].field_data[1] = FieldData_Strings[FD_SPEED];
                    data_screens[s_idx].field_data[2] = FieldData_Strings[FD_SPEED];
                    data_screens[s_idx].field_data[3] = FieldData_Strings[FD_SPEED];

                    MenuItem *new_retMenu = create_edit_screen_menu(s_idx + 1, data_screens[s_idx]);

                    new_retMenu->retIndex = menu->retMenu->retIndex;
                    // Field 數強制設1後,上一頁card 數量固定變4, 避免重刷上一頁後focus到不存在的card index (Ex: 5,6,7) 強制 focus inedex => 4
                    if (new_retMenu->retIndex > 4) {
                        new_retMenu->retIndex = 4;
                    }
                    new_retMenu->retMenu = menu->retMenu->retMenu;

                    free(menu->retMenu);
                    menu->retMenu = new_retMenu;
                }

                Slf_MENU_RETURN();
                return;
            }
        }
    }
    else if (strcmp(menu->title, "Restore default ") == 0) {
        if (action == Focus_Previous)
            execute_default = true;
        else if (action == Focus_Next)
            execute_default = true;
        else if (action == Focus_Return) {
            Slf_MENU_RETURN();
            return;
        }
        else if (action == Focus_OnEnter) {
            if (strcmp(focus_item->title, "Yes") == 0) {
                Default_DataScreens();
            }
            ReturnPreviousMenu();
            refresh_Menu_DataScreen(menu);                                     // Data Screen 有新增或減少需要重新建立menu結構
            RefreshMenuIndex(menu);                                            // 重整 Menu Index
            focus_idx = get_MenuItemByTitle(menu, "Restore default ")->index;  // 取得選項 Menu 結構改變後新的index
            RefreshNewFocusIndex(focus_idx);
            return;
        }
    }
#pragma endregion

#pragma region Accessories
    else if (menu->number_value == 0x4CDE1) {    // 0x4CDE1 選擇 Aegis Model
        if (focus_item->type == MOST_OPTIONS) {  // MOST_OPTIONS 上下選擇
            if (action == Focus_Previous) {
                if (options_select_index > 0) {
                    options_select_index--;
                    RefreshNewFocusIndex(focus_idx);
                    printf("up\n");
                    return;
                }
            }
            else if (action == Focus_Next) {
                if (options_select_index < (AEGIS_MODEL_NUM - 1)) {
                    options_select_index++;
                    RefreshNewFocusIndex(focus_idx);
                    printf("down\n");
                    return;
                }
            }
            else if (action == Focus_OnEnter) {  //  確認按鈕 -> focus
                action          = Focus_Next;
                execute_default = true;
            }
            else if (action == Focus_Return) {  // 回MENU上一層
                Slf_MENU_RETURN();
                options_select_index = TIRE_CHECKER;
                RefreshNewFocusIndex(1);
                return;
            }
        }
        else if (focus_item->type == CONFIRM_OPTION) {
            if (action == Focus_Return) {
                action          = Focus_Previous;  // 回 MOST_OPTIONS 上下選擇
                execute_default = true;
            }
            else if (action == Focus_OnEnter) {    //  按下確認
                if (strcmp(aegis_model_List[options_select_index], "Aegis Tire Checker") == 0) {
                    EnterNextMenu(create_fewOptions_menu((char *)aegis_model_List[options_select_index], focus_item->title_id, 2));
                    menu->number_value = 0x4CA3;   // 0x4CA3 選擇Tire Checker 位置
                    RefreshNewFocusIndex(1);
                    printf("Select Aegis Tire Checker \n");
                    return;
                }
            }
        }
    }
    else if (menu->number_value == 0x4CDE2) {    // 0x4CDE2 選擇 RideControl Model
        if (focus_item->type == MOST_OPTIONS) {  // MOST_OPTIONS 上下選擇
            if (action == Focus_Previous) {
                if (options_select_index > 0) {
                    options_select_index--;
                    RefreshNewFocusIndex(focus_idx);
                    printf("up\n");
                    return;
                }
            }
            else if (action == Focus_Next) {
                if (options_select_index < (RIDECONTROL_MODEL_NUM - 1)) {
                    options_select_index++;
                    RefreshNewFocusIndex(focus_idx);
                    printf("down\n");
                    return;
                }
            }
            else if (action == Focus_OnEnter) {  //  確認按鈕 -> focus
                action          = Focus_Next;
                execute_default = true;
            }
            else if (action == Focus_Return) {  // 回MENU上一層
                Slf_MENU_RETURN();
                options_select_index = REMOTE_AIR;
                RefreshNewFocusIndex(1);
                return;
            }
        }
        else if (focus_item->type == CONFIRM_OPTION) {
            if (action == Focus_Return) {
                action          = Focus_Previous;  // 回 MOST_OPTIONS 上下選擇
                execute_default = true;
            }
            else if (action == Focus_OnEnter) {    //  按下確認
                if (strcmp(ridecontrol_model_List[options_select_index], "RideControl Ergo 5") == 0) {
                    EnterNextMenu(create_fewOptions_menu((char *)ridecontrol_model_List[options_select_index], focus_item->title_id, 2));
                    menu->number_value = 0x4CA2;   // 0x4CA2 選擇Remote Air 角色
                    RefreshNewFocusIndex(1);
                    printf("Select RideControl Ergo 5 \n");
                    return;
                }
            }
        }
    }

    else if (menu->number_value == 0x4CA2) {  // 0x4CA2 選擇Remote Air 角色
        if (action == Focus_Previous)
            execute_default = true;
        else if (action == Focus_Next)
            execute_default = true;
        else if (action == Focus_Return) {
            Slf_MENU_RETURN();
            RefreshNewFocusIndex(1);
            return;
        }
        else if (action == Focus_OnEnter) {
            uint8_t already_paired = 0;

            scan_evt_buffer = SLF_EVT_SCAN_NONE;

            if (strcmp(focus_item->title, "Left") == 0) {
                scan_evt_buffer = SLF_EVT_SCAN_REMOTE_AIR_LEFT;
                printk("Left\n");

                bond_accessory.remote_airs_count   = 1;
                bond_accessory.remote_airs[0].type = RemoteAirType_REMOTE_AIR_TYPE_LEFT;
                SLF_EVENT_HANDLER(SLF_EVT_CHECK_REMOTE_AIR_LEFT_EXIST, (void *)&already_paired);
            }
            else if (strcmp(focus_item->title, "Right") == 0) {
                scan_evt_buffer = SLF_EVT_SCAN_REMOTE_AIR_RIGHT;
                printk("Right\n");

                bond_accessory.remote_airs_count   = 1;
                bond_accessory.remote_airs[0].type = RemoteAirType_REMOTE_AIR_TYPE_RIGHT;
                SLF_EVENT_HANDLER(SLF_EVT_CHECK_REMOTE_AIR_RIGHT_EXIST, (void *)&already_paired);
            }

            if (already_paired) {
                // ------ 提醒 Accessory 已經配對過 ---------------
                EnterNextMenu(create_fewOptions_menu("Add accessories", 0, 2));
                menu->number_value = 0x4CA4;  // 0x4CA4 提示已配對
                RefreshNewFocusIndex(1);
                printf("Already paired hint\n");
            }
            else {
                SLF_EVENT_HANDLER(scan_evt_buffer, NULL);
                EnterNextMenu(create_mostOptionsWithIcon_menu("Add accessories", focus_item->title_id));
                menu->number_value = 0x4CAF;  // 0x4CAF 掃描中 Scanning...
                RefreshNewFocusIndex(2);
            }
            return;
        }
    }

    else if (menu->number_value == 0x4CA3) {  // 0x4CA3 選擇Tire Checker 位置
        if (action == Focus_Previous)
            execute_default = true;
        else if (action == Focus_Next)
            execute_default = true;
        else if (action == Focus_Return) {
            Slf_MENU_RETURN();
            RefreshNewFocusIndex(1);
            return;
        }
        else if (action == Focus_OnEnter) {
            scan_evt_buffer = SLF_EVT_SCAN_NONE;

            if (strcmp(focus_item->title, "Front") == 0) {
                scan_evt_buffer = SLF_EVT_SCAN_TPMS_FRONT;
                printk("Front\n");
                bond_accessory.has_giant_tpms       = true;
                bond_accessory.giant_tpms.has_front = true;
            }
            else if (strcmp(focus_item->title, "Rear") == 0) {
                scan_evt_buffer = SLF_EVT_SCAN_TPMS_REAR;
                printk("Rear\n");
                bond_accessory.has_giant_tpms      = true;
                bond_accessory.giant_tpms.has_rear = true;
            }

            uint8_t already_paired = 1;

            // TBD 確認該 TPMS Role 已經配對?

            if (already_paired) {
                // ------ 提醒 Accessory 已經配對過 ---------------
                EnterNextMenu(create_fewOptions_menu("Add accessories", 0, 2));
                menu->number_value = 0x4CA4;  // 0x4CA4 提示已配對
                RefreshNewFocusIndex(1);
                printf("Already paired hint\n");
            }
            else {
                SLF_EVENT_HANDLER(scan_evt_buffer, NULL);

                EnterNextMenu(create_mostOptionsWithIcon_menu("Add accessories", focus_item->title_id));
                menu->number_value = 0x4CAF;  // 0x4CAF 掃描中 Scanning...
                RefreshNewFocusIndex(2);
            }
            return;
        }
    }

    else if (strcmp(menu->title, "Add accessories") == 0) {
        if (menu->number_value == 0x4CA1) {          // 0x4CA1 選擇Scan類型

            if (focus_item->type == MOST_OPTIONS) {  // MOST_OPTIONS 上下選擇
                if (action == Focus_Previous) {
                    if (options_select_index > 0) {
                        options_select_index--;

                        RefreshNewFocusIndex(focus_idx);
                        printf("up\n");
                        return;
                    }
                }
                else if (action == Focus_Next) {
                    if (options_select_index < (ACCESSORY_TYPE_NUM - 1)) {
                        options_select_index++;

                        RefreshNewFocusIndex(focus_idx);
                        printf("down\n");
                        return;
                    }
                }
                else if (action == Focus_OnEnter) {  //  確認按鈕 -> focus
                    action          = Focus_Next;
                    execute_default = true;
                }
                else if (action == Focus_Return) {  // 回MENU上一層
                    Slf_MENU_RETURN();
                    return;
                }
            }
            else if (focus_item->type == CONFIRM_OPTION) {
                if (action == Focus_Return) {
                    action          = Focus_Previous;  // 回 MOST_OPTIONS 上下選擇
                    execute_default = true;
                }
                else if (action == Focus_OnEnter) {    //  按下確認

                    if (strcmp(Acc_type_List[options_select_index], Acc_type_List[TIRE_CHECKER]) == 0) {
                        EnterNextMenu(create_mostOptions_menu((char *)Acc_type_List[options_select_index], focus_item->title_id, 0));
                        menu->number_value   = 0x4CDE1;  // 0x4CDE1 選擇 Aegis Model
                        options_select_index = 0;
                        RefreshNewFocusIndex(1);
                        printf("Select Aegis \n");
                        return;
                    }
                    else if (strcmp(Acc_type_List[options_select_index], Acc_type_List[REMOTE_AIR]) == 0) {
                        EnterNextMenu(create_mostOptions_menu((char *)Acc_type_List[options_select_index], focus_item->title_id, 0));
                        menu->number_value   = 0x4CDE2;  // 0x4CDE2 選擇 RideControl Model
                        options_select_index = 0;
                        RefreshNewFocusIndex(1);
                        printf("Select RideControl \n");
                        return;
                    }
                }
            }
        }

        else if (menu->number_value == 0x4CA4) {  // 0x4CA4 提示已配對
            if (action == Focus_Previous)
                execute_default = true;
            else if (action == Focus_Next)
                execute_default = true;
            else if (action == Focus_Return) {
                Slf_MENU_RETURN();
                RefreshNewFocusIndex(1);
                return;
            }
            else if (action == Focus_OnEnter) {
                if (strcmp(focus_item->title, "Yes") == 0) {
                    SLF_EVENT_HANDLER(scan_evt_buffer, NULL);

                    printf("Yes\n");
                    EnterNextMenu(create_mostOptionsWithIcon_menu("Add accessories", focus_item->title_id));
                    menu->number_value = 0x4CAF;  // 0x4CAF 掃描中 Scanning...
                    RefreshNewFocusIndex(2);
                    return;
                }

                if (strcmp(focus_item->title, "No") == 0) {
                    printf("No\n");
                    Slf_MENU_RETURN();
                    RefreshNewFocusIndex(1);
                    return;
                }
            }
        }

        else if (menu->number_value == 0x4CAF) {  // 0x4CAF 掃描中 Scanning...

            if (action == Focus_Return) {
                SLF_EVENT_HANDLER(SLF_EVT_STOP_SCAN_REMOTE_AIR, NULL);
                while (menu->number_value != 0x4CA1) {
                    Slf_MENU_RETURN();
                }
                RefreshNewFocusIndex(1);
                return;
            }
            else if (action == Focus_OnEnter) {
                if (strcmp(focus_item->title, "Return") == 0) {
                    SLF_EVENT_HANDLER(SLF_EVT_STOP_SCAN_REMOTE_AIR, NULL);
                    while (menu->number_value != 0x4CA1) {
                        Slf_MENU_RETURN();
                    }
                    RefreshNewFocusIndex(1);
                    return;
                }
            }
        }

        else if (menu->number_value == 0x404FD) {  // 0x404FD Not Found 掃描 Timeout

            if (action == Focus_Return) {
                if (strcmp(focus_item->title, "Confirm") == 0) {
                    action          = Focus_Previous;
                    execute_default = true;
                }
            }
            else if (action == Focus_OnEnter) {
                if (strcmp(focus_item->title, "Confirm") == 0) {
                    SLF_EVENT_HANDLER(SLF_EVT_STOP_SCAN_REMOTE_AIR, NULL);
                    while (menu->number_value != 0x4CA1) {
                        Slf_MENU_RETURN();
                    }
                    RefreshNewFocusIndex(1);
                    return;
                }

                action          = Focus_Next;
                execute_default = true;
            }
        }

        else if (menu->number_value == 0x200FD) {  // 0x200FD Device Found 顯示裝置列表
            if (focus_item->type == MOST_OPTIONS_WITH_ICON) {
                if (action == Focus_Previous) {
                    if (scan_result.devices_count == 1) return;

                    if (options_select_index == 0) {
                        options_select_index = scan_result.devices_count - 1;
                    }
                    else if (options_select_index > 0) {
                        options_select_index--;
                    }
                    RefreshNewFocusIndex(focus_idx);
                    printf("up\n");
                    return;
                }
                else if (action == Focus_Next) {
                    if (scan_result.devices_count == 1) return;

                    if (options_select_index == (scan_result.devices_count - 1)) {
                        options_select_index = 0;
                    }
                    else if (options_select_index < (scan_result.devices_count - 1)) {
                        options_select_index++;
                    }
                    RefreshNewFocusIndex(focus_idx);
                    printf("down\n");
                    return;
                }
                else if (action == Focus_OnEnter) {
                    action          = Focus_Next;
                    execute_default = true;
                }
                else if (action == Focus_Return) {
                    SLF_EVENT_HANDLER(SLF_EVT_STOP_SCAN_REMOTE_AIR, NULL);
                    while (menu->number_value != 0x4CA1) {
                        Slf_MENU_RETURN();
                    }
                    RefreshNewFocusIndex(1);
                    return;
                }
            }
            else if (focus_item->type == CONFIRM_OPTION) {
                if (action == Focus_Return) {
                    action          = Focus_Previous;
                    execute_default = true;
                }
                else if (action == Focus_OnEnter) {
                    // -------------- TBD Send protobuf packet to SG for pairing & bonding ----------------------------
                    printf("Select accessory to pair!!\n");

                    if (bond_accessory.remote_airs_count == 1) {
                        bond_accessory.remote_airs[0].has_info = true;

                        bond_accessory.remote_airs[0].info.has_ble_name = scan_result.devices[options_select_index].has_name;
                        strcpy(bond_accessory.remote_airs[0].info.ble_name, scan_result.devices[options_select_index].name);

                        bond_accessory.remote_airs[0].info.has_mac_id = scan_result.devices[options_select_index].has_mac_id;
                        strcpy(bond_accessory.remote_airs[0].info.mac_id, scan_result.devices[options_select_index].mac_id);

                        bond_accessory.remote_airs[0].info.has_protocol = true;
                        bond_accessory.remote_airs[0].info.protocol     = scan_result.devices[options_select_index].protocol;

                        bond_accessory.remote_airs[0].info.has_bond = true;
                        bond_accessory.remote_airs[0].info.bond     = true;

                        SLF_EVENT_HANDLER(SLF_EVT_BOND_SCAN_REMOTE_AIR, (void *)&bond_accessory);
                    }

                    else if (bond_accessory.has_giant_tpms) {
                        if (bond_accessory.giant_tpms.has_front) {
                            bond_accessory.giant_tpms.front.has_info = true;

                            bond_accessory.giant_tpms.front.info.has_ble_name = scan_result.devices[options_select_index].has_name;
                            strcpy(bond_accessory.giant_tpms.front.info.ble_name, scan_result.devices[options_select_index].name);

                            bond_accessory.giant_tpms.front.info.has_mac_id = scan_result.devices[options_select_index].has_mac_id;
                            strcpy(bond_accessory.giant_tpms.front.info.mac_id, scan_result.devices[options_select_index].mac_id);

                            bond_accessory.giant_tpms.front.info.has_protocol = true;
                            bond_accessory.giant_tpms.front.info.protocol     = scan_result.devices[options_select_index].protocol;

                            bond_accessory.giant_tpms.front.info.has_bond = true;
                            bond_accessory.giant_tpms.front.info.bond     = true;

                            // SLF_EVENT_HANDLER(SLF_EVT_BOND_SCAN_ACCESSORY, (void*)&bond_accessory);
                        }
                        else if (bond_accessory.giant_tpms.has_rear) {
                            bond_accessory.giant_tpms.rear.has_info = true;

                            bond_accessory.giant_tpms.rear.info.has_ble_name = scan_result.devices[options_select_index].has_name;
                            strcpy(bond_accessory.giant_tpms.rear.info.ble_name, scan_result.devices[options_select_index].name);

                            bond_accessory.giant_tpms.rear.info.has_mac_id = scan_result.devices[options_select_index].has_mac_id;
                            strcpy(bond_accessory.giant_tpms.rear.info.mac_id, scan_result.devices[options_select_index].mac_id);

                            bond_accessory.giant_tpms.rear.info.has_protocol = true;
                            bond_accessory.giant_tpms.rear.info.protocol     = scan_result.devices[options_select_index].protocol;

                            bond_accessory.giant_tpms.rear.info.has_bond = true;
                            bond_accessory.giant_tpms.rear.info.bond     = true;

                            // SLF_EVENT_HANDLER(SLF_EVT_BOND_SCAN_ACCESSORY, (void*)&bond_accessory);
                        }
                    }

                    return_delay_cnt = 295;  // 295 = 5.0 sec
                    return;
                }
            }
        }
    }
    else if (strcmp(menu->title, "Front Tire Checker") == 0 || strcmp(menu->title, "Rear Tire Checker") == 0) {
        if (action == Focus_Previous)
            execute_default = true;
        else if (action == Focus_Next)
            execute_default = true;
        else if (action == Focus_Return) {
            Slf_MENU_RETURN();
            return;
        }
        else if (action == Focus_OnEnter) {
            if (strcmp(focus_item->title, "Return") == 0) {
                Slf_MENU_RETURN();
                return;
            }
            else if (strcmp(focus_item->title, "Forget this device") == 0) {
                EnterNextMenu(create_fewOptions_menu(menu->title, 0, 2));
                menu->number_value = 0xFD;  // 0xFD = Forget Device [Yes/No] 頁面
                RefreshNewFocusIndex(1);
                return;
            }
            // Forget Device [Yes/No] 頁面  按下Yes
            else if (menu->number_value == 0xFD && strcmp(focus_item->title, "Yes") == 0) {
                if (strncmp(menu->title, "Front", 5) == 0) {
                    SLF_EVENT_HANDLER(SLF_EVT_FORGET_GIANT_TPMS_FRONT, NULL);
                    return_delay_cnt = 41;  // 41 = 0.7s,
                }
                else if (strncmp(menu->title, "Rear", 4) == 0) {
                    SLF_EVENT_HANDLER(SLF_EVT_FORGET_GIANT_TPMS_REAR, NULL);
                    return_delay_cnt = 41;  // 41 = 0.7s,
                }
                return;
            }
            else if (menu->number_value == 0xFD && strcmp(focus_item->title, "No") == 0) {  // Forget Device [Yes/No] 頁面  按下No
                Slf_MENU_RETURN();
                return;
            }
            else if (strcmp(focus_item->title, "Tire pressure upper limit") == 0) {
                uint16_t psi_max = 1300;  // * 0.1 psi

                // 發 callback 去問 psi_max
                Slf_EventType_t evt;
                if (strncmp(menu->title, "Front", 5) == 0)
                    evt = SLF_EVT_GET_GIANT_TPMS_FRONT_UPPER_LIMIT;
                else if (strncmp(menu->title, "Rear", 4) == 0)
                    evt = SLF_EVT_GET_GIANT_TPMS_REAR_UPPER_LIMIT;

                if (slf_event_handler != NULL) slf_event_handler(evt, (void *)&psi_max);

                uint8_t config_unit = get_tpms_unit();                             // 0:公制 1:英制

                if (config_unit == 1) {                                            // 英制
                    EnterNextMenu(create_numOptions_menu(focus_item->title, focus_item->title_id, 3, psi_max / 10));
                }
                else if (config_unit == 0) {                                       // 公制
                    uint16_t bar_max = round_div((psi_max * 10000 * 10), 145038);  // 0.1 psi -> 0.01 bar
                    EnterNextMenu(create_numWith2DecimalOptions_menu(focus_item->title, focus_item->title_id, 3, bar_max));
                }
                RefreshNewFocusIndex(1);
                return;
            }
            else if (strcmp(focus_item->title, "Tire pressure lower limit") == 0) {
                uint16_t psi_min = 150;  // * 0.1 psi

                // 發 callback 去問 psi_min
                Slf_EventType_t evt;
                if (strncmp(menu->title, "Front", 5) == 0)
                    evt = SLF_EVT_GET_GIANT_TPMS_FRONT_LOWER_LIMIT;
                else if (strncmp(menu->title, "Rear", 4) == 0)
                    evt = SLF_EVT_GET_GIANT_TPMS_REAR_LOWER_LIMIT;

                if (slf_event_handler != NULL) slf_event_handler(evt, (void *)&psi_min);

                uint8_t config_unit = get_tpms_unit();  // 0:公制 1:英制

                if (config_unit == 1) {
                    EnterNextMenu(create_numOptions_menu(focus_item->title, focus_item->title_id, 3, psi_min / 10));
                }
                else if (config_unit == 0) {
                    uint16_t bar_min = round_div((psi_min * 10000 * 10), 145038);  // 0.1 psi -> 0.01 bar
                    EnterNextMenu(create_numWith2DecimalOptions_menu(focus_item->title, focus_item->title_id, 3, bar_min));
                }

                RefreshNewFocusIndex(1);
                return;
            }
        }
    }
    else if (strcmp(menu->title, "Tire pressure upper limit") == 0) {
        if (focus_item->type == NUMBER_OPTIONS || focus_item->type == NUMBER_WITH_2DECIMAL_OPTIONS) {
            if (action == Focus_Previous)
                execute_numbers = true;
            else if (action == Focus_Next)
                execute_numbers = true;
            else if (action == Focus_Return) {
                if (focus_item->index > 1) {
                    action          = Focus_Previous;
                    execute_default = true;
                }
                else {
                    Slf_MENU_RETURN();
                    return;
                }
            }
            else if (action == Focus_OnEnter) {
                action          = Focus_Next;
                execute_default = true;
            }
        }
        else if (focus_item->type == CONFIRM_OPTION) {
            if (action == Focus_Return) {
                action          = Focus_Previous;
                execute_default = true;
            }
            else if (action == Focus_OnEnter) {
                uint8_t options_amount   = RefreshMenuIndex(focus_item->parent) - 1;  // 確認有幾個選項
                uint8_t value_box_amount = options_amount - 1;                        // -1 扣除 [Confirm Option]

                uint32_t output_value = get_output_value_from_boxes(focus_item, value_box_amount);

                // 發 callback 去問 psi_min
                uint16_t psi_min;

                Slf_EventType_t evt;
                if (strncmp(menu->retMenu->title, "Front", 5) == 0)
                    evt = SLF_EVT_GET_GIANT_TPMS_FRONT_LOWER_LIMIT;
                else if (strncmp(menu->retMenu->title, "Rear", 4) == 0)
                    evt = SLF_EVT_GET_GIANT_TPMS_REAR_LOWER_LIMIT;

                if (slf_event_handler != NULL) slf_event_handler(evt, (void *)&psi_min);

                uint8_t config_unit = get_tpms_unit();  // 0:公制 1:英制

                if (config_unit == 1) {                 // 英制
                    if (output_value > TPMS_UPPER_LIMIT_PSI_MAX)
                        output_value = TPMS_UPPER_LIMIT_PSI_MAX;
                    else if (output_value < TPMS_LOWER_LIMIT_PSI_MIN)
                        output_value = TPMS_LOWER_LIMIT_PSI_MIN;
                }
                else if (config_unit == 0) {  // 公制
                    if (output_value > TPMS_UPPER_LIMIT_BAR_MAX)
                        output_value = TPMS_UPPER_LIMIT_BAR_MAX;
                    else if (output_value < TPMS_LOWER_LIMIT_BAR_MIN)
                        output_value = TPMS_LOWER_LIMIT_BAR_MIN;
                }

                uint16_t psi_max;
                if (config_unit == 1) {                                  // 英制
                    psi_max = output_value * 10;                         // psi -> 0.1 psi
                }
                else if (config_unit == 0) {                             // 公制
                    psi_max = round_div(output_value * 145038, 100000);  // 0.01 bar -> 0.1 psi
                }

                // 防止 psi_max < psi_min
                if (psi_max < psi_min) {
                    uint16_t psi_max_tmp = psi_max;
                    psi_max              = psi_min;
                    psi_min              = psi_max_tmp;
                }
                return_delay_cnt = 29;  // 0.5s

                if (strncmp(menu->retMenu->title, "Front", 5) == 0) {
                    // 發 callback 去設定 psi_max
                    if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_SET_GIANT_TPMS_FRONT_UPPER_LIMIT, (void *)&psi_max);
                    // 發 callback 去設定 psi_min
                    if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_SET_GIANT_TPMS_FRONT_LOWER_LIMIT, (void *)&psi_min);
                    // 發 callback 去設定 前輪 TPMS 上下限
                    if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_SET_GIANT_TPMS_FRONT_TO_SG, NULL);
                }
                else if (strncmp(menu->retMenu->title, "Rear", 4) == 0) {
                    // 發 callback 去設定 psi_max
                    if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_SET_GIANT_TPMS_REAR_UPPER_LIMIT, (void *)&psi_max);
                    // 發 callback 去設定 psi_min
                    if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_SET_GIANT_TPMS_REAR_LOWER_LIMIT, (void *)&psi_min);
                    // 發 callback 去設定 前輪 TPMS 上下限
                    if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_SET_GIANT_TPMS_REAR_TO_SG, NULL);
                }
                return;
            }
        }
    }
    else if (strcmp(menu->title, "Tire pressure lower limit") == 0) {
        if (focus_item->type == NUMBER_OPTIONS || focus_item->type == NUMBER_WITH_2DECIMAL_OPTIONS) {
            if (action == Focus_Previous)
                execute_numbers = true;
            else if (action == Focus_Next)
                execute_numbers = true;
            else if (action == Focus_Return) {
                if (focus_item->index > 1) {
                    action          = Focus_Previous;
                    execute_default = true;
                }
                else {
                    Slf_MENU_RETURN();
                    return;
                }
            }
            else if (action == Focus_OnEnter) {
                action          = Focus_Next;
                execute_default = true;
            }
        }
        else if (focus_item->type == CONFIRM_OPTION) {
            if (action == Focus_Return) {
                action          = Focus_Previous;
                execute_default = true;
            }
            else if (action == Focus_OnEnter) {
                uint8_t options_amount   = RefreshMenuIndex(focus_item->parent) - 1;  // 確認有幾個選項
                uint8_t value_box_amount = options_amount - 1;                        // -1 扣除 [Confirm Option]

                uint32_t output_value = get_output_value_from_boxes(focus_item, value_box_amount);

                // 發 callback 去問 psi_max
                uint16_t psi_max;

                Slf_EventType_t evt;
                if (strncmp(menu->retMenu->title, "Front", 5) == 0)
                    evt = SLF_EVT_GET_GIANT_TPMS_FRONT_UPPER_LIMIT;
                else if (strncmp(menu->retMenu->title, "Rear", 4) == 0)
                    evt = SLF_EVT_GET_GIANT_TPMS_REAR_UPPER_LIMIT;

                if (slf_event_handler != NULL) slf_event_handler(evt, (void *)&psi_max);

                uint8_t config_unit = get_tpms_unit();  // 0:公制 1:英制

                if (config_unit == 1) {                 // 英制
                    if (output_value > TPMS_UPPER_LIMIT_PSI_MAX)
                        output_value = TPMS_UPPER_LIMIT_PSI_MAX;
                    else if (output_value < TPMS_LOWER_LIMIT_PSI_MIN)
                        output_value = TPMS_LOWER_LIMIT_PSI_MIN;
                }
                else if (config_unit == 0) {  // 公制
                    if (output_value > TPMS_UPPER_LIMIT_BAR_MAX)
                        output_value = TPMS_UPPER_LIMIT_BAR_MAX;
                    else if (output_value < TPMS_LOWER_LIMIT_BAR_MIN)
                        output_value = TPMS_LOWER_LIMIT_BAR_MIN;
                }

                uint16_t psi_min;
                if (config_unit == 1) {                                  // 英制
                    psi_min = output_value * 10;                         // psi -> 0.1 psi
                }
                else if (config_unit == 0) {                             // 公制
                    psi_min = round_div(output_value * 145038, 100000);  // 0.01 bar -> 0.1 psi
                }

                // 防止 psi_min > psi_max
                if (psi_min > psi_max) {
                    uint16_t psi_max_tmp = psi_max;
                    psi_max              = psi_min;
                    psi_min              = psi_max_tmp;
                }

                return_delay_cnt = 29;  // 0.5s

                if (strncmp(menu->retMenu->title, "Front", 5) == 0) {
                    // 發 callback 去設定 psi_max
                    if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_SET_GIANT_TPMS_FRONT_UPPER_LIMIT, (void *)&psi_max);
                    // 發 callback 去設定 psi_min
                    if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_SET_GIANT_TPMS_FRONT_LOWER_LIMIT, (void *)&psi_min);
                    // 發 callback 去設定 前輪 TPMS 上下限
                    if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_SET_GIANT_TPMS_FRONT_TO_SG, NULL);
                }
                else if (strncmp(menu->retMenu->title, "Rear", 4) == 0) {
                    // 發 callback 去設定 psi_max
                    if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_SET_GIANT_TPMS_REAR_UPPER_LIMIT, (void *)&psi_max);
                    // 發 callback 去設定 psi_min
                    if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_SET_GIANT_TPMS_REAR_LOWER_LIMIT, (void *)&psi_min);
                    // 發 callback 去設定 前輪 TPMS 上下限
                    if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_SET_GIANT_TPMS_REAR_TO_SG, NULL);
                }
                return;
            }
        }
    }

    else if (strcmp(menu->title, "Left RideControl") == 0 || strcmp(menu->title, "Right RideControl") == 0) {
        if (action == Focus_Previous)
            execute_default = true;
        else if (action == Focus_Next)
            execute_default = true;
        else if (action == Focus_Return) {
            Slf_MENU_RETURN();
            return;
        }
        else if (action == Focus_OnEnter) {
            if (strcmp(focus_item->title, "Return") == 0) {
                Slf_MENU_RETURN();
                return;
            }
            else if (strcmp(focus_item->title, "Forget this device") == 0) {
                EnterNextMenu(create_fewOptions_menu(menu->title, 0, 2));
                menu->number_value = 0xFD;  // 0xFD = Forget Device [Yes/No] 頁面
                RefreshNewFocusIndex(1);
                return;
            }
            // Forget Device [Yes/No] 頁面  按下Yes
            else if (menu->number_value == 0xFD && strcmp(focus_item->title, "Yes") == 0) {
                if (strncmp(menu->title, "Left", 4) == 0) {
                    SLF_EVENT_HANDLER(SLF_EVT_FORGET_REMOTE_AIR_LEFT, NULL);
                    return_delay_cnt = 118;  // 118 = 2.0s,
                }
                else if (strncmp(menu->title, "Right", 5) == 0) {
                    SLF_EVENT_HANDLER(SLF_EVT_FORGET_REMOTE_AIR_RIGHT, NULL);
                    return_delay_cnt = 118;  // 118 = 2.0s,
                }
                return;
            }
            else if (menu->number_value == 0xFD && strcmp(focus_item->title, "No") == 0) {  // Forget Device [Yes/No] 頁面  按下No
                Slf_MENU_RETURN();
                return;
            }
        }
    }

#pragma endregion

#pragma region System
    else if (strcmp(menu->title, "ANT+ Broadcast") == 0) {
        if (action == Focus_Previous)
            execute_default = true;
        else if (action == Focus_Next)
            execute_default = true;
        else if (action == Focus_Return) {
            Slf_MENU_RETURN();
            return;
        }
        else if (action == Focus_OnEnter) {
            uint8_t ant_broadcast = 0;
            if (strcmp(focus_item->title, "Yes") == 0) ant_broadcast = 1;
            if (strcmp(focus_item->title, "No") == 0) ant_broadcast = 0;
            SLF_EVENT_HANDLER(SLF_EVT_SET_ANT_BROADCAST, (void *)&ant_broadcast);
            Slf_MENU_RETURN();
            return;
        }
    }
    else if (strcmp(menu->title, "Language") == 0) {
        if (focus_item->type == MOST_OPTIONS) {
            if (action == Focus_Previous) {
                if (sys_lang > 0) sys_lang--;
                // else              sys_lang = NUM_LANGUAGES - 1;  // cycle
                RefreshNewFocusIndex(focus_idx);
                return;
            }
            else if (action == Focus_Next) {
                if (sys_lang < (NUM_LANGUAGES - 1)) sys_lang++;
                // else                                sys_lang = 0;  // cycle
                RefreshNewFocusIndex(focus_idx);
                return;
            }
            else if (action == Focus_Return) {
                if (strcmp(menu->retMenu->title, "Welcome") == 0) {
                    focus_item->parent->retMenu->refresh = 1;
                    Slf_MENU_RETURN();
                    return;
                }
                sys_lang = focus_item->parent->number_value;  // 語言選單按上一頁 回到修改前的語系
                Slf_MENU_RETURN();
                return;
            }
            else if (action == Focus_OnEnter) {
                action          = Focus_Next;
                execute_default = true;
            }
        }
        else if (focus_item->type == CONFIRM_OPTION) {
            if (action == Focus_Return) {
                action          = Focus_Previous;
                execute_default = true;
            }
            else if (action == Focus_OnEnter) {
                SLF_EVENT_HANDLER(SLF_EVT_SET_SYSTEM_LANGUAGE, NULL);
                if (strcmp(menu->retMenu->title, "Welcome") == 0) {
                    EnterNextMenu(create_fewOptions_menu("Unit", 0, 2));
                    if (sys_unit == 0)
                        RefreshNewFocusIndex(1);  // Metric
                    else if (sys_unit == 1)
                        RefreshNewFocusIndex(2);  // Imperial
                    return;
                }
                Slf_MENU_RETURN();
                return;
            }
        }
    }
    else if (strcmp(menu->title, "Date & Time") == 0) {
        if (action == Focus_Previous)
            execute_default = true;
        else if (action == Focus_Next)
            execute_default = true;
        else if (action == Focus_Return) {
            Slf_MENU_RETURN();
            return;
        }
        else if (action == Focus_OnEnter) {
            if (strcmp(focus_item->title, "Return") == 0) {
                Slf_MENU_RETURN();
                return;
            }
            else if (strcmp(focus_item->title, "Date") == 0) {
                EnterNextMenu(create_year_menu(date_year));
                RefreshNewFocusIndex(2);  // 西元年只給修改後2位數 EX: 2024 只能修改後面的 20[24]

                // ------ 進入Date設定 將設置前的 date_year, date_month, date_day 記起來 ---------
                date_year_chk  = date_year;
                date_month_chk = date_month;
                date_day_chk   = date_day;
                return;
            }
            else if (strcmp(focus_item->title, "Time") == 0) {
                EnterNextMenu(create_time_menu(time_hour, time_minute));
                RefreshNewFocusIndex(1);

                // ------ 進入Time設定 將設置前的 time_hour, time_minute 記起來 -----------------
                time_hour_chk   = time_hour;
                time_minute_chk = time_minute;
                return;
            }
        }
    }
    else if (strcmp(menu->title, "Date") == 0) {
        if (focus_item->type == YEAR_OPTIONS) {
            if (focus_item->title_id == 2) {
                if (action == Focus_Previous) {
                    if (focus_item->number_value < 99) focus_item->number_value++;
                    // else
                    RefreshNewFocusIndex(focus_idx);
                    return;
                }
                else if (action == Focus_Next) {
                    if (focus_item->number_value > 0) focus_item->number_value--;
                    // else
                    RefreshNewFocusIndex(focus_idx);
                    return;
                }
                else if (action == Focus_Return) {
                    Slf_MENU_RETURN();
                    return;
                }
                else if (action == Focus_OnEnter) {
                    action          = Focus_Next;
                    execute_default = true;
                }
            }
        }
        else if (focus_item->type == DATE_OPTIONS) {
            if (focus_item->title_id == 1) {  // 設定 "月"
                if (action == Focus_Previous) {
                    if (focus_item->number_value < MONTH_NUM)
                        focus_item->number_value++;
                    else
                        focus_item->number_value = 1;  // cycle

                    uint8_t year      = 100 * focus_item->parent->retMenu->child->number_value + focus_item->parent->retMenu->child->next->number_value;
                    uint8_t month     = focus_item->number_value;
                    uint8_t day_limit = getDaysInMonth(year, month);

                    // 月份改變後  確認日期是否超出範圍
                    if (focus_item->next->number_value > day_limit) focus_item->next->number_value = day_limit;
                    RefreshNewFocusIndex(focus_idx);
                    return;
                }
                else if (action == Focus_Next) {
                    if (focus_item->number_value > 1)
                        focus_item->number_value--;
                    else
                        focus_item->number_value = MONTH_NUM;  // cycle

                    uint8_t year      = 100 * focus_item->parent->retMenu->child->number_value + focus_item->parent->retMenu->child->next->number_value;
                    uint8_t month     = focus_item->number_value;
                    uint8_t day_limit = getDaysInMonth(year, month);

                    // 月份改變後  確認日期是否超出範圍
                    if (focus_item->next->number_value > day_limit) focus_item->next->number_value = day_limit;
                    RefreshNewFocusIndex(focus_idx);
                    return;
                }
                else if (action == Focus_Return) {  // 回到"年"設定
                    Slf_MENU_RETURN();
                    action          = Focus_Previous;
                    execute_default = true;
                }
                else if (action == Focus_OnEnter) {
                    action          = Focus_Next;
                    execute_default = true;
                }
            }
            else if (focus_item->title_id == 2) {  // 設定 "日"
                if (action == Focus_Previous) {
                    // 確認該月份有幾天
                    uint8_t year  = 100 * focus_item->parent->retMenu->child->number_value + focus_item->parent->retMenu->child->next->number_value;
                    uint8_t month = focus_item->parent->child->number_value;

                    if (focus_item->number_value < getDaysInMonth(year, month))
                        focus_item->number_value++;
                    else
                        focus_item->number_value = 1;  // cycle
                    RefreshNewFocusIndex(focus_idx);
                    return;
                }
                else if (action == Focus_Next) {
                    // 確認該月份有幾天
                    uint8_t year  = 100 * focus_item->parent->retMenu->child->number_value + focus_item->parent->retMenu->child->next->number_value;
                    uint8_t month = focus_item->parent->child->number_value;

                    if (focus_item->number_value > 1)
                        focus_item->number_value--;
                    else
                        focus_item->number_value = getDaysInMonth(year, month);  // cycle
                    RefreshNewFocusIndex(focus_idx);
                    return;
                }
                else if (action == Focus_Return) {  // 回到"月"設定
                    action          = Focus_Previous;
                    execute_default = true;
                }
                else if (action == Focus_OnEnter) {
                    action          = Focus_Next;
                    execute_default = true;
                }
            }
        }
        else if (focus_item->type == CONFIRM_OPTION) {
            if (action == Focus_Return) {
                action          = Focus_Previous;
                execute_default = true;
            }
            else if (action == Focus_OnEnter) {
                if (focus_item->parent->child->type == YEAR_OPTIONS) {
                    uint32_t year = focus_item->parent->child->number_value * 100 + focus_item->parent->child->next->number_value;
                    printf("output Year: %d\n", year);
                    EnterNextMenu(create_date_menu(date_month, date_day));  // 進入設定 "月"-"日"
                    RefreshNewFocusIndex(1);
                    return;
                }
                else if (focus_item->parent->child->type == DATE_OPTIONS) {
                    set_date_year  = 100 * focus_item->parent->retMenu->child->number_value + focus_item->parent->retMenu->child->next->number_value;
                    set_date_month = focus_item->parent->child->number_value;
                    set_date_day   = focus_item->parent->child->next->number_value;

                    set_time_hour   = time_hour;
                    set_time_minute = time_minute;

                    // 確認 date_year, date_month, date_day 任意數值確實已被修改
                    if ((set_date_year != date_year_chk) || (set_date_month != date_month_chk) || (set_date_day != date_day_chk)) {
                        SLF_EVENT_HANDLER(SLF_EVT_SET_UTC_TIME_TO_SG, NULL);
                        printf("output Date: %d-%02d-%02d\n", set_date_year, set_date_month, set_date_day);
                        return_delay_cnt = 41;  // 41 = 0.7s,
                        return;
                    }
                    else {
                        return_delay_cnt = 1;  // No Change
                        return;
                    }
                }
            }
        }
    }
    else if (strcmp(menu->title, "Time") == 0) {
        if (focus_item->type == TIME_OPTIONS) {
            if (focus_item->title_id == 1) {  // 設定"時"

                if (action == Focus_Previous) {
                    if (focus_item->number_value < 23)
                        focus_item->number_value++;
                    else
                        focus_item->number_value = 0;
                    RefreshNewFocusIndex(focus_idx);
                    return;
                }
                else if (action == Focus_Next) {
                    if (focus_item->number_value > 0)
                        focus_item->number_value--;
                    else
                        focus_item->number_value = 23;
                    RefreshNewFocusIndex(focus_idx);
                    return;
                }
                else if (action == Focus_Return) {
                    Slf_MENU_RETURN();
                    return;
                }
                else if (action == Focus_OnEnter) {
                    action          = Focus_Next;
                    execute_default = true;
                }
            }
            else if (focus_item->title_id == 2) {  // 設定"分"

                if (action == Focus_Previous) {
                    if (focus_item->number_value < 59)
                        focus_item->number_value++;
                    else
                        focus_item->number_value = 0;
                    RefreshNewFocusIndex(focus_idx);
                    return;
                }
                else if (action == Focus_Next) {
                    if (focus_item->number_value > 0)
                        focus_item->number_value--;
                    else
                        focus_item->number_value = 59;
                    RefreshNewFocusIndex(focus_idx);
                    return;
                }
                else if (action == Focus_Return) {
                    action          = Focus_Previous;
                    execute_default = true;
                }
                else if (action == Focus_OnEnter) {
                    action          = Focus_Next;
                    execute_default = true;
                }
            }
        }
        else if (focus_item->type == CONFIRM_OPTION) {
            if (action == Focus_Return) {
                action          = Focus_Previous;
                execute_default = true;
            }
            else if (action == Focus_OnEnter) {
                if (focus_item->parent->child->type == TIME_OPTIONS) {
                    set_time_hour   = focus_item->parent->child->number_value;
                    set_time_minute = focus_item->parent->child->next->number_value;

                    set_date_year  = date_year;
                    set_date_month = date_month;
                    set_date_day   = date_day;

                    // 確認 date_year, date_month, date_day 任意數值確實已被修改
                    if ((set_time_hour != time_hour_chk) || (set_time_minute != time_minute_chk)) {
                        SLF_EVENT_HANDLER(SLF_EVT_SET_UTC_TIME_TO_SG, NULL);
                        printf("output Time: %02d:%02d\n", set_time_hour, set_time_minute);
                        return_delay_cnt = 41;  // 41 = 0.7s,
                        return;
                    }
                    else {
                        return_delay_cnt = 1;  // No Change
                        return;
                    }
                }
            }
        }
    }
    else if (strcmp(menu->title, "Unit") == 0) {
        if (action == Focus_Previous)
            execute_default = true;
        else if (action == Focus_Next)
            execute_default = true;
        else if (action == Focus_Return) {
            if (strcmp(menu->retMenu->title, "Language") == 0) {  // 回到 Welcome -> Language
                Slf_MENU_RETURN();
                action          = Focus_Previous;
                execute_default = true;
            }
            else {
                Slf_MENU_RETURN();
                return;
            }
        }
        else if (action == Focus_OnEnter) {
            if (strcmp(focus_item->title, "Metric") == 0) sys_unit = 0;
            if (strcmp(focus_item->title, "Imperial") == 0) sys_unit = 1;
            SLF_EVENT_HANDLER(SLF_EVT_SET_SYSTEM_UNIT, NULL);

            if (strcmp(menu->retMenu->title, "Language") == 0) {  // Welcome -> Language -> Unit
                slf_ui_visible = false;
                Slf_ui_hide();                                    // 隱藏 選單頁面
                // 實作 發送 完成 First Use的 Callback  讓UI 進到  STATE4_RIDING
                if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_MENU_EXIT, NULL);  // 完成 First Use
                return;
            }

            Slf_MENU_RETURN();
            return;
        }
    }
    else if (strcmp(menu->title, "Restore default") == 0) {
        if (action == Focus_Previous)
            execute_default = true;
        else if (action == Focus_Next)
            execute_default = true;
        else if (action == Focus_Return) {
            Slf_MENU_RETURN();
            return;
        }
        else if (action == Focus_OnEnter) {
            if (strcmp(focus_item->title, "Yes") == 0) {
                Restore_Default();
                SLF_EVENT_HANDLER(SLF_EVT_SET_RestoreDefault_TO_SG, NULL);
                ReturnPreviousMenu();
                refresh_Menu_DataScreen(menu);                                    // Data Screen 有新增或減少需要重新建立menu結構
                RefreshMenuIndex(menu);                                           // 重整 Menu Index
                focus_idx = get_MenuItemByTitle(menu, "Restore default")->index;  // 取得選項 Menu 結構改變後新的index
                RefreshNewFocusIndex(focus_idx);
                return;
            }
            Slf_MENU_RETURN();
            return;
        }
    }
#pragma endregion

#pragma region EBike_details
    else if (strcmp(menu->title, "Bike details") == 0) {
        if (action == Focus_Previous)
            execute_default = true;
        else if (action == Focus_Next)
            execute_default = true;
        else if (action == Focus_Return) {
            Slf_MENU_RETURN();
            return;
        }
        else if (action == Focus_OnEnter) {
            if (strcmp(focus_item->title, "Return") == 0) {
                Slf_MENU_RETURN();
                return;
            }
        }
    }
    else if (strcmp(menu->title, "E-Parts") == 0) {
        if (action == Focus_Previous)
            execute_default = true;
        else if (action == Focus_Next)
            execute_default = true;
        else if (action == Focus_Return) {
            Slf_MENU_RETURN();
            return;
        }
        else if (action == Focus_OnEnter) {
            if (strcmp(focus_item->title, "Return") == 0) {
                Slf_MENU_RETURN();
                return;
            }
            else if (strcmp(focus_item->title, "Smart Gateway") == 0) {
                EnterNextMenu(create_smart_gateway_menu());
                RefreshNewFocusIndex(1);
                return;
            }
            else if (strcmp(focus_item->title, "SyncDrive") == 0) {
                EnterNextMenu(create_syncdrive_menu());
                RefreshNewFocusIndex(1);
                return;
            }
            else if (strcmp(focus_item->title, "EnergyPak") == 0) {
                EnterNextMenu(create_energypak_menu());
                RefreshNewFocusIndex(1);
                return;
            }
            else if (strcmp(focus_item->title, "Sub EnergyPak") == 0) {
                EnterNextMenu(create_subenergypak_menu());
                RefreshNewFocusIndex(1);
                return;
            }
            else if (strcmp(focus_item->title, "RideControl") == 0) {
                EnterNextMenu(create_ridecontrol_menu());
                RefreshNewFocusIndex(1);
                return;
            }
            else if (strcmp(focus_item->title, "RideControl 1") == 0) {
                EnterNextMenu(create_ridecontrol_1_menu());
                RefreshNewFocusIndex(1);
                return;
            }
            else if (strcmp(focus_item->title, "RideControl 2") == 0) {
                EnterNextMenu(create_ridecontrol_2_menu());
                RefreshNewFocusIndex(1);
                return;
            }
            else if (strcmp(focus_item->title, "RideDash") == 0) {
                EnterNextMenu(create_ridedash_menu());
                RefreshNewFocusIndex(1);
                return;
            }
            else if (strcmp(focus_item->title, "E-SHIFT") == 0) {
                EnterNextMenu(create_eshifting_info_menu());
                RefreshNewFocusIndex(1);
                return;
            }
            else if (strcmp(focus_item->title, "Rear Radar") == 0) {
                EnterNextMenu(create_radar_info_menu());
                RefreshNewFocusIndex(1);
                return;
            }
            else if (strcmp(focus_item->title, "Rear Light") == 0) {
                EnterNextMenu(create_taillight_info_menu());
                RefreshNewFocusIndex(1);
                return;
            }
        }
    }
    else {
        if (menu->retMenu != NULL) {
            if (strcmp(menu->retMenu->title, "E-Parts") == 0) {  // Smart Gateway、SyncDrive....
                if (action == Focus_Previous)
                    execute_default = true;
                else if (action == Focus_Next)
                    execute_default = true;
                else if (action == Focus_Return) {
                    Slf_MENU_RETURN();
                    return;
                }
                else if (action == Focus_OnEnter) {
                    if (strcmp(focus_item->title, "Return") == 0) {
                        Slf_MENU_RETURN();
                        return;
                    }
                }
            }
        }
    }
#pragma endregion

    if (execute_default) {  // 執行預設行為

        if (action == Focus_Next) {
            if (focus_idx < (options_num - 1))
                focus_idx++;
            else
                focus_idx = 1;
        }
        else if (action == Focus_Previous) {
            if (focus_idx > 1)
                focus_idx--;
            else
                focus_idx = (options_num - 1);
        }

        if (action == Focus_Next || action == Focus_Previous) {  // 選項上下移
            setFocusToMenuItemByIndex(menu, focus_idx);
            focus_item = getMenuItemByIndex(menu, focus_idx);
            if (focus_item) {
                RefreshCardsByMenuItem(menu);
                adjustBodyPosY_by_focus_index_posY(menu, focus_idx);  // 校正卷軸位置
                return;
            }
        }
    }

    if (execute_numbers) {
        if (action == Focus_Next) {
            if (focus_item->number_value > 0)
                focus_item->number_value--;
            else
                focus_item->number_value = 9;  // cycle
            RefreshNewFocusIndex(focus_idx);
            return;
        }
        else if (action == Focus_Previous) {
            if (focus_item->number_value < 9)
                focus_item->number_value++;
            else
                focus_item->number_value = 0;  // cycle
            RefreshNewFocusIndex(focus_idx);
            return;
        }
    }
}

void MenuOptionForceReturn() {
    MenuItem *focus_item = getMenuItemByIndex(menu, focus_idx);
    FocusItem_Action_Process(focus_item, Focus_Return);
}

void MenuOptionFocusNext() {
    MenuItem *focus_item = getMenuItemByIndex(menu, focus_idx);
    FocusItem_Action_Process(focus_item, Focus_Next);
}

void MenuOptionFocusPrevious() {
    MenuItem *focus_item = getMenuItemByIndex(menu, focus_idx);
    FocusItem_Action_Process(focus_item, Focus_Previous);
}

void FocusItem_OnEnter_process(MenuItem *focus_item) {
    FocusItem_Action_Process(focus_item, Focus_OnEnter);
}

// 初次進入MENU,前500ms需不斷刷新,確保protobuf資料已接收並解析完畢
static uint8_t menu_refresh_delay;

void Slf_ui_show() {
    slf_ui_visible = true;

    Slf_Layer_init();

    menu               = create_settings_menu();
    menu_refresh_delay = 0;  // 從Riding進入MENU,前500ms需不斷刷新,確保protobuf資料已接收並解析完畢

    RefreshNewFocusIndex(1);

    printMenu(menu, 0);

    ituWidgetSetVisible(Slf_Background1, true);
    ituWidgetSetVisible(Slf_Layer12, true);
}

uint32_t slf_show_delay_cnt;

uint32_t get_slf_show_delay_cnt() {
    return slf_show_delay_cnt;
}

void set_slf_show_delay_cnt(uint32_t cnt) {
    slf_show_delay_cnt = cnt;
    ituWidgetSetPosition(Slf_Background1, 240, 0);  // 先移到畫面外載入外部圖檔
}

void Slf_ui_show_first_use() {
    slf_ui_visible = true;

    Slf_Layer_init();

    menu          = create_fewOptions_menu("Welcome", 0, 1);
    menu->refresh = 1;

    RefreshNewFocusIndex(1);

    set_slf_show_delay_cnt(20);

    // Slf_Layer12 visible = true 時, 必須清除hide delay，否則可能會顯示異常
    slf_hide_delay_cnt = 0;
}

void Slf_ui_show_enter_code() {
    slf_ui_visible = true;

    Slf_Layer_init();

    menu = create_pinCodeOptions_menu("Enter Code", 0, 4, 0);

    RefreshNewFocusIndex(1);

    set_slf_show_delay_cnt(3);

    // Slf_Layer12 visible = true 時, 必須清除hide delay，否則可能會顯示異常
    slf_hide_delay_cnt = 0;
}

void Slf_ui_show_auto_lock_hint() {
    slf_ui_visible = true;

    Slf_Layer_init();

    menu               = create_fewOptions_menu("Auto Lock", 0, 1);
    menu->number_value = 0xBF0;
    menu->refresh      = 1;

    slf_no_touch_timeout = 30;      // 30 sec Reminder

    if (sys_auto_lock == 0)
        slf_no_touch_timeout = 10;  // 10 sec Reminder

    RefreshNewFocusIndex(1);

    set_slf_show_delay_cnt(20);

    // Slf_Layer12 visible = true 時, 必須清除hide delay，否則可能會顯示異常
    slf_hide_delay_cnt = 0;
}

void Slf_ui_hide() {
    Slf_Layer_init();

    destroyMenuItem(menu);
    destroy_container_icon(Slf_icon128px_Container);
    menu = NULL;

    destroy_all_cards();

    ituWidgetSetVisible(Slf_Background1, false);
    ituWidgetSetVisible(Slf_Layer12, false);

    brightness       = 0xFF;  // 離開選單背光設定
    return_delay_cnt = 0;
}

// =============== Slf hide delay ===========================

static uint8_t Is_Slf_ui_show() {  // 確認 Riding Data畫面顯示中

    Slf_Layer_init();

    return ituWidgetIsVisible(Slf_Layer12);
}

void Slf_ui_hide_with_delay(uint8_t delay) {
    if (delay > 0)
        slf_hide_delay_cnt = delay;
    else {
        Slf_ui_hide();
        slf_hide_delay_cnt = 0;
    }
}

void Slf_hide_delay_process() {
    if (slf_hide_delay_cnt > 0) {
        if (slf_hide_delay_cnt == 1) {
            if (Is_Slf_ui_show()) Slf_ui_hide();
        }
        slf_hide_delay_cnt--;
    }
}
// =============== Slf hide delay ===========================

void Slf_ui_process() {
    if (menu != NULL) {
        if (return_delay_cnt > 0) {
            // 修改在Delay時間到達前就完成
            if (strcmp(menu->title, "E-Shift Adjustments") == 0) {
                if (menu->number_value == 0xEA1) {
                    //========= 確認SG 目前 di_mod 是否為 E-Shift cal Adjust mode (0x14)  or   E-Shift cal Gear mode (0x15) ===========
                    uint8_t is_sg_in_eshift_cal = 0;
                    SLF_EVENT_HANDLER(SLF_EVT_CHECK_SG_IN_ESHIFT_CAL, (void *)&is_sg_in_eshift_cal);
                    //========= 確認SG 目前 di_mod 是否為 E-Shift cal Adjust mode (0x14)  or   E-Shift cal Gear mode (0x15) ===========

                    if (is_sg_in_eshift_cal) {
                        return_delay_cnt = 1;  // 發現SG已經轉換di_mod成 0x14 || 0x15 提前結束轉圈圈
                    }
                }
                if (menu->number_value == 0xEA3) {
                    //========= 確認SG 目前 di_mod 是否為 E-Shift cal Adjust mode (0x14)  or   E-Shift cal Gear mode (0x15) ===========
                    uint8_t is_sg_in_eshift_cal = 0;
                    SLF_EVENT_HANDLER(SLF_EVT_CHECK_SG_IN_ESHIFT_CAL, (void *)&is_sg_in_eshift_cal);
                    //========= 確認SG 目前 di_mod 是否為 E-Shift cal Adjust mode (0x14)  or   E-Shift cal Gear mode (0x15) ===========

                    if (is_sg_in_eshift_cal) {
                        return_delay_cnt = 1;  // 發現SG已經轉換di_mod成 非 0x14 || 0x15 提前結束轉圈圈
                    }
                }
            }

            if (strcmp(menu->title, "Date") == 0) {
                if (strcmp(menu->retMenu->retMenu->title, "Date & Time") == 0) {
                    SLF_EVENT_HANDLER(SLF_EVT_GET_UTC_TIME_FROM_SG, NULL);
                    // 確認 date_year, date_month, date_day 在Delay時間內完成更新
                    if ((date_year == set_date_year) && (date_month == set_date_month) && (date_day == set_date_day)) {
                        return_delay_cnt = 1;
                        printf("Early change!! \n");
                    }
                }
            }
            if (strcmp(menu->title, "Time") == 0) {
                if (strcmp(menu->retMenu->title, "Date & Time") == 0) {
                    SLF_EVENT_HANDLER(SLF_EVT_GET_UTC_TIME_FROM_SG, NULL);
                    // 確認 time_hour, time_minute 在Delay時間內完成更新
                    if ((time_hour == set_time_hour) && (time_minute == set_time_minute)) {
                        return_delay_cnt = 1;
                        printf("Early change!! \n");
                    }
                }
            }

            // Timeout時間到直接動作
            if (return_delay_cnt == 1) {
                if (strcmp(menu->title, "Add accessories") == 0) {
                    if (menu->number_value == 0x200FD) {  // 0x200FD Device Found 顯示裝置列表
                        // SLF_EVENT_HANDLER(SLF_EVT_STOP_SCAN_REMOTE_AIR, NULL);
                        while (menu->number_value != 0x4CA1) {
                            Slf_MENU_RETURN();
                        }
                        Slf_MENU_RETURN();

                        // 重刷 Accessories Group
                        refresh_Menu_Accessories(menu);
                        RefreshNewFocusIndex(focus_idx);
                    }
                }

                if (strcmp(menu->title, "E-Shift Adjustments") == 0) {
                    if (menu->number_value == 0xEA1) {
                        //===== 確認SG 目前 di_mod 是否為 E-Shift cal Adjust mode (0x14)  or   E-Shift cal Gear mode (0x15) ======
                        uint8_t is_sg_in_eshift_cal = 0;
                        SLF_EVENT_HANDLER(SLF_EVT_CHECK_SG_IN_ESHIFT_CAL, (void *)&is_sg_in_eshift_cal);

                        if (is_sg_in_eshift_cal) {  // 確認 SG已經轉換di_mod成 0x14 || 0x15

                            // ------- 進入 E-Shift 校正畫面 0xEA3 -----------
                            EnterNextMenu(create_eshift_adjustment_menu());
                            RefreshNewFocusIndex(1);
                        }
                        else if (!is_sg_in_eshift_cal) {  // 確認是 5秒 Time out
                            // xxxxxxxxxxxxxxxxxxxxxxx 5秒 Time out的話 xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
                            EnterNextMenu(create_fewOptions_menu("E-Shift Adjustments", 0, 1));
                            menu->number_value = 0xEA2;  //  SG校正模式回應5秒Timeout:  5秒內  SG di_mod "沒有" 從 0x0B變成 0x14 | 0x15

                            // ui_status  0x10 => 0x7 (Menu)
                            SLF_EVENT_HANDLER(SLF_EVT_SET_UI_STATUS_MENU, NULL);  // 告訴SG HMI已經進入 ui_status = 0x7 (Menu)
                            RefreshNewFocusIndex(1);
                        }
                    }
                    else if (menu->number_value == 0xEA3) {
                        //===== 確認SG 目前 di_mod 是否為 E-Shift cal Adjust mode (0x14)  or   E-Shift cal Gear mode (0x15) ======
                        uint8_t is_sg_in_eshift_cal = 0;
                        SLF_EVENT_HANDLER(SLF_EVT_CHECK_SG_IN_ESHIFT_CAL, (void *)&is_sg_in_eshift_cal);

                        if (!is_sg_in_eshift_cal) {  // 確認是 5秒 Time out
                            // xxxxxxxxxxxxxxxxxxxxxxx 5秒 Time out的話 xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
                            EnterNextMenu(create_fewOptions_menu("E-Shift Adjustments", 0, 1));
                            menu->number_value = 0xEA2;  //  SG校正模式回應5秒Timeout:  5秒內  SG di_mod "沒有" 從 0x0B變成 0x14 | 0x15

                            // ui_status  0x10 => 0x7 (Menu)
                            SLF_EVENT_HANDLER(SLF_EVT_SET_UI_STATUS_MENU, NULL);  // 告訴SG HMI已經進入 ui_status = 0x7 (Menu)
                            RefreshNewFocusIndex(1);
                        }
                    }
                }

                if (strcmp(menu->title, "Date") == 0) {
                    if (strcmp(menu->retMenu->retMenu->title, "Date & Time") == 0) {
                        // ---------- 回上一層 (1/2)次 -------------------
                        ReturnPreviousMenu();
                        RefreshNewFocusIndex(focus_idx);
                        // ---------- 回上一層 (2/2)次 -------------------
                        ReturnPreviousMenu();
                        RefreshNewFocusIndex(focus_idx);
                    }
                }
                if (strcmp(menu->title, "Time") == 0) {
                    if (strcmp(menu->retMenu->title, "Date & Time") == 0) {
                        // ---------- 回上一層 -------------------
                        ReturnPreviousMenu();
                        RefreshNewFocusIndex(focus_idx);
                    }
                }

                if (strcmp(menu->title, "Tire pressure upper limit") == 0 || strcmp(menu->title, "Tire pressure lower limit") == 0) {
                    if (strcmp(menu->retMenu->title, "Front Tire Checker") == 0) {
                        // ---------- 回上一層 -------------------
                        ReturnPreviousMenu();
                        RefreshNewFocusIndex(focus_idx);
                    }
                }

                if (strcmp(menu->title, "Tire pressure upper limit") == 0 || strcmp(menu->title, "Tire pressure lower limit") == 0) {
                    if (strcmp(menu->retMenu->title, "Rear Tire Checker") == 0) {
                        // ---------- 回上一層 -------------------
                        ReturnPreviousMenu();
                        RefreshNewFocusIndex(focus_idx);
                    }
                }

                if (menu->number_value == 0xFD) {  // 0xFD = Forget Device Yes/No 頁面
                    if (strcmp(menu->title, "Front Tire Checker") == 0 || strcmp(menu->title, "Rear Tire Checker") == 0 || strcmp(menu->title, "Left RideControl") == 0 || strcmp(menu->title, "Right RideControl") == 0) {
                        // ---------- 回上一層 (1/2)次 -------------------
                        ReturnPreviousMenu();
                        RefreshNewFocusIndex(focus_idx);
                        // ---------- 回上一層 (2/2)次 -------------------
                        ReturnPreviousMenu();
                        RefreshNewFocusIndex(focus_idx);

                        // 重刷 Accessories Group
                        refresh_Menu_Accessories(menu);
                        RefreshNewFocusIndex(focus_idx);
                    }
                }
            }
            return_delay_cnt--;
        }

        // 使用者正在 HMI選單調整背光亮度 同步將當下調整之brightness參數帶出來
        if (strcmp(menu->title, "Day Brightness") == 0 || strcmp(menu->title, "Night Brightness") == 0) {
            brightness = menu->child->number_value;
        }
        else {
            brightness = 0xFF;  // 離開選單背光設定
        }

        if (strcmp(menu->title, "Bike light") == 0) {
            RefreshCardsByMenuItem(menu);
        }

        // 如果是 日期 時間設定頁面 需要不斷更新
        if (strcmp(menu->title, "Date & Time") == 0) {
            SLF_EVENT_HANDLER(SLF_EVT_GET_UTC_TIME_FROM_SG, NULL);
            RefreshCardsByMenuItem(menu);
        }

        if (strcmp(menu->title, "E-Shift Adjustments") == 0) {
            if (menu->number_value == 0xEA3) {
                uint8_t di_mod = 0;
                SLF_EVENT_HANDLER(SLF_EVT_GET_SG_DI_MOD, &di_mod);

                static uint8_t di_mod_chk;

                if (di_mod_chk != di_mod) {                  // 偵測 di_mod 改變

                    if (di_mod == 0x14) {
                        setFocusToMenuItemByIndex(menu, 1);  // SG <di_mod == 0x14: 鎖定 Offset>  方塊 鎖定 Offset
                    }
                    else if (di_mod == 0x15) {
                        setFocusToMenuItemByIndex(menu, 2);  // SG <di_mod == 0x15: 鎖定 Offset> 方塊 鎖定 Gear
                    }
                    else {
                        setFocusToMenuItemByIndex(menu, 0);
                        return_delay_cnt = 295;  // 當 (di_mod != 0x14) || (di_mod != 0x15) 設定 295 = 5 sec Timeout轉圈圈
                    }
                    di_mod_chk = di_mod;
                }

                RefreshCardsByMenuItem(menu);
            }
        }

        // 如果是 "Trip data" 頁面
        if (strcmp(menu->title, "Trip data") == 0) {
            static uint16_t dist_chk;

            // 發 callback 去問 trip distance
            uint16_t dist = 0;
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_CURRENT_TRIP_DIST, (void *)&dist);

            if (dist_chk != dist) {
                dist_chk = dist;
                RefreshCardsByMenuItem(menu);
            }
        }

        // 如果是 "Bike details" 頁面
        if (strcmp(menu->title, "Bike details") == 0) {
            // 發 callback 去問 Main battery Level
            static uint16_t main_batteryLevel_chk;
            uint16_t        main_batteryLevel = 0;
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_MAIN_BATTERY_LEVEL, (void *)&main_batteryLevel);

            if (main_batteryLevel_chk != main_batteryLevel) {
                main_batteryLevel_chk = main_batteryLevel;
                RefreshCardsByMenuItem(menu);  // 需要監測  主電量 改變
            }

                                               // 發 callback 去問 Sub battery Level
            static uint16_t sub_batteryLevel_chk;
            uint16_t        sub_batteryLevel = 0;
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_SUB_BATTERY_LEVEL, (void *)&sub_batteryLevel);

            if (sub_batteryLevel_chk != sub_batteryLevel) {
                sub_batteryLevel_chk = sub_batteryLevel;
                RefreshCardsByMenuItem(menu);  // 需要監測  副電量 改變
            }
        }

        if (strcmp(menu->title, "Settings") == 0) {
            // 從Riding進入MENU,前500ms需不斷刷新,確保protobuf資料已接收並解析完畢
            if (menu_refresh_delay < 30) {  // 30 * 17ms = 510ms
                menu = create_settings_menu();

                if (focus_idx) RefreshNewFocusIndex(focus_idx);

                // printf("focus_idx=%d, delay:%d\n", focus_idx, menu_refresh_delay);
                menu_refresh_delay++;
            }

            // --------------------------更新連線狀態 -----------------------------------------
            static uint8_t is_giant_front_tpms_connected_chk;
            static uint8_t is_giant_rear_tpms_connected_chk;

            static uint8_t left_remote_conn_chk;
            static uint8_t right_remote_conn_chk;

            uint8_t is_giant_front_tpms_connected = 0;
            uint8_t is_giant_rear_tpms_connected  = 0;

            uint8_t left_remote_conn  = 0;
            uint8_t right_remote_conn = 0;

            // 發 callback 去問 左  Remote Air連線狀態
            SLF_EVENT_HANDLER(SLF_EVT_GET_LEFT_REMOTE_CONNECTED, (void *)&left_remote_conn);
            // 發 callback 去問 右 Remote Air 連線狀態
            SLF_EVENT_HANDLER(SLF_EVT_GET_RIGHT_REMOTE_CONNECTED, (void *)&right_remote_conn);

            // 發 callback 去問 front tpms 連線狀態
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_GIANT_TPMS_FRONT_CONNECTED, (void *)&is_giant_front_tpms_connected);

            // 發 callback 去問 rear tpms  連線狀態
            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_GIANT_TPMS_REAR_CONNECTED, (void *)&is_giant_rear_tpms_connected);

            if (is_giant_front_tpms_connected_chk != is_giant_front_tpms_connected) {
                is_giant_front_tpms_connected_chk = is_giant_front_tpms_connected;
                if (focus_idx) RefreshNewFocusIndex(focus_idx);  // 狀態改變 頁面需更新
            }

            if (is_giant_rear_tpms_connected_chk != is_giant_rear_tpms_connected) {
                is_giant_rear_tpms_connected_chk = is_giant_rear_tpms_connected;
                if (focus_idx) RefreshNewFocusIndex(focus_idx);  // 狀態改變 頁面需更新
            }

            if (left_remote_conn_chk != left_remote_conn) {
                left_remote_conn_chk = left_remote_conn;
                if (focus_idx) RefreshNewFocusIndex(focus_idx);  // 狀態改變 頁面需更新
            }

            if (right_remote_conn_chk != right_remote_conn) {
                right_remote_conn_chk = right_remote_conn;
                if (focus_idx) RefreshNewFocusIndex(focus_idx);  // 狀態改變 頁面需更新
            }
        }
        // --------------------------更新連線狀態 -----------------------------------------

        if (strcmp(menu->title, "Front Tire Checker") == 0) {
            uint8_t         Refresh_UI = 0;
            // 發 callback 去問 psi_max
            static uint16_t psi_max_chk;
            uint16_t        psi_max;

            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_GIANT_TPMS_FRONT_UPPER_LIMIT, (void *)&psi_max);
            if (psi_max_chk != psi_max) {
                psi_max_chk = psi_max;
                Refresh_UI  = 1;
            }

            // 發 callback 去問 psi_min
            static uint16_t psi_min_chk;
            uint16_t        psi_min;

            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_GIANT_TPMS_FRONT_LOWER_LIMIT, (void *)&psi_min);
            if (psi_min_chk != psi_min) {
                psi_min_chk = psi_min;
                Refresh_UI  = 1;
            }

            if (Refresh_UI == 1) RefreshCardsByMenuItem(menu);
        }

        if (strcmp(menu->title, "Rear Tire Checker") == 0) {
            uint8_t         Refresh_UI = 0;
            // 發 callback 去問 psi_max
            static uint16_t psi_max_chk;
            uint16_t        psi_max;

            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_GIANT_TPMS_REAR_UPPER_LIMIT, (void *)&psi_max);
            if (psi_max_chk != psi_max) {
                psi_max_chk = psi_max;
                Refresh_UI  = 1;
            }

            // 發 callback 去問 psi_min
            static uint16_t psi_min_chk;
            uint16_t        psi_min;

            if (slf_event_handler != NULL) slf_event_handler(SLF_EVT_GET_GIANT_TPMS_REAR_LOWER_LIMIT, (void *)&psi_min);
            if (psi_min_chk != psi_min) {
                psi_min_chk = psi_min;
                Refresh_UI  = 1;
            }

            if (Refresh_UI == 1) RefreshCardsByMenuItem(menu);
        }

        if (strcmp(menu->title, "Auto Lock") == 0 && menu->number_value == 0xBF0) {
            // 按任意鍵取消
            if (L1_Single_Click == 1 || L2_Single_Click == 1 || L3_Single_Click == 1 || R1_Single_Click == 1 || R2_Single_Click == 1 || R3_Single_Click == 1 || PWR_Single_Click == 1 || rmAir_L1_Single_Click == 1 || rmAir_L2_Single_Click == 1 || rmAir_L3_Single_Click == 1) {
                // 離開 Auto Lock 上鎖倒數畫面
                // slf_ui_visible = false;
                // Slf_ui_hide();
                // 告訴SG20取消上鎖
            }
        }

        if (strcmp(menu->title, "Add accessories") == 0) {
            if (menu->number_value == 0x4CAF) {  // 0x4CAF 掃描中 Scanning...
                // TBD 取得 Scan結果

                SLF_EVENT_HANDLER(SLF_EVT_GET_SG_SCAN_RESULT, (void *)&scan_result);

                if (scan_result.scan_complete == true && scan_result.devices_count == 0) {
                    EnterNextMenu(create_mostOptionsWithIcon_menu("Add accessories", 0));
                    menu->number_value = 0x404FD;  // 0x404FD Not Found 掃描 Timeout
                    RefreshNewFocusIndex(1);
                }

                if (scan_result.devices_count > 0) {
                    EnterNextMenu(create_mostOptionsWithIcon_menu("Add accessories", 0));
                    menu->number_value   = 0x200FD;  // 0x200FD Device Found 顯示裝置列表
                    options_select_index = 0;
                    RefreshNewFocusIndex(1);
                }
            }

            if (menu->number_value == 0x200FD) {  // 0x200FD Device Found 顯示裝置列表

                SLF_EVENT_HANDLER(SLF_EVT_GET_SG_SCAN_RESULT, (void *)&scan_result);

                if (scan_result.devices_count <= 1) {
                    IncArrow_icon_container->widget.alpha = 255 * 0.3;
                    DecArrow_icon_container->widget.alpha = 255 * 0.3;
                }
                else if (scan_result.devices_count > 1) {
                    IncArrow_icon_container->widget.alpha = 255;
                    DecArrow_icon_container->widget.alpha = 255;
                }

                // xxxxxxxxxxxxxxxxxxx Rssi 訊號強度 Icon Refresh xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
                if (scan_result.scan_complete == false && scan_result.devices_count > 0) {
                    uint8_t signal_lvl;
                    int32_t select_dev_rssi = scan_result.devices[options_select_index].rssi;

                    if (select_dev_rssi >= -59) {
                        signal_lvl = SIGNAL_LEVEL_4;
                    }
                    else if (select_dev_rssi <= -60 && select_dev_rssi >= -74) {
                        signal_lvl = SIGNAL_LEVEL_3;
                    }
                    else if (select_dev_rssi <= -75 && select_dev_rssi >= -89) {
                        signal_lvl = SIGNAL_LEVEL_2;
                    }
                    else if (select_dev_rssi <= -90) {
                        signal_lvl = SIGNAL_LEVEL_1;
                    }

                    set_card_icon(card_arr[1], 190, 16, icon36px_signal[signal_lvl]);
                }
                // xxxxxxxxxxxxxxxxxxx Rssi 訊號強度 Icon Refresh xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
            }
        }
    }

    // 延遲顯示 等待外部圖檔載入
    if (slf_show_delay_cnt > 0) {
        if (slf_show_delay_cnt == 1) {
            ituWidgetSetPosition(Slf_Background1, 0, 0);
            ituWidgetSetVisible(Slf_Background1, true);
            ituWidgetSetVisible(Slf_Layer12, true);
        }
        slf_show_delay_cnt--;
    }

    if (L1_Single_Click == 1 || rmAir_L1_Single_Click == 1) {
        if (return_delay_cnt == 0) MenuOptionFocusPrevious();
    }

    if (L3_Single_Click == 1 || rmAir_L3_Single_Click == 1) {
        if (return_delay_cnt == 0) MenuOptionFocusNext();
    }

    if (L1_L3_Combo_Click == 1 || rmAir_L1_L2_Combo_Click == 1) {
        if (slf_ui_visible == true) {
            if (return_delay_cnt == 0)  // 轉圈圈中不能回上一層
                MenuOptionForceReturn();
            return;
        }

        if (slf_ui_visible == false) {
            Slf_ui_show();
            // Slf_ui_show_first_use();
            return;
        }
    }

    if (R1_Single_Click == 1) {
    }

    if (L2_Single_Click == 1 || rmAir_L2_Single_Click == 1) {
        if (return_delay_cnt == 0) {  // 回上一層延遲中 暫停確認L2按鈕Click偵測 避免畫面卡住無法跳出
            MenuItem *focus_item = getMenuItemByIndex(menu, focus_idx);
            FocusItem_OnEnter_process(focus_item);
        }
    }

    static uint32_t L1_hold_cnt;
    if (L1_hold || rmAir_L1_hold) {
        L1_hold_cnt++;
        if (L1_hold_cnt > 29) {       // 按住500ms 觸發連續動作
            uint8_t interval = 6;     // 預設間隔 100ms
            if (L1_hold_cnt > 118) {  // 長按超過 500ms + 2s
                interval = 3;         // 連續執行間隔縮段為 50ms
            }
            if ((L1_hold_cnt - 29) % interval == 0) {
                printf("L1_hold %d\n", (L1_hold_cnt - 29) / interval);
                if (return_delay_cnt == 0) MenuOptionFocusPrevious();
            }
        }
    }
    else {
        L1_hold_cnt = 0;
    }

    static uint32_t L3_hold_cnt;
    if (L3_hold || rmAir_L3_hold) {
        L3_hold_cnt++;
        if (L3_hold_cnt > 29) {       // 按住500ms 觸發連續動作
            uint8_t interval = 6;     // 預設間隔 100ms
            if (L3_hold_cnt > 118) {  // 長按超過 500ms + 2s
                interval = 3;         // 連續執行間隔縮段為 50ms
            }
            if ((L3_hold_cnt - 29) % interval == 0) {
                printf("L3_hold_cnt %d\n", (L3_hold_cnt - 29) / interval);
                if (return_delay_cnt == 0) MenuOptionFocusNext();
            }
        }
    }
    else {
        L3_hold_cnt = 0;
    }
}
