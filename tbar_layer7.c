#include <assert.h>
#include "scene.h"

// ============ Top Bar Layer7===============================================
static uint8_t sys_ble      = 1;
static uint8_t sys_lgt      = 1;
static uint8_t sys_shft_mod = 1;  // 0:Auto  1:Manual
static uint8_t sys_gear     = 7;

static uint8_t sys_batt = 75;

static uint8_t Is_SubBattery_visible  = 0;
static uint8_t Is_MainBattery_visible = 0;

ITULayer      *Tbar_Layer7;
ITUBackground *Tbar_Background1;
ITUText       *Tbar_ShftMod_Text1;
ITUText       *Tbar_ShftGear_Text2;
ITUText       *Tbar_CurTime_Text3;
ITUText       *Tbar_Battlvl_Text4;
ITUText       *Tbar_BattP_Text5;

ITUContainer *Tbar_Bluetooth_Container;
ITUContainer *Tbar_HeadLight_Container;
ITUContainer *Tbar_BattLevel_Container;
ITUContainer *Tbar_SubBattLevel_Container;

ITUContainer *Tbar_main_discharge_0_Container;
ITUContainer *Tbar_main_discharge_1_Container;
ITUContainer *Tbar_main_discharge_2_Container;

ITUContainer *Tbar_sub_discharge_0_Container;
ITUContainer *Tbar_sub_discharge_1_Container;
ITUContainer *Tbar_sub_discharge_2_Container;

ITUContainer *Tbar_Wrench_Container;

static uint8_t tbar_hide_delay_cnt = 0;

// ========== Tbar show delay =============
uint32_t tbar_show_delay_cnt;

uint32_t get_tbar_show_delay_cnt(){
    return tbar_show_delay_cnt;
}
// ========= Tbar show delay ==============

