#include <assert.h>
#include "scene.h"

/* widgets:
Stpms_Layer17
Stpms_Background1
Stpms_Field_Container1
Stpms_icon64px_Container
Stpms_icon64px_offset_Container
Stpms_icon64px_icon
Stpms_dot_Text5
Stpms_Unit_Text4
Stpms_SubValue_Text3
Stpms_MainValue_Text2
Stpms_Title_Text1
Stpms_Title_ScrollText1
*/

ITULayer      *Stpms_Layer17;
ITUBackground *Stpms_Background1;
ITUCoverFlow  *Stpms_CoverFlow1;
ITUContainer  *Stpms_Screen_Container1;
ITUContainer  *Stpms_Field_Container1;
ITUContainer  *Stpms_Field_Container[4];
ITUContainer  *Stpms_Screen_Containers[10];

ITUScrollText *Stpms_Title_ScrollText1;

ITUText *Stpms_Title_Text1;
ITUText *Stpms_MainValue_Text2;
ITUText *Stpms_SubValue_Text3;
ITUText *Stpms_Unit_Text4;
ITUText *Stpms_dot_Text5;

static uint32_t alarm_t_cnt;
static uint8_t  alarm_state; // 680 ms 閃爍

static uint8_t frame_indx;
static uint8_t frame_stay_indx;
static uint8_t finished = 0;

static const uint8_t fade_out_alpha_table[] = {0, 25, 51, 76, 102, 127, 153, 178, 204, 254};

static uint8_t It_nearly_finished = 0;

uint8_t get_stpms_nearly_finished(){
    return It_nearly_finished;
}

uint8_t Is_Stpms_ui_show(){

    if (!Stpms_Layer17) {
        Stpms_Layer17 = ituSceneFindWidget(&theScene, "Stpms_Layer17");
        assert(Stpms_Layer17);
    }

    return ituWidgetIsVisible(Stpms_Layer17);
}

void StartupTPMS_show(){

    if (!Is_Stpms_ui_show()) {
        ituWidgetSetVisible(Stpms_Layer17, true);

        finished        = 0;
        frame_indx      = 0;
        frame_stay_indx = 80;  // 17ms per frame
    }
}

void StartupTPMS_hide(){

    if (Is_Stpms_ui_show()) {
        ituWidgetSetVisible(Stpms_Layer17, false);

        finished = 1;
    }
}