void release_Tbar_cloneContainers(){

    if (Tbar_sub_discharge_2_Container) {

        ITUContainer *icon_offset_container;
        ITUIcon      *icon;

        // icon
        icon = (ITUIcon*)Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->child->child;
        Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->child->child = NULL;
        free(icon);
        icon = NULL;

        // icon_offset_container
        icon_offset_container = (ITUContainer*)Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->child;
        Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->child = NULL;
        free(icon_offset_container);
        icon_offset_container = NULL;

        Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling = NULL;   // Tbar_sub_discharge_2_Container
        free(Tbar_sub_discharge_2_Container);
        Tbar_sub_discharge_2_Container = NULL;
    }

    if (Tbar_sub_discharge_1_Container) {

        ITUContainer *icon_offset_container;
        ITUIcon      *icon;

        // icon
        icon = (ITUIcon*)Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->child->child;
        Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->child->child = NULL;
        free(icon);
        icon = NULL;

        // icon_offset_container
        icon_offset_container = (ITUContainer*)Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->child;
        Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->child = NULL;
        free(icon_offset_container);
        icon_offset_container = NULL;

        Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling = NULL;   // Tbar_sub_discharge_1_Container
        free(Tbar_sub_discharge_1_Container);
        Tbar_sub_discharge_1_Container = NULL;
    }

    if (Tbar_sub_discharge_0_Container) {

        ITUContainer *icon_offset_container;
        ITUIcon      *icon;

        // icon
        icon = (ITUIcon*)Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->child->child;
        Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->child->child = NULL;
        free(icon);
        icon = NULL;

        // icon_offset_container
        icon_offset_container = (ITUContainer*)Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->child;
        Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->child = NULL;
        free(icon_offset_container);
        icon_offset_container = NULL;

        Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling = NULL;   // Tbar_sub_discharge_0_Container
        free(Tbar_sub_discharge_0_Container);
        Tbar_sub_discharge_0_Container = NULL;
    }

    if (Tbar_main_discharge_2_Container) {

        ITUContainer *icon_offset_container;
        ITUIcon      *icon;

        // icon
        icon = (ITUIcon*)Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->child->child;
        Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->child->child = NULL;
        free(icon);
        icon = NULL;

        // icon_offset_container
        icon_offset_container = (ITUContainer*)Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->child;
        Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->child = NULL;
        free(icon_offset_container);
        icon_offset_container = NULL;

        Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling = NULL;   // Tbar_main_discharge_2_Container
        free(Tbar_main_discharge_2_Container);
        Tbar_main_discharge_2_Container = NULL;
    }

    if (Tbar_main_discharge_1_Container) {

        ITUContainer *icon_offset_container;
        ITUIcon      *icon;

        // icon
        icon = (ITUIcon*)Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->child->child;
        Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->child->child = NULL;
        free(icon);
        icon = NULL;

        // icon_offset_container
        icon_offset_container = (ITUContainer*)Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->child;
        Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->child = NULL;
        free(icon_offset_container);
        icon_offset_container = NULL;

        Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling = NULL;   // Tbar_main_discharge_1_Container
        free(Tbar_main_discharge_1_Container);
        Tbar_main_discharge_1_Container = NULL;
    }

    if (Tbar_main_discharge_0_Container) {

        ITUContainer *icon_offset_container;
        ITUIcon      *icon;

        // icon
        icon = (ITUIcon*)Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->child->child;
        Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->child->child = NULL;
        free(icon);
        icon = NULL;

        // icon_offset_container
        icon_offset_container = (ITUContainer*)Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->child;
        Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->child = NULL;
        free(icon_offset_container);
        icon_offset_container = NULL;

        Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling = NULL;   // Tbar_main_discharge_0_Container
        free(Tbar_main_discharge_0_Container);
        Tbar_main_discharge_0_Container = NULL;
    }

    if (Tbar_SubBattLevel_Container) {

        ITUContainer *icon_offset_container;
        ITUIcon      *icon;

        // icon
        icon = (ITUIcon*)Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->child->child;
        Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->child->child = NULL;
        free(icon);
        icon = NULL;

        // icon_offset_container
        icon_offset_container = (ITUContainer*)Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->child;
        Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->child = NULL;
        free(icon_offset_container);
        icon_offset_container = NULL;

        Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling = NULL;   // Tbar_SubBattLevel_Container
        free(Tbar_SubBattLevel_Container);
        Tbar_SubBattLevel_Container = NULL;
    }

    if (Tbar_Wrench_Container) {

        ITUContainer *icon_offset_container;
        ITUIcon      *icon;

        // icon
        icon = (ITUIcon*)Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->child->child;
        Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->child->child = NULL;
        free(icon);
        icon = NULL;

        // icon_offset_container
        icon_offset_container = (ITUContainer*)Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->child;
        Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->child = NULL;
        free(icon_offset_container);
        icon_offset_container = NULL;

        Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling = NULL;   // Tbar_Wrench_Container
        free(Tbar_Wrench_Container);
        Tbar_Wrench_Container = NULL;
    }

    if (Tbar_BattLevel_Container) {

        ITUContainer *icon_offset_container;
        ITUIcon      *icon;

        // icon
        icon = (ITUIcon*)Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->child->child;
        Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->child->child = NULL;
        free(icon);
        icon = NULL;

        // icon_offset_container
        icon_offset_container = (ITUContainer*)Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->child;
        Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling->child = NULL;
        free(icon_offset_container);
        icon_offset_container = NULL;

        Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->sibling = NULL;   // Tbar_BattLevel_Container
        free(Tbar_BattLevel_Container);
        Tbar_BattLevel_Container = NULL;
    }

    if (Tbar_HeadLight_Container) {

        ITUContainer *icon_offset_container;
        ITUIcon      *icon;

        // icon
        icon = (ITUIcon*)Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->child->child;
        Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->child->child = NULL;
        free(icon);
        icon = NULL;

        // icon_offset_container
        icon_offset_container = (ITUContainer*)Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->child;
        Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling->child = NULL;
        free(icon_offset_container);
        icon_offset_container = NULL;

        Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->sibling = NULL;   // Tbar_HeadLight_Container
        free(Tbar_HeadLight_Container);
        Tbar_HeadLight_Container = NULL;
    }

    if (Tbar_Bluetooth_Container) {

        ITUContainer *icon_offset_container;
        ITUIcon      *icon;

        // icon
        icon = (ITUIcon*)Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->child->child;
        Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->child->child = NULL;
        free(icon);
        icon = NULL;

        // icon_offset_container
        icon_offset_container = (ITUContainer*)Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->child;
        Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling->child = NULL;
        free(icon_offset_container);
        icon_offset_container = NULL;

        Tbar_Background1->icon.widget.tree.child->sibling->sibling->sibling->sibling->sibling->sibling = NULL;   // Tbar_Bluetooth_Container
        free(Tbar_Bluetooth_Container);
        Tbar_Bluetooth_Container = NULL;
    }

}

void set_Tbar_ui_bluetooth(uint8_t visible, uint8_t assist_level){

    if (Tbar_Bluetooth_Container) {
        // index: 3(ast_off) ~ 9(ast_auto)
        if (visible) {
            uint8_t ble_icon_index = assist_level + 3;
#if defined(_HMI20_DASH2_)
            if (assist_level == 5) ble_icon_index = 46; // Only Dash2 Power模式  46: icon28px_47-bleModeStylePower_red.png
#endif
            extract_InternalIcon_toContainer_fromSprite_byIndex(Tbar_Bluetooth_Container, icon28px, ble_icon_index);
        } else {
            destroy_Internal_container_icon(Tbar_Bluetooth_Container);
        }
    }
}

void set_Tbar_ui_headlight(uint8_t visible, uint8_t headlight_enable){

    if (Tbar_HeadLight_Container) {
        // index: 0(ON), 1(OFF)
        if (visible) {
            if (headlight_enable) {
                extract_InternalIcon_toContainer_fromSprite_byIndex(Tbar_HeadLight_Container, icon28px, 0);
            } else {
                extract_InternalIcon_toContainer_fromSprite_byIndex(Tbar_HeadLight_Container, icon28px, 1);
            }

        } else {
            destroy_Internal_container_icon(Tbar_HeadLight_Container);
        }
    }
}

void set_Tbar_ui_battlevel(uint8_t visible, uint8_t battery_level){

    Is_MainBattery_visible = visible;

    if (Tbar_BattLevel_Container) {
        // index: 10(100%) ~ 20(0%)
        if (visible) {
            if (battery_level > 100) {
                extract_InternalIcon_toContainer_fromSprite_byIndex(Tbar_BattLevel_Container, icon28px, 20);
            } else if (battery_level >= 90) {
                extract_InternalIcon_toContainer_fromSprite_byIndex(Tbar_BattLevel_Container, icon28px, 10);
            } else if (battery_level >= 80) {
                extract_InternalIcon_toContainer_fromSprite_byIndex(Tbar_BattLevel_Container, icon28px, 11);
            } else if (battery_level >= 70) {
                extract_InternalIcon_toContainer_fromSprite_byIndex(Tbar_BattLevel_Container, icon28px, 12);
            } else if (battery_level >= 60) {
                extract_InternalIcon_toContainer_fromSprite_byIndex(Tbar_BattLevel_Container, icon28px, 13);
            } else if (battery_level >= 50) {
                extract_InternalIcon_toContainer_fromSprite_byIndex(Tbar_BattLevel_Container, icon28px, 14);
            } else if (battery_level >= 40) {
                extract_InternalIcon_toContainer_fromSprite_byIndex(Tbar_BattLevel_Container, icon28px, 15);
            } else if (battery_level >= 30) {
                extract_InternalIcon_toContainer_fromSprite_byIndex(Tbar_BattLevel_Container, icon28px, 16);
            } else if (battery_level >= 20) {
                extract_InternalIcon_toContainer_fromSprite_byIndex(Tbar_BattLevel_Container, icon28px, 17);
            } else if (battery_level >= 10) {
                extract_InternalIcon_toContainer_fromSprite_byIndex(Tbar_BattLevel_Container, icon28px, 18);
            } else if (battery_level >= 4) {
                extract_InternalIcon_toContainer_fromSprite_byIndex(Tbar_BattLevel_Container, icon28px, 19);
            } else if (battery_level >= 0) {
                static uint16_t cnt;
                static uint8_t  toggle;
                if (cnt % 30 == 0) { // 500 ms
                    toggle = (toggle == 0) ? 1 : 0;
                }
                if (toggle == 0) extract_InternalIcon_toContainer_fromSprite_byIndex(Tbar_BattLevel_Container, icon28px, 19);
                if (toggle == 1) extract_InternalIcon_toContainer_fromSprite_byIndex(Tbar_BattLevel_Container, icon28px, 20);
                cnt++;
            }

        } else {
            destroy_Internal_container_icon(Tbar_BattLevel_Container);
        }
    }
}

void set_Tbar_ui_Subbattlevel(uint8_t visible, uint8_t battery_level){

    Is_SubBattery_visible = visible;

    if (Tbar_SubBattLevel_Container) {
        // index: 10(100%) ~ 20(0%)
        if (visible) {
            if (battery_level >= 90) {
                extract_InternalIcon_toContainer_fromSprite_byIndex(Tbar_SubBattLevel_Container, icon28px, 10);
            } else if (battery_level >= 80) {
                extract_InternalIcon_toContainer_fromSprite_byIndex(Tbar_SubBattLevel_Container, icon28px, 11);
            } else if (battery_level >= 70) {
                extract_InternalIcon_toContainer_fromSprite_byIndex(Tbar_SubBattLevel_Container, icon28px, 12);
            } else if (battery_level >= 60) {
                extract_InternalIcon_toContainer_fromSprite_byIndex(Tbar_SubBattLevel_Container, icon28px, 13);
            } else if (battery_level >= 50) {
                extract_InternalIcon_toContainer_fromSprite_byIndex(Tbar_SubBattLevel_Container, icon28px, 14);
            } else if (battery_level >= 40) {
                extract_InternalIcon_toContainer_fromSprite_byIndex(Tbar_SubBattLevel_Container, icon28px, 15);
            } else if (battery_level >= 30) {
                extract_InternalIcon_toContainer_fromSprite_byIndex(Tbar_SubBattLevel_Container, icon28px, 16);
            } else if (battery_level >= 20) {
                extract_InternalIcon_toContainer_fromSprite_byIndex(Tbar_SubBattLevel_Container, icon28px, 17);
            } else if (battery_level >= 10) {
                extract_InternalIcon_toContainer_fromSprite_byIndex(Tbar_SubBattLevel_Container, icon28px, 18);
            } else if (battery_level >= 4) {
                extract_InternalIcon_toContainer_fromSprite_byIndex(Tbar_SubBattLevel_Container, icon28px, 19);
            } else if (battery_level >= 0) {
                static uint16_t cnt;
                static uint8_t  toggle;
                if (cnt % 30 == 0) { // 500 ms
                    toggle = (toggle == 0) ? 1 : 0;
                }
                if (toggle == 0) extract_InternalIcon_toContainer_fromSprite_byIndex(Tbar_SubBattLevel_Container, icon28px, 19);
                if (toggle == 1) extract_InternalIcon_toContainer_fromSprite_byIndex(Tbar_SubBattLevel_Container, icon28px, 20);
                cnt++;
            }

        } else {
            destroy_Internal_container_icon(Tbar_SubBattLevel_Container);
        }
    }
}