void Stpms_Layer_init(uint8_t assist_level){

    if (!Stpms_Layer17) {
        Stpms_Layer17 = ituSceneFindWidget(&theScene, "Stpms_Layer17");
        assert(Stpms_Layer17);
    }

    if (!Stpms_Background1) {
        Stpms_Background1 = ituSceneFindWidget(&theScene, "Stpms_Background1");
        assert(Stpms_Background1);
        Stpms_Background1->icon.widget.color.alpha = 0;
        ituWidgetSetAlpha(Stpms_Background1, 254); // To prevent position shifting (ITE Bug)
    }

    if (!Stpms_Screen_Container1) {
        Stpms_Screen_Container1 = ituSceneFindWidget(&theScene, "Stpms_Screen_Container1");
        assert(Stpms_Screen_Container1);
    }

    if (!Stpms_Field_Container1) {
        Stpms_Field_Container1 = ituSceneFindWidget(&theScene, "Stpms_Field_Container1");
        assert(Stpms_Field_Container1);

        Stpms_Field_Container[0] = Stpms_Field_Container1;

        for (int i = 1; i < FIELD_NUM_MAX; i++) {
            uint8_t name[50];
            sprintf(name, "Stpms_Field_Container%d", i + 1);
            ituContainerClone((ITUWidget*)Stpms_Field_Container1, (ITUWidget**)&Stpms_Field_Container[i]);
            ituWidgetSetName(Stpms_Field_Container[i], name);
            ituWidgetAdd(Stpms_Screen_Container1, Stpms_Field_Container[i]);
        }

        Stpms_Field_Container[0]->widget.rect.x = 0;
        Stpms_Field_Container[0]->widget.rect.y = 0;

        Stpms_Field_Container[1]->widget.rect.x = 120;
        Stpms_Field_Container[1]->widget.rect.y = 0;

        Stpms_Field_Container[2]->widget.rect.x = 120;
        Stpms_Field_Container[2]->widget.rect.y = 160;

        Stpms_Field_Container[3]->widget.rect.x = 0;
        Stpms_Field_Container[3]->widget.rect.y = 160;

        // Hide all field widget after clone
        for (int i = 1; i < FIELD_NUM_MAX; i++) {
            ituWidgetSetVisible(Stpms_Field_Container[i], false);
        }
    }

    if (!Stpms_Title_ScrollText1) {
        Stpms_Title_ScrollText1 = ituSceneFindWidget(&theScene, "Stpms_Title_ScrollText1");
        assert(Stpms_Title_ScrollText1);

        Stpms_Title_ScrollText1->text.letterSpacing = 5;
    }

    if (!Stpms_Title_Text1) {
        Stpms_Title_Text1 = ituSceneFindWidget(&theScene, "Stpms_Title_Text1");
        assert(Stpms_Title_Text1);

        Stpms_Title_Text1->letterSpacing = 5;
    }

    if (!Stpms_MainValue_Text2) {
        Stpms_MainValue_Text2 = ituSceneFindWidget(&theScene, "Stpms_MainValue_Text2");
        assert(Stpms_MainValue_Text2);
    }

    if (!Stpms_SubValue_Text3) {
        Stpms_SubValue_Text3 = ituSceneFindWidget(&theScene, "Stpms_SubValue_Text3");
        assert(Stpms_SubValue_Text3);
    }

    if (!Stpms_dot_Text5) {
        Stpms_dot_Text5 = ituSceneFindWidget(&theScene, "Stpms_dot_Text5");
        assert(Stpms_dot_Text5);
    }

    if (!Stpms_Unit_Text4) {
        Stpms_Unit_Text4 = ituSceneFindWidget(&theScene, "Stpms_Unit_Text4");
        assert(Stpms_Unit_Text4);
    }

    uint8_t tpms_screen_field_num = 2;

    for (int f_idx = 0; f_idx < tpms_screen_field_num; f_idx++) {
        ituWidgetSetVisible(Stpms_Field_Container[f_idx], true);
    }

}

uint8_t StartupTPMS_Info_play(UIRidingData_t rd, uint8_t sys_unit, uint8_t assist_level, uint8_t lang){

    static uint8_t  fade_out_cnt;


    uint8_t tpms_config_unit = 0;  // 0:公制  1:英制  

    if (sys_tpms_unit == 0) {   // 使用全域單位
        tpms_config_unit = sys_unit;
    } else {                    // 使用獨立單位
        if      (sys_tpms_unit == 1) tpms_config_unit = 0; // 0:公制
        else if (sys_tpms_unit == 2) tpms_config_unit = 1; // 1:英制
    }

    uint8_t tpms_screen_field_num = 2;

    set_RidingData_FrontTPMS(Stpms_Field_Container[0], rd.frontTPMS_conn, rd.frontTPMS_Alarm, rd.frontTPMS, tpms_config_unit, assist_level, lang, tpms_screen_field_num, 0);
    set_RidingData_RearTPMS(Stpms_Field_Container[1], rd.rearTPMS_conn, rd.rearTPMS_Alarm, rd.rearTPMS, tpms_config_unit, assist_level, lang, tpms_screen_field_num, 1);

    alarm_cnt_process();

    if (frame_indx < frame_stay_indx){
        finished = 0;
        frame_indx++;
    }

    if (frame_indx == (frame_stay_indx - 1)) {
        fade_out_cnt = sizeof(fade_out_alpha_table);
        It_nearly_finished = 1;
    }

    // ======================= Hide Startup TPMS Info (fade out effect) ===============================
    if (fade_out_cnt > 0) {
        fade_out_cnt--;

        ituWidgetSetAlpha(Stpms_Background1, fade_out_alpha_table[fade_out_cnt]);

        if (fade_out_cnt == 0) {
            ituWidgetSetVisible(Stpms_Layer17, false);
            finished = 1;
        }
    }
    // ======================= Hide Startup TPMS Info (fade out effect) ===============================

    return finished;
}