void set_Tbar_ui_wrench(uint8_t wrench_enable){

    if (Tbar_Wrench_Container) {
        // index: 0(ON), 1(OFF)
        if (wrench_enable) {
            extract_InternalIcon_toContainer_fromSprite_byIndex(Tbar_Wrench_Container, icon28px, 41);  // 41: icon28px_42-service.png
        } else {
            destroy_Internal_container_icon(Tbar_Wrench_Container);
        }
    }
}

void set_Tbar_ui_battValue(uint8_t visible, uint8_t battery_level){

    if (!Tbar_Battlvl_Text4) {
        Tbar_Battlvl_Text4 = ituSceneFindWidget(&theScene, "Tbar_Battlvl_Text4");
        assert(Tbar_Battlvl_Text4);

        Tbar_Battlvl_Text4->widget.rect.x     = 179;
        Tbar_Battlvl_Text4->widget.rect.width =  32;
    }

    if (!Tbar_BattP_Text5) {
        Tbar_BattP_Text5 = ituSceneFindWidget(&theScene, "Tbar_BattP_Text5");
        assert(Tbar_BattP_Text5);

        Tbar_BattP_Text5->widget.rect.x     = 211;
        Tbar_BattP_Text5->widget.rect.width =   8;
    }

    if (visible) {

        if (Is_SubBattery_visible) {
            Tbar_Battlvl_Text4->widget.rect.x = 179 - 19;
            Tbar_BattP_Text5->widget.rect.x   = 211 - 19;
        } else {
            Tbar_Battlvl_Text4->widget.rect.x = 179;
            Tbar_BattP_Text5->widget.rect.x   = 211;
        }

        if (ituWidgetIsVisible(Tbar_Battlvl_Text4) == false) {
            ituWidgetSetVisible(Tbar_Battlvl_Text4, true);
            ituWidgetSetVisible(Tbar_BattP_Text5, true);
        }

        uint8_t bat_lvl_str[5];

        if (battery_level > 100) sprintf(bat_lvl_str, "%s", "-- ");
        else                     sprintf(bat_lvl_str, "%d", battery_level);
        ituTextSetString(Tbar_Battlvl_Text4, bat_lvl_str);

    } else {
        if (ituWidgetIsVisible(Tbar_Battlvl_Text4) == true) {
            ituWidgetSetVisible(Tbar_Battlvl_Text4, false);
            ituWidgetSetVisible(Tbar_BattP_Text5, false);
        }
    }
}

void set_Tbar_ui_shift_info(uint8_t visible, uint8_t shift_mode, uint8_t gear){

    if (!Tbar_ShftMod_Text1) {
        Tbar_ShftMod_Text1 = ituSceneFindWidget(&theScene, "Tbar_ShftMod_Text1");
        assert(Tbar_ShftMod_Text1);

        Tbar_ShftMod_Text1->widget.rect.y = 0;
    }

    if (!Tbar_ShftGear_Text2) {
        Tbar_ShftGear_Text2 = ituSceneFindWidget(&theScene, "Tbar_ShftGear_Text2");
        assert(Tbar_ShftGear_Text2);

        Tbar_ShftGear_Text2->widget.rect.width = 25;  // (gear/cadence) 可顯示數值加寬
        Tbar_ShftGear_Text2->widget.rect.x     = 58;  // 置中處理
        Tbar_ShftGear_Text2->layout = ITU_LAYOUT_CENTER; 

        Tbar_ShftGear_Text2->widget.rect.y = 8;
    }

    if (visible) {
        if (ituWidgetIsVisible(Tbar_ShftMod_Text1) == false) {
            ituWidgetSetVisible(Tbar_ShftMod_Text1, true);
            ituWidgetSetVisible(Tbar_ShftGear_Text2, true);
        }

        if (shift_mode == 1) {          // Auto
            ituTextSetString(Tbar_ShftMod_Text1, "A");
        } else if (shift_mode == 2) {   // Manual
            ituTextSetString(Tbar_ShftMod_Text1, "M");
        } else if (shift_mode == 3) {   // Manual
            ituTextSetString(Tbar_ShftMod_Text1, "C");
        }

        uint8_t gear_str[5];

        if (shift_mode == 3) {
            ituTextSetString(Tbar_ShftGear_Text2, "--");
        } else {
            if (gear == 0xFF) {
                ituTextSetString(Tbar_ShftGear_Text2, "--");
            } else {
                sprintf(gear_str, "%d", gear);
                ituTextSetString(Tbar_ShftGear_Text2, gear_str);
            }
        }

    }else {

        if (ituWidgetIsVisible(Tbar_ShftMod_Text1) == true) {
            ituWidgetSetVisible(Tbar_ShftMod_Text1, false);
            ituWidgetSetVisible(Tbar_ShftGear_Text2, false);
        }

    }
}

void set_Tbar_ui_current_time(uint8_t visible, uint8_t hour, uint8_t minute){

    if (!Tbar_CurTime_Text3) {
        Tbar_CurTime_Text3 = ituSceneFindWidget(&theScene, "Tbar_CurTime_Text3");
        assert(Tbar_CurTime_Text3);

        Tbar_CurTime_Text3->widget.rect.x = 0;
        Tbar_CurTime_Text3->widget.rect.y = 1;
        Tbar_CurTime_Text3->widget.rect.width  = 240;
        Tbar_CurTime_Text3->widget.rect.height = 100;

        ituTextSetFontSize(Tbar_CurTime_Text3, 24);
    }

    if (visible) {
        if (ituWidgetIsVisible(Tbar_CurTime_Text3) == false) {
            ituWidgetSetVisible(Tbar_CurTime_Text3, true);
        }

        uint8_t cur_time_str[10];

        sprintf(cur_time_str, "%d:%02d", hour, minute);
        ituTextSetString(Tbar_CurTime_Text3, cur_time_str);

    } else {
        if (ituWidgetIsVisible(Tbar_CurTime_Text3) == false) {
            ituWidgetSetVisible(Tbar_CurTime_Text3, true);
        }

        uint8_t cur_time_str[10];
        sprintf(cur_time_str, "%s", "--:--");  // bike activation未啟用，display上方小時間顯示"--:--"
        ituTextSetString(Tbar_CurTime_Text3, cur_time_str);
    }
}

void set_Tbar_ui_main_discharge_0(uint8_t enable){

    if (Tbar_main_discharge_0_Container) {
        // index: 0(ON), 1(OFF)
        if (enable) {
            extract_InternalIcon_toContainer_fromSprite_byIndex(Tbar_main_discharge_0_Container, icon28px, 40);  // 40: icon28px_41-discharge0.png
        } else {
            destroy_Internal_container_icon(Tbar_main_discharge_0_Container);
        }
    }
}

void set_Tbar_ui_main_discharge_1(uint8_t enable){

    if (Tbar_main_discharge_1_Container) {
        // index: 0(ON), 1(OFF)
        if (enable) {
            extract_InternalIcon_toContainer_fromSprite_byIndex(Tbar_main_discharge_1_Container, icon28px, 39);  // 39: icon28px_40-discharge1.png
        } else {
            destroy_Internal_container_icon(Tbar_main_discharge_1_Container);
        }
    }
}

void set_Tbar_ui_main_discharge_2(uint8_t enable){

    if (Tbar_main_discharge_2_Container) {
        // index: 0(ON), 1(OFF)
        if (enable) {
            extract_InternalIcon_toContainer_fromSprite_byIndex(Tbar_main_discharge_2_Container, icon28px, 38);  // 38: icon28px_39-discharge2.png
        } else {
            destroy_Internal_container_icon(Tbar_main_discharge_2_Container);
        }
    }
}

// 處理主電池放電動畫
void battery_main_discharge_ui_process(uint8_t visible){

    static uint8_t  discharge_animation_idx;
    static uint32_t t_cnt;

    if (Is_MainBattery_visible) {
        if (visible) {
            if (t_cnt % 30 == 0) {    //  放電動畫 間隔500ms 切換frame
                discharge_animation_idx++;
                discharge_animation_idx = discharge_animation_idx % 4;
            }

            if (discharge_animation_idx == 0) {
                set_Tbar_ui_main_discharge_0(true);
                set_Tbar_ui_main_discharge_1(false);
                set_Tbar_ui_main_discharge_2(false);
            } else if (discharge_animation_idx == 1) {
                set_Tbar_ui_main_discharge_0(true);
                set_Tbar_ui_main_discharge_1(true);
                set_Tbar_ui_main_discharge_2(false);
            } else if (discharge_animation_idx == 2) {
                set_Tbar_ui_main_discharge_0(true);
                set_Tbar_ui_main_discharge_1(true);
                set_Tbar_ui_main_discharge_2(true);
            } else if (discharge_animation_idx == 3) {
                set_Tbar_ui_main_discharge_0(true);
                set_Tbar_ui_main_discharge_1(false);
                set_Tbar_ui_main_discharge_2(true);
            }
        } else {
            set_Tbar_ui_main_discharge_0(false);
            set_Tbar_ui_main_discharge_1(false);
            set_Tbar_ui_main_discharge_2(false);
        }
    } else {
        set_Tbar_ui_main_discharge_0(false);
        set_Tbar_ui_main_discharge_1(false);
        set_Tbar_ui_main_discharge_2(false);
    }

    t_cnt++;
}


void set_Tbar_ui_sub_discharge_0(uint8_t enable){

    if (Tbar_sub_discharge_0_Container) {
        // index: 0(ON), 1(OFF)
        if (enable) {
            extract_InternalIcon_toContainer_fromSprite_byIndex(Tbar_sub_discharge_0_Container, icon28px, 40);  // 40: icon28px_41-discharge0.png
        } else {
            destroy_Internal_container_icon(Tbar_sub_discharge_0_Container);
        }
    }
}

void set_Tbar_ui_sub_discharge_1(uint8_t enable){

    if (Tbar_sub_discharge_1_Container) {
        // index: 0(ON), 1(OFF)
        if (enable) {
            extract_InternalIcon_toContainer_fromSprite_byIndex(Tbar_sub_discharge_1_Container, icon28px, 39);  // 39: icon28px_40-discharge1.png
        } else {
            destroy_Internal_container_icon(Tbar_sub_discharge_1_Container);
        }
    }
}

void set_Tbar_ui_sub_discharge_2(uint8_t enable){

    if (Tbar_sub_discharge_2_Container) {
        // index: 0(ON), 1(OFF)
        if (enable) {
            extract_InternalIcon_toContainer_fromSprite_byIndex(Tbar_sub_discharge_2_Container, icon28px, 38);  // 38: icon28px_39-discharge2.png
        } else {
            destroy_Internal_container_icon(Tbar_sub_discharge_2_Container);
        }
    }
}

// 處理副電池放電動畫
void battery_sub_discharge_ui_process(uint8_t visible){

    static uint8_t  discharge_animation_idx;
    static uint32_t t_cnt;

    if (Is_SubBattery_visible) {
        if (visible) {
            if (t_cnt % 30 == 0) {    //  放電動畫 間隔500ms 切換frame
                discharge_animation_idx++;
                discharge_animation_idx = discharge_animation_idx % 4;
            }

            if (discharge_animation_idx == 0) {
                set_Tbar_ui_sub_discharge_0(true);
                set_Tbar_ui_sub_discharge_1(false);
                set_Tbar_ui_sub_discharge_2(false);
            } else if (discharge_animation_idx == 1) {
                set_Tbar_ui_sub_discharge_0(true);
                set_Tbar_ui_sub_discharge_1(true);
                set_Tbar_ui_sub_discharge_2(false);
            } else if (discharge_animation_idx == 2) {
                set_Tbar_ui_sub_discharge_0(true);
                set_Tbar_ui_sub_discharge_1(true);
                set_Tbar_ui_sub_discharge_2(true);
            } else if (discharge_animation_idx == 3) {
                set_Tbar_ui_sub_discharge_0(true);
                set_Tbar_ui_sub_discharge_1(false);
                set_Tbar_ui_sub_discharge_2(true);
            }
        } else {
            set_Tbar_ui_sub_discharge_0(false);
            set_Tbar_ui_sub_discharge_1(false);
            set_Tbar_ui_sub_discharge_2(false);
        }
    } else {
        set_Tbar_ui_sub_discharge_0(false);
        set_Tbar_ui_sub_discharge_1(false);
        set_Tbar_ui_sub_discharge_2(false);
    }

    t_cnt++;
}

void Tbar_Layer_init(){

    if (!Tbar_Layer7) {
        Tbar_Layer7 = ituSceneFindWidget(&theScene, "Tbar_Layer7");
        assert(Tbar_Layer7);
    }

    if (!Tbar_Background1) {
        Tbar_Background1 = ituSceneFindWidget(&theScene, "Tbar_Background1");
        assert(Tbar_Background1);

        Tbar_Background1->icon.widget.color.alpha = 0;  // 將背景設成100%透明
    }

    com_widgets_init();

    if (!Tbar_Bluetooth_Container) {
        ituIconClone((ITUWidget*)com_icon28px_Container, (ITUWidget**)&Tbar_Bluetooth_Container);
        ituWidgetSetName(Tbar_Bluetooth_Container, "Tbar_Bluetooth_Container");
        ituWidgetAdd(Tbar_Background1, Tbar_Bluetooth_Container);
        ituWidgetSetPosition(Tbar_Bluetooth_Container, 0, 0);
        destroy_Internal_container_icon(Tbar_Bluetooth_Container);
    }

    if (!Tbar_HeadLight_Container) {
        ituIconClone((ITUWidget*)com_icon28px_Container, (ITUWidget**)&Tbar_HeadLight_Container);
        ituWidgetSetName(Tbar_HeadLight_Container, "Tbar_HeadLight_Container");
        ituWidgetAdd(Tbar_Background1, Tbar_HeadLight_Container);
        ituWidgetSetPosition(Tbar_HeadLight_Container, 28, 0);
        destroy_Internal_container_icon(Tbar_HeadLight_Container);
    }

    if (!Tbar_BattLevel_Container) {
        ituIconClone((ITUWidget*)com_icon28px_Container, (ITUWidget**)&Tbar_BattLevel_Container);
        ituWidgetSetName(Tbar_BattLevel_Container, "Tbar_BattLevel_Container");
        ituWidgetAdd(Tbar_Background1, Tbar_BattLevel_Container);
        ituWidgetSetPosition(Tbar_BattLevel_Container, 215, 0);
        destroy_Internal_container_icon(Tbar_BattLevel_Container);
    }

    if (!Tbar_Wrench_Container) {
        ituIconClone((ITUWidget*)com_icon28px_Container, (ITUWidget**)&Tbar_Wrench_Container);
        ituWidgetSetName(Tbar_Wrench_Container, "Tbar_Wrench_Container");
        ituWidgetAdd(Tbar_Background1, Tbar_Wrench_Container);
        ituWidgetSetPosition(Tbar_Wrench_Container, 0, 0);
        destroy_Internal_container_icon(Tbar_Wrench_Container);
    }

    if (!Tbar_SubBattLevel_Container) {
        ituIconClone((ITUWidget*)com_icon28px_Container, (ITUWidget**)&Tbar_SubBattLevel_Container);
        ituWidgetSetName(Tbar_SubBattLevel_Container, "Tbar_SubBattLevel_Container");
        ituWidgetAdd(Tbar_Background1, Tbar_SubBattLevel_Container);
        ituWidgetSetPosition(Tbar_SubBattLevel_Container, 196, 0);
        destroy_Internal_container_icon(Tbar_SubBattLevel_Container);
    }

    if (!Tbar_main_discharge_0_Container) {
        ituIconClone((ITUWidget*)com_icon28px_Container, (ITUWidget**)&Tbar_main_discharge_0_Container);
        ituWidgetSetName(Tbar_main_discharge_0_Container, "Tbar_main_discharge_0_Container");
        ituWidgetAdd(Tbar_Background1, Tbar_main_discharge_0_Container);
        ituWidgetSetPosition(Tbar_main_discharge_0_Container, 215, 0);
        destroy_Internal_container_icon(Tbar_main_discharge_0_Container);
    }

    if (!Tbar_main_discharge_1_Container) {
        ituIconClone((ITUWidget*)com_icon28px_Container, (ITUWidget**)&Tbar_main_discharge_1_Container);
        ituWidgetSetName(Tbar_main_discharge_1_Container, "Tbar_main_discharge_1_Container");
        ituWidgetAdd(Tbar_Background1, Tbar_main_discharge_1_Container);
        ituWidgetSetPosition(Tbar_main_discharge_1_Container, 215, 0);
        destroy_Internal_container_icon(Tbar_main_discharge_1_Container);
    }

    if (!Tbar_main_discharge_2_Container) {
        ituIconClone((ITUWidget*)com_icon28px_Container, (ITUWidget**)&Tbar_main_discharge_2_Container);
        ituWidgetSetName(Tbar_main_discharge_2_Container, "Tbar_main_discharge_2_Container");
        ituWidgetAdd(Tbar_Background1, Tbar_main_discharge_2_Container);
        ituWidgetSetPosition(Tbar_main_discharge_2_Container, 215, 0);
        destroy_Internal_container_icon(Tbar_main_discharge_2_Container);
    }

    if (!Tbar_sub_discharge_0_Container) {
        ituIconClone((ITUWidget*)com_icon28px_Container, (ITUWidget**)&Tbar_sub_discharge_0_Container);
        ituWidgetSetName(Tbar_sub_discharge_0_Container, "Tbar_sub_discharge_0_Container");
        ituWidgetAdd(Tbar_Background1, Tbar_sub_discharge_0_Container);
        ituWidgetSetPosition(Tbar_sub_discharge_0_Container, 196, 0);
        destroy_Internal_container_icon(Tbar_sub_discharge_0_Container);
    }

    if (!Tbar_sub_discharge_1_Container) {
        ituIconClone((ITUWidget*)com_icon28px_Container, (ITUWidget**)&Tbar_sub_discharge_1_Container);
        ituWidgetSetName(Tbar_sub_discharge_1_Container, "Tbar_sub_discharge_1_Container");
        ituWidgetAdd(Tbar_Background1, Tbar_sub_discharge_1_Container);
        ituWidgetSetPosition(Tbar_sub_discharge_1_Container, 196, 0);
        destroy_Internal_container_icon(Tbar_sub_discharge_1_Container);
    }

    if (!Tbar_sub_discharge_2_Container) {
        ituIconClone((ITUWidget*)com_icon28px_Container, (ITUWidget**)&Tbar_sub_discharge_2_Container);
        ituWidgetSetName(Tbar_sub_discharge_2_Container, "Tbar_sub_discharge_2_Container");
        ituWidgetAdd(Tbar_Background1, Tbar_sub_discharge_2_Container);
        ituWidgetSetPosition(Tbar_sub_discharge_2_Container, 196, 0);
        destroy_Internal_container_icon(Tbar_sub_discharge_2_Container);
    }

    // 透明度重置 (淡出效果)
    Tbar_Background1->icon.widget.alpha = 255;
}

static const uint8_t fade_out_alpha_table[] = {0, 25, 51, 76, 102, 127, 153, 178, 204, 255};

static uint16_t topbar_show_time; // *17ms

void Tbar_ui_show_timeout_reset(uint8_t time){
    topbar_show_time = time;
}

void Tbar_ui_process(){

    static uint8_t  fade_out_cnt;

    // =============== Tbar show delay ==================
    if (tbar_show_delay_cnt > 0) {
        if (tbar_show_delay_cnt == 1) {  // 延遲顯示
            ituWidgetSetPosition(Tbar_Background1, 0, 0);
        }
        tbar_show_delay_cnt--;
    }
    // =============== Tbar show delay ==================

    // 判斷 UI 頁面要顯示還是隱藏
    if (topbar_show_time > 0) {

        Tbar_Layer_init();

        if (topbar_show_time == 1) {
            fade_out_cnt = sizeof(fade_out_alpha_table); // 設置淡出效果 cnt
        }
        topbar_show_time--;
    }

    if (fade_out_cnt > 0) {
        fade_out_cnt--;

        Tbar_Background1->icon.widget.alpha = fade_out_alpha_table[fade_out_cnt]; // 設定alpha->淡出效果

        //確認 Tbar_Background1 的 fade out 效果結束了
        if (fade_out_cnt == 0) { // 淡出結束

            // 將透過外部PNG讀進來的 icon->surf release掉
            destroy_Internal_container_icon(Tbar_Bluetooth_Container);
            destroy_Internal_container_icon(Tbar_HeadLight_Container);
            destroy_Internal_container_icon(Tbar_BattLevel_Container);
            destroy_Internal_container_icon(Tbar_Wrench_Container);
            destroy_Internal_container_icon(Tbar_SubBattLevel_Container);

            destroy_Internal_container_icon(Tbar_main_discharge_0_Container);
            destroy_Internal_container_icon(Tbar_main_discharge_1_Container);
            destroy_Internal_container_icon(Tbar_main_discharge_2_Container);

            destroy_Internal_container_icon(Tbar_sub_discharge_0_Container);
            destroy_Internal_container_icon(Tbar_sub_discharge_1_Container);
            destroy_Internal_container_icon(Tbar_sub_discharge_2_Container);

            // 把複製出來的 Container釋放掉
            release_Tbar_cloneContainers();

            ituWidgetSetVisible(Tbar_Layer7, false);
        }
    }

}

void Tbar_ui_show(uint8_t time){

    // 時間重置 1.5 秒
    Tbar_ui_show_timeout_reset(time);

    Tbar_Layer_init();

    ituWidgetSetVisible(Tbar_Background1, true);
    ituWidgetSetVisible(Tbar_Layer7, true);

    // Tbar_Layer7 visible = true 時, 必須清除hide delay，否則可能會顯示異常
    tbar_hide_delay_cnt = 0;
}

// =============== Tbar show delay ==========================================
void Tbar_ui_show_with_delay(uint8_t cnt){

    Tbar_ui_show(0);

    tbar_show_delay_cnt = cnt;
    ituWidgetSetPosition(Tbar_Background1, 240, 0); // 先移到畫面外載入外部圖檔
}
// =============== Tbar show delay ==========================================

void Tbar_ui_hide(){

    Tbar_Layer_init();

    // 將透過外部PNG讀進來的 icon->surf release掉
    destroy_Internal_container_icon(Tbar_Bluetooth_Container);
    destroy_Internal_container_icon(Tbar_HeadLight_Container);
    destroy_Internal_container_icon(Tbar_BattLevel_Container);
    destroy_Internal_container_icon(Tbar_Wrench_Container);
    destroy_Internal_container_icon(Tbar_SubBattLevel_Container);

    destroy_Internal_container_icon(Tbar_main_discharge_0_Container);
    destroy_Internal_container_icon(Tbar_main_discharge_1_Container);
    destroy_Internal_container_icon(Tbar_main_discharge_2_Container);

    destroy_Internal_container_icon(Tbar_sub_discharge_0_Container);
    destroy_Internal_container_icon(Tbar_sub_discharge_1_Container);
    destroy_Internal_container_icon(Tbar_sub_discharge_2_Container);

    ituWidgetSetVisible(Tbar_Layer7, false);
}

uint8_t Is_TopBar_ui_show(){ // 確認 Top Bar是否顯示中

    Tbar_Layer_init();

    return ituWidgetIsVisible(Tbar_Layer7);
}

void Tbar_ui_hide_with_delay(uint8_t delay){

    if (delay > 0) tbar_hide_delay_cnt = delay;
    else Tbar_ui_hide();
}

void Tbar_ui_hide_delay_process(){

    if (tbar_hide_delay_cnt > 0){
        if (tbar_hide_delay_cnt == 1) {
            if (Is_TopBar_ui_show()) ituWidgetSetVisible(Tbar_Layer7, false);
        }
        tbar_hide_delay_cnt--;
    }
}
// ============ Top Bar ===============================================

