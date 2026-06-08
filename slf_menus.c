#include "scene.h"

// xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx Settings xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
MenuItem *create_settings_menu(){

    // Create Menu
    MenuItem *menu = createMenuRoot(0, "Settings", MENU_GROUP);

    MenuItem *item = createMenuItem(0, "Return", MENU_OPTION_RETURN);
    addChildMenuItem(menu, item);

    // xxxxxxxxxxxxxxxxxxxxx  發callback 去確認 有幾個 Accessory 存在 xxxxxxxxxxxxxxxxxxxxxxxxxxxx
    uint8_t accessories_cnt = 0;
    uint8_t is_giant_tpms_front_exist = 0;
    uint8_t is_giant_tpms_rear_exist  = 0;
    uint8_t is_remotr_air_left_exist   = 0;
    uint8_t is_remotr_air_right_exist  = 0;
    // =================== Check if GIANT TPMS FRONT exists ==================================
    SLF_EVENT_HANDLER(SLF_EVT_CHECK_GIANT_TPMS_FRONT_EXIST, (void*)&is_giant_tpms_front_exist);
    if (is_giant_tpms_front_exist) accessories_cnt++;
    // =================== Check if GIANT TPMS REAR exists ==================================
    SLF_EVENT_HANDLER(SLF_EVT_CHECK_GIANT_TPMS_REAR_EXIST, (void*)&is_giant_tpms_rear_exist);
    if (is_giant_tpms_rear_exist) accessories_cnt++;

    // 確認 左邊 無線控制器
    SLF_EVENT_HANDLER(SLF_EVT_CHECK_REMOTE_AIR_LEFT_EXIST, (void*)&is_remotr_air_left_exist);
    if (is_remotr_air_left_exist) accessories_cnt++;
    // 確認 右邊 無線控制器
    SLF_EVENT_HANDLER(SLF_EVT_CHECK_REMOTE_AIR_RIGHT_EXIST, (void*)&is_remotr_air_right_exist);
    if (is_remotr_air_right_exist) accessories_cnt++;

    // xxxxxxxxxxxxxxxxxxxxx  發callback 去確認 有幾個 Accessory 存在 xxxxxxxxxxxxxxxxxxxxxxxxxxxx

    // ===================== Check if the radar config exists =========================
    uint8_t is_radar_config_exist = 0;
    SLF_EVENT_HANDLER(SLF_EVT_CHECK_Radar_Config_EXIST, (void*)&is_radar_config_exist);
    //printf("(2) is_radar_config_exist:%d\n", is_radar_config_exist);
    // ===================== Check if the radar config exists =========================

    // ===================== Check if elock function exists =========================
    uint8_t is_elock_exist = 0;
    SLF_EVENT_HANDLER(SLF_EVT_CHECK_ELOCK_EXIST, (void*)&is_elock_exist);
    // ===================== Check if elock function exists =========================

    // ===================== Check if shimano cal function exists =========================
    uint8_t is_shimano_cal_exist = 0;
    SLF_EVENT_HANDLER(SLF_EVT_CHECK_SHIMANO_ES_CAL_EXIST, (void*)&is_shimano_cal_exist);
    // ===================== Check if shimano cal function exists =========================

    uint32_t protobuf_version = 0;
    SLF_EVENT_HANDLER(SLF_EVT_GET_PROTOBUF_VERSION, (void*)&protobuf_version);

    // ======================= Riding ========================================
    MenuItem *group = createMenuItem(0, "Riding", MENU_GROUP);
    addChildMenuItem(menu, group);

    if (strcmp(group->title, "Riding") == 0) {
        MenuItem *item;
        uint8_t   index = 0;

        item = createSubMenuItem(index++, "Bike light", MENU_OPTION);
        addChildMenuItem(group, item);

        item = createSubMenuItem(index++, "Trip data", MENU_OPTION);
        addChildMenuItem(group, item);

        item = createSubMenuItem(index++, "Brightness", MENU_OPTION);
        addChildMenuItem(group, item);

        if (is_shimano_cal_exist) {
            MenuItem *item = createSubMenuItem(index++, "E-Shift", MENU_OPTION);
            addChildMenuItem(group, item);
        }

        if (is_radar_config_exist) {
            MenuItem *item = createSubMenuItem(index++, "Radar", MENU_OPTION);
            addChildMenuItem(group, item);
        }
    }
    // ======================= Riding ========================================

    // ======================= E-Lock ========================================
    if (is_elock_exist) {
        group = createMenuItem(0, "E-Lock", MENU_GROUP);
        addChildMenuItem(menu, group);
    }

    if (strcmp(group->title, "E-Lock") == 0) {
        MenuItem *item;
        uint8_t   index = 0;

        item = createSubMenuItem(index++, "Lock My eBike", MENU_OPTION);
        addChildMenuItem(group, item);

        item = createSubMenuItem(index++, "E-Lock Settings", MENU_OPTION);
        addChildMenuItem(group, item);
    }
    // ======================= E-Lock ========================================

    // ============================== Screen layout ===========================================
    group = createMenuItem(0, "Screen layout", MENU_GROUP);
    addChildMenuItem(menu, group);

    if (strcmp(group->title, "Screen layout") == 0) {
        MenuItem *item = createSubMenuItem(0, "Add screen", MENU_OPTION);
        addChildMenuItem(group, item);

        for (int index = 0; index < DATA_SCREENS_NUM_MAX; index++) {
            char screen_text[100];
            sprintf(screen_text, "Screen ", index);

            if (data_screens[index].enable == true) {
                MenuItem *item = createSubMenuItem(index, screen_text, MENU_OPTION_WITH_VALUE);
                item->title_id = index + 1;
                addChildMenuItem(group, item);
            }
        }
        item = createSubMenuItem(0, "Restore default ", MENU_OPTION);
        addChildMenuItem(group, item);
    }
    // ============================== Screen layout ===========================================

    // ============================== Accessories ===============================================
    // 開放掃描功能，Accessories group總是存在
    group = createMenuItem(0, "Accessories", MENU_GROUP);
    addChildMenuItem(menu, group);

    if (strcmp(group->title, "Accessories") == 0) {
        MenuItem *item;
        uint8_t index = 0;

        if (protobuf_version >= 10) { // ProtocolVersion_VERSION_1_0_3
            item = createSubMenuItem(index++, "Add accessories", MENU_OPTION);
            addChildMenuItem(group, item);
        }

        if (is_giant_tpms_front_exist) {
            item = createSubMenuItem(index++, "Front Tire Checker", MENU_OPTION_WITH_VALUE);
            addChildMenuItem(group, item);
        }
        if (is_giant_tpms_rear_exist) {
            item = createSubMenuItem(index++, "Rear Tire Checker", MENU_OPTION_WITH_VALUE);
            addChildMenuItem(group, item);
        }

        if (is_remotr_air_left_exist) {
            item = createSubMenuItem(index++, "Left RideControl", MENU_OPTION_WITH_VALUE);
            addChildMenuItem(group, item);
        }

        if (is_remotr_air_right_exist) {
            item = createSubMenuItem(index++, "Right RideControl", MENU_OPTION_WITH_VALUE);
            addChildMenuItem(group, item);
        }
    }
    // ============================== Accessories ===============================================

    // ======================= System ========================================
    group = createMenuItem(0, "System", MENU_GROUP);
    addChildMenuItem(menu, group);

    if (strcmp(group->title, "System") == 0) {
        MenuItem *item;
        uint8_t index = 0;

        // ===================== get ant_broadcast_exit flag =============================
        uint8_t ant_broadcast_exit = 0;
        SLF_EVENT_HANDLER(SLF_EVT_CHECK_ANT_BROADCAST_EXIST, (void*)&ant_broadcast_exit);
        // ===================== get ant_broadcast_exit flag =============================

        if (ant_broadcast_exit) {
            item = createSubMenuItem(index++, "ANT+ Broadcast", MENU_OPTION_WITH_VALUE);
            addChildMenuItem(group, item);
        }

        item = createSubMenuItem(index++, "Language", MENU_OPTION_WITH_VALUE);
        addChildMenuItem(group, item);

        // ===================== get tim_en flag =============================
        uint8_t tim_en_flag = 0;
        SLF_EVENT_HANDLER(SLF_EVT_GET_TIME_ENABLE_FLAG, (void*)&tim_en_flag);
        //printf("tim_en_flag:%d\n", tim_en_flag);
        // ===================== get tim_en flag =============================

        if (tim_en_flag) {
            item = createSubMenuItem(index++, "Date & Time", MENU_OPTION);
            addChildMenuItem(group, item);
        }

        item = createSubMenuItem(index++, "Unit", MENU_OPTION_WITH_VALUE);
        addChildMenuItem(group, item);

        item = createSubMenuItem(index++, "Restore default", MENU_OPTION);
        addChildMenuItem(group, item);
    }
    // ======================= System ========================================

    // ================== E-Bike details ==============================
    group = createMenuItem(0, "E-Bike details", MENU_GROUP);
    addChildMenuItem(menu, group);

    if (strcmp(group->title, "E-Bike details") == 0) {
        MenuItem *item;
        uint8_t index = 0;

        item = createSubMenuItem(index++, "Bike details", MENU_OPTION);
        addChildMenuItem(group, item);

        item = createSubMenuItem(index++, "E-Parts", MENU_OPTION);
        addChildMenuItem(group, item);
    }
    // ================== E-Bike details ==============================

    return menu;
}
// xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx Settings xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

// xxxxxxxxxxxxxxxxxxxxxxx E-Lock Settings xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
MenuItem *create_elockSettings_menu(){

    // Create Menu
    MenuItem *menu = createMenuRoot(0, "E-Lock Settings", MENU_GROUP);
    uint8_t index = 0;

    MenuItem *item = createMenuItem(index++, "Return", MENU_OPTION_RETURN);
    addChildMenuItem(menu, item);

    item = createMenuItem(index++, "Power Lock", MENU_OPTION_WITH_SWITCH);
    addChildMenuItem(menu, item);

    item = createMenuItem(index++, "Auto Lock", MENU_OPTION_WITH_VALUE);
    addChildMenuItem(menu, item);

    item = createMenuItem(index++, "Operation Sound", MENU_OPTION_WITH_SWITCH);
    addChildMenuItem(menu, item);

    item = createMenuItem(index++, "Motion Alarm", MENU_OPTION_WITH_SWITCH);
    addChildMenuItem(menu, item);

    return menu;
}
// xxxxxxxxxxxxxxxxxxxxxxx E-Lock Settings xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

// xxxxxxxxxxxxxxxxxxxxxxxxxxx TPMS xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
MenuItem *create_tpms_menu(){

    // Create Menu
    MenuItem *menu = createMenuRoot(0, "TPMS", MENU_GROUP);

    MenuItem *item = createMenuItem(0, "Return", MENU_OPTION_RETURN);
    addChildMenuItem(menu, item);

    //item = createMenuItem(0, "Front TPMS ID", MENU_OPTION_WITH_VALUE_NO_ICON);
    //addChildMenuItem(menu, item);

    //item = createMenuItem(0, "Rear TPMS ID", MENU_OPTION_WITH_VALUE_NO_ICON);
    //addChildMenuItem(menu, item);

    //item = createMenuItem(0, "Protocol", MENU_OPTION_WITH_VALUE_NO_ICON);
    //addChildMenuItem(menu, item);

    //item = createMenuItem(0, "Forget this device", MENU_OPTION);
    //addChildMenuItem(menu, item);

    item = createMenuItem(0, "Tire pressure upper limit", MENU_OPTION_WITH_VALUE);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Tire pressure lower limit", MENU_OPTION_WITH_VALUE);
    addChildMenuItem(menu, item);


    return menu;
}

MenuItem *create_giant_tpms_front_menu(){
    
    // Create Menu
    MenuItem *menu = createMenuRoot(0, "Front Tire Checker", MENU_GROUP);

    MenuItem *item = createMenuItem(0, "Return", MENU_OPTION_RETURN);
    addChildMenuItem(menu, item);

    // xxxxxxxxxxxxxxxxxxxxxx New xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
    item = createMenuItem(0, "Model ID", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);
    // xxxxxxxxxxxxxxxxxxxxxx New xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

    uint8_t is_giant_tpms_front_mac_id_exist = 0;
    SLF_EVENT_HANDLER(SLF_EVT_CHECK_GIANT_TPMS_FRONT_MAC_ID_EXIST, (void*)&is_giant_tpms_front_mac_id_exist);

    if (is_giant_tpms_front_mac_id_exist) {
        item = createMenuItem(0, "ID", MENU_OPTION_WITH_VALUE_NO_ICON);
        addChildMenuItem(menu, item);
    }

    uint8_t is_giant_tpms_front_protocol_exist = 0;
    SLF_EVENT_HANDLER(SLF_EVT_CHECK_GIANT_TPMS_FRONT_PROTOCOL_EXIST, (void*)&is_giant_tpms_front_protocol_exist);

    if (is_giant_tpms_front_protocol_exist) {
        item = createMenuItem(0, "Protocol", MENU_OPTION_WITH_VALUE_NO_ICON);
        addChildMenuItem(menu, item);
    }

    item = createMenuItem(0, "Forget this device", MENU_OPTION);
    addChildMenuItem(menu, item);

    uint8_t is_giant_tpms_front_psi_max_exist = 0;
    SLF_EVENT_HANDLER(SLF_EVT_CHECK_GIANT_TPMS_FRONT_UPPER_LIMIT_EXIST, (void*)&is_giant_tpms_front_psi_max_exist);

    if (is_giant_tpms_front_psi_max_exist) {
        item = createMenuItem(0, "Tire pressure upper limit", MENU_OPTION_WITH_VALUE);
        addChildMenuItem(menu, item);
    }

    uint8_t is_giant_tpms_front_psi_min_exist = 0;
    SLF_EVENT_HANDLER(SLF_EVT_CHECK_GIANT_TPMS_FRONT_LOWER_LIMIT_EXIST, (void*)&is_giant_tpms_front_psi_min_exist);

    if (is_giant_tpms_front_psi_min_exist) {
        item = createMenuItem(0, "Tire pressure lower limit", MENU_OPTION_WITH_VALUE);
        addChildMenuItem(menu, item);
    }

    return menu;
}

MenuItem *create_giant_tpms_rear_menu(){
    
    // Create Menu
    MenuItem *menu = createMenuRoot(0, "Rear Tire Checker", MENU_GROUP);

    MenuItem *item = createMenuItem(0, "Return", MENU_OPTION_RETURN);
    addChildMenuItem(menu, item);

    // xxxxxxxxxxxxxxxxxxxxxx New xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
    item = createMenuItem(0, "Model ID", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);
    // xxxxxxxxxxxxxxxxxxxxxx New xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

    uint8_t is_giant_tpms_rear_mac_id_exist = 0;
    SLF_EVENT_HANDLER(SLF_EVT_CHECK_GIANT_TPMS_REAR_MAC_ID_EXIST, (void*)&is_giant_tpms_rear_mac_id_exist);

    if (is_giant_tpms_rear_mac_id_exist) {
        item = createMenuItem(0, "ID", MENU_OPTION_WITH_VALUE_NO_ICON);
        addChildMenuItem(menu, item);
    }

    uint8_t is_giant_tpms_rear_protocol_exist = 0;
    SLF_EVENT_HANDLER(SLF_EVT_CHECK_GIANT_TPMS_REAR_PROTOCOL_EXIST, (void*)&is_giant_tpms_rear_protocol_exist);

    if (is_giant_tpms_rear_protocol_exist) {
        item = createMenuItem(0, "Protocol", MENU_OPTION_WITH_VALUE_NO_ICON);
        addChildMenuItem(menu, item);
    }

    item = createMenuItem(0, "Forget this device", MENU_OPTION);
    addChildMenuItem(menu, item);

    uint8_t is_giant_tpms_rear_psi_max_exist = 0;
    SLF_EVENT_HANDLER(SLF_EVT_CHECK_GIANT_TPMS_REAR_UPPER_LIMIT_EXIST, (void*)&is_giant_tpms_rear_psi_max_exist);

    if (is_giant_tpms_rear_psi_max_exist) {
        item = createMenuItem(0, "Tire pressure upper limit", MENU_OPTION_WITH_VALUE);
        addChildMenuItem(menu, item);
    }

    uint8_t is_giant_tpms_rear_psi_min_exist = 0;
    SLF_EVENT_HANDLER(SLF_EVT_CHECK_GIANT_TPMS_REAR_LOWER_LIMIT_EXIST, (void*)&is_giant_tpms_rear_psi_min_exist);

    if (is_giant_tpms_rear_psi_min_exist) {
        item = createMenuItem(0, "Tire pressure lower limit", MENU_OPTION_WITH_VALUE);
        addChildMenuItem(menu, item);
    }

    return menu;
}
// xxxxxxxxxxxxxxxxxxxxxxxxxxx TPMS xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

// xxxxxxxxxxxxxxxxxxxxxxxxxxx Bike xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
MenuItem *create_bike_menu(){
    // Create Menu
    MenuItem *menu = createMenuRoot(0, "Bike details", MENU_GROUP);

    MenuItem *item = createMenuItem(0, "Return", MENU_OPTION_RETURN);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Frame number", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "ODO", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    // ======================== Check if EnergyPak exists =============================
    uint8_t is_energyPak_exist = 0;
    SLF_EVENT_HANDLER(SLF_EVT_CHECK_EnergyPak_EXIST, (void*)&is_energyPak_exist);

    if (is_energyPak_exist) {
        item = createMenuItem(0, "Main battery level", MENU_OPTION_WITH_VALUE_NO_ICON);
        addChildMenuItem(menu, item);
    }
    // ======================== Check if EnergyPak exists =============================

    // ======================== Check if Sub EnergyPak exists ============================
    uint8_t is_subEnergyPak_exist = 0;
    SLF_EVENT_HANDLER(SLF_EVT_CHECK_SubEnergyPak_EXIST, (void*)&is_subEnergyPak_exist);

    if (is_subEnergyPak_exist) {
        item = createMenuItem(0, "Sub battery level", MENU_OPTION_WITH_VALUE_NO_ICON);
        addChildMenuItem(menu, item);
    }
    // ======================== Check if Sub EnergyPak exists ============================

    return menu;
}
// xxxxxxxxxxxxxxxxxxxxxxxxxxx Bike xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

// xxxxxxxxxxxxxxxxxxxxxxxxxxx eParts xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
MenuItem *create_eparts_menu(){
    // Create Menu
    MenuItem *menu = createMenuRoot(0, "E-Parts", MENU_GROUP);

    MenuItem *item = createMenuItem(0, "Return", MENU_OPTION_RETURN);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Smart Gateway", MENU_OPTION);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "SyncDrive", MENU_OPTION);
    addChildMenuItem(menu, item);

    // ======================== Check if EnergyPak exists ============================
    uint8_t is_energyPak_exist = 0;
    SLF_EVENT_HANDLER(SLF_EVT_CHECK_EnergyPak_EXIST, (void*)&is_energyPak_exist);

    if (is_energyPak_exist) {
        item = createMenuItem(0, "EnergyPak", MENU_OPTION);
        addChildMenuItem(menu, item);
    }
    // ======================== Check if EnergyPak exists ============================


    // ======================== Check if Sub EnergyPak exists ============================
    uint8_t is_subEnergyPak_exist = 0;
    SLF_EVENT_HANDLER(SLF_EVT_CHECK_SubEnergyPak_EXIST, (void*)&is_subEnergyPak_exist);

    if (is_subEnergyPak_exist) {
        item = createMenuItem(0, "Sub EnergyPak", MENU_OPTION);
        addChildMenuItem(menu, item);
    }
    // ======================== Check if Sub EnergyPak exists ============================

    // ======================== Check RideControl Counts ==========================
    uint8_t rideControl_count = 0;
    SLF_EVENT_HANDLER(SLF_EVT_CHECK_RideControl_COUNT, (void*)&rideControl_count);

    if (rideControl_count == 2) {
        item = createMenuItem(0, "RideControl 1", MENU_OPTION);
        addChildMenuItem(menu, item);

        item = createMenuItem(0, "RideControl 2", MENU_OPTION);
        addChildMenuItem(menu, item);

    } else if (rideControl_count == 1) {

        item = createMenuItem(0, "RideControl", MENU_OPTION);
        addChildMenuItem(menu, item);
    }
    // ======================== Check RideControl Counts ==========================

    // ================= Check if RideDash exists ==============================
    uint8_t is_rideDash_exist = 0;
    SLF_EVENT_HANDLER(SLF_EVT_CHECK_RideDash_EXIST, (void*)&is_rideDash_exist);

    if (is_rideDash_exist) {
        item = createMenuItem(0, "RideDash", MENU_OPTION);
        addChildMenuItem(menu, item);
    }
    // ================= Check if RideDash exists ==============================

    // ================= Check if E-SHIFT exists =====================================
    uint8_t is_eshifting_exist = 0;
    SLF_EVENT_HANDLER(SLF_EVT_CHECK_ESHIFTING_INFO_EXIST, (void*)&is_eshifting_exist);

    if (is_eshifting_exist) {
        item = createMenuItem(0, "E-SHIFT", MENU_OPTION);
        addChildMenuItem(menu, item);
    }
    // ================= Check if E-SHIFT exists =====================================

    // ================= Check if Radar exists ===============================
    uint8_t is_radar_exist = 0;
    SLF_EVENT_HANDLER(SLF_EVT_CHECK_Radar_INFO_EXIST, (void*)&is_radar_exist);

    if (is_radar_exist) {
        item = createMenuItem(0, "Rear Radar", MENU_OPTION);
        addChildMenuItem(menu, item);
    }
    // ================= Check if Radar exists ===============================

    // ================= Check if Tail Light exists ==================================
    uint8_t is_tailLight_exist = 0;
    SLF_EVENT_HANDLER(SLF_EVT_CHECK_TailLight_INFO_EXIST, (void*)&is_tailLight_exist);

    if (is_tailLight_exist) {
        item = createMenuItem(0, "Rear Light", MENU_OPTION);
        addChildMenuItem(menu, item);
    }
    // ================= Check if Tail Light exists ==================================

    return menu;
}
// xxxxxxxxxxxxxxxxxxxxxxxxxxx eParts xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

// xxxxxxxxxxxxxxxxxxxxxxxxxxx Smart Gateway xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
MenuItem *create_smart_gateway_menu(){
    // Create Menu
    MenuItem *menu = createMenuRoot(0, "Smart Gateway", MENU_GROUP);

    MenuItem *item = createMenuItem(0, "Return", MENU_OPTION_RETURN);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Model ID", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Firmware version", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Hardware version", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Product serial number", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "MAC", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    return menu;
}
// xxxxxxxxxxxxxxxxxxxxxxxxxxx Smart Gateway xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

// xxxxxxxxxxxxxxxxxxxxxxxxxxx SyncDrive xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
MenuItem *create_syncdrive_menu(){
    // Create Menu
    MenuItem *menu = createMenuRoot(0, "SyncDrive", MENU_GROUP);

    MenuItem *item = createMenuItem(0, "Return", MENU_OPTION_RETURN);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Model ID", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Firmware version", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Hardware version", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Product serial number", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    return menu;
}
// xxxxxxxxxxxxxxxxxxxxxxxxxxx SyncDrive xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

// xxxxxxxxxxxxxxxxxxxxxxxxxxx EnergyPak xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
MenuItem *create_energypak_menu(){
    // Create Menu
    MenuItem *menu = createMenuRoot(0, "EnergyPak", MENU_GROUP);

    MenuItem *item = createMenuItem(0, "Return", MENU_OPTION_RETURN);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Model ID", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Firmware version", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    //item = createMenuItem(0, "Hardware version", MENU_OPTION_WITH_VALUE_NO_ICON);
    //addChildMenuItem(menu, item);

    item = createMenuItem(0, "Product serial number", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    return menu;
}
// xxxxxxxxxxxxxxxxxxxxxxxxxxx EnergyPak xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

// xxxxxxxxxxxxxxxxxxxxxxxxxxx Sub EnergyPak xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
MenuItem *create_subenergypak_menu(){
    // Create Menu
    MenuItem *menu = createMenuRoot(0, "Sub EnergyPak", MENU_GROUP);

    MenuItem *item = createMenuItem(0, "Return", MENU_OPTION_RETURN);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Model ID", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Firmware version", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    //item = createMenuItem(0, "Hardware version", MENU_OPTION_WITH_VALUE_NO_ICON);
    //addChildMenuItem(menu, item);

    item = createMenuItem(0, "Product serial number", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    return menu;
}
// xxxxxxxxxxxxxxxxxxxxxxxxxxx Sub EnergyPak xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

// xxxxxxxxxxxxxxxxxxxxxxxxxxx RideControl xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
MenuItem *create_ridecontrol_menu(){
    // Create Menu
    MenuItem *menu = createMenuRoot(0, "RideControl", MENU_GROUP);

    MenuItem *item = createMenuItem(0, "Return", MENU_OPTION_RETURN);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Model ID", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Firmware version", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Hardware version", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Product serial number", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    return menu;
}

MenuItem *create_ridecontrol_1_menu(){
    // Create Menu
    MenuItem *menu = createMenuRoot(0, "RideControl 1", MENU_GROUP);

    MenuItem *item = createMenuItem(0, "Return", MENU_OPTION_RETURN);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Model ID", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Firmware version", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Hardware version", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Product serial number", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    return menu;
}

MenuItem *create_ridecontrol_2_menu(){
    // Create Menu
    MenuItem *menu = createMenuRoot(0, "RideControl 2", MENU_GROUP);

    MenuItem *item = createMenuItem(0, "Return", MENU_OPTION_RETURN);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Model ID", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Firmware version", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Hardware version", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Product serial number", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    return menu;
}
// xxxxxxxxxxxxxxxxxxxxxxxxxxx RideControl xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

// xxxxxxxxxxxxxxxxxxxxxxxxxxx RideDash xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
MenuItem *create_ridedash_menu(){
    // Create Menu
    MenuItem *menu = createMenuRoot(0, "RideDash", MENU_GROUP);

    MenuItem *item = createMenuItem(0, "Return", MENU_OPTION_RETURN);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Model ID", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Firmware version", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Hardware version", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Product serial number", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    return menu;
}
// xxxxxxxxxxxxxxxxxxxxxxxxxxx RideDash xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

// xxxxxxxxxxxxxxxxxxxxxxxxxxx Radar Info xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
MenuItem *create_radar_info_menu(){
    // Create Menu
    MenuItem *menu = createMenuRoot(0, "Rear Radar", MENU_GROUP);

    MenuItem *item = createMenuItem(0, "Return", MENU_OPTION_RETURN);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Model ID", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Firmware version", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Hardware version", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Product serial number", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    return menu;
}
// xxxxxxxxxxxxxxxxxxxxxxxxxxx Radar Info xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

// xxxxxxxxxxxxxxxxxxxxxxxxxxx Tail Light Info xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
MenuItem *create_taillight_info_menu(){
    // Create Menu
    MenuItem *menu = createMenuRoot(0, "Rear Light", MENU_GROUP);

    MenuItem *item = createMenuItem(0, "Return", MENU_OPTION_RETURN);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Model ID", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Firmware version", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Hardware version", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Product serial number", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    return menu;
}
// xxxxxxxxxxxxxxxxxxxxxxxxxxx Tail Light Info xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

// xxxxxxxxxxxxxxxxxxxxxxxxxxx E-Shift Info xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
MenuItem *create_eshifting_info_menu(){
    // Create Menu
    MenuItem *menu = createMenuRoot(0, "E-SHIFT", MENU_GROUP);

    MenuItem *item = createMenuItem(0, "Return", MENU_OPTION_RETURN);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Model ID", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Firmware version", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Hardware version", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Product serial number", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    return menu;
}
// xxxxxxxxxxxxxxxxxxxxxxxxxxx E-Shift Info xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

// xxxxxxxxxxxxxxxxxxxxxxxxxxx Bike light xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
MenuItem *create_bike_light_menu(){

    // Create Menu
    MenuItem *menu = createMenuRoot(0, "Bike light", MENU_GROUP);

    MenuItem *item = createMenuItem(0, "Return", MENU_OPTION_RETURN);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Front light", MENU_OPTION_WITH_SWITCH);
    addChildMenuItem(menu, item);

    return menu;
}
// xxxxxxxxxxxxxxxxxxxxxxxxxxx Bike light xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

// xxxxxxxxxxxxxxxxxxxxxxxxxxx Trip xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
MenuItem *create_trip_menu(){

    // Create Menu
    MenuItem *menu = createMenuRoot(0, "Trip data", MENU_GROUP);

    MenuItem *item = createMenuItem(0, "Return", MENU_OPTION_RETURN);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Trip distance", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Reset Trip distance", MENU_OPTION);

    addChildMenuItem(menu, item);

    return menu;
}
// xxxxxxxxxxxxxxxxxxxxxxxxxxx Trip xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

// xxxxxxxxxxxxxxxxxxxxx Screen backlight xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
MenuItem *create_screen_backlight_menu(){

    // Create Menu
    MenuItem *menu = createMenuRoot(0, "Brightness", MENU_GROUP);

    MenuItem *item = createMenuItem(0, "Return", MENU_OPTION_RETURN);
    addChildMenuItem(menu, item);

    // ====================== Check if Backlight AUTO exists =============================
    uint8_t is_backlightAuto_exist = 0;
    SLF_EVENT_HANDLER(SLF_EVT_CHECK_BacklightAUTO_EXIST, (void*)&is_backlightAuto_exist);

    if (is_backlightAuto_exist) {
        item = createMenuItem(0, "Auto", MENU_OPTION_WITH_SWITCH);
        addChildMenuItem(menu, item);
    }
    // ====================== Check if Backlight AUTO exists =============================

    // ====================== Check if Brightness Mode exists =============================
    uint8_t is_brightnessMode_exist = 0;
    SLF_EVENT_HANDLER(SLF_EVT_CHECK_BrightnessMode_EXIST, (void*)&is_brightnessMode_exist);

    if (is_brightnessMode_exist) {
        item = createMenuItem(0, "Brightness Mode", MENU_OPTION_WITH_VALUE);
        addChildMenuItem(menu, item);
    }
    // ====================== Check if Brightness Mode exists =============================

    item = createMenuItem(0, "Day Brightness", MENU_OPTION_WITH_VALUE);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Night Brightness", MENU_OPTION_WITH_VALUE);
    addChildMenuItem(menu, item);

    return menu;
}
// xxxxxxxxxxxxxxxxxxxxx Screen backlight xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

// xxxxxxxxxxxxxxxxxxxxx eShift xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
MenuItem *create_eShift_menu(){

    // Create Menu
    MenuItem *menu = createMenuRoot(0, "E-Shift", MENU_GROUP);

    MenuItem *item = createMenuItem(0, "Return", MENU_OPTION_RETURN);
    addChildMenuItem(menu, item);

    // xxxxxxxxxxxxxxxxxxx 確認 E-Shift Adjustment 選項是否存在  xxxxxxxxxxxxxxxx
    uint8_t is_remote2_exist = 0;
    SLF_EVENT_HANDLER(SLF_EVT_CHECK_REMOTE2_EXIST, (void*)&is_remote2_exist);

    uint8_t is_r_ring_exist = 0;
    SLF_EVENT_HANDLER(SLF_EVT_CHECK_RIGHT_RING_EXIST, (void*)&is_r_ring_exist);

    uint8_t is_remote1_exist = 0;
    SLF_EVENT_HANDLER(SLF_EVT_CHECK_REMOTE1_EXIST, (void*)&is_remote1_exist);


    uint8_t eShift_adjustment_exist = 0; // E-Shift Adjustment 不存在

    if (is_remote2_exist) {
        if (is_r_ring_exist) {
            eShift_adjustment_exist = 1;
        } else if (is_remote1_exist) {
            eShift_adjustment_exist = 1;
        }
    } else if (is_remote1_exist) {
        eShift_adjustment_exist = 1;
    }

    if (eShift_adjustment_exist) {
        item = createMenuItem(0, "E-Shift Adjustments", MENU_OPTION);
        addChildMenuItem(menu, item);
    }
    // xxxxxxxxxxxxxxxxxxx 確認 E-Shift Adjustment 選項是否存在  xxxxxxxxxxxxxxxx

    return menu;
}
// xxxxxxxxxxxxxxxxxxxxx eShift xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

// xxxxxxxxxxxxxxxxxxxxxxxxxxx Radar xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
MenuItem *create_radar_menu(){

    // Create Menu
    MenuItem *menu = createMenuRoot(0, "Radar", MENU_GROUP);

    MenuItem *item = createMenuItem(0, "Return", MENU_OPTION_RETURN);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Alarm", MENU_OPTION_WITH_SWITCH);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Alarm beep", MENU_OPTION_WITH_SWITCH);
    addChildMenuItem(menu, item);

    return menu;
}
// xxxxxxxxxxxxxxxxxxxxxxxxxxx Radar xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

// xxxxxxxxxxxxxxxxxxxxxxxxxxx Add screen xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
MenuItem *create_add_screen_menu(){

    // Create Menu
    MenuItem *menu = createMenuRoot(0, "Add screen", MENU_GROUP);

    MenuItem *item = createMenuItem(0, "Return", MENU_OPTION_RETURN);
    addChildMenuItem(menu, item);

    for (int index = 0; index < DATA_SCREENS_NUM_MAX; index++) {
        char screen_text[100];
        sprintf(screen_text, "Screen ", index);

        MenuItem *item = createMenuItem(index, screen_text, MENU_OPTION_WITH_SWITCH);
        item->title_id = index + 1;
        addChildMenuItem(menu, item);

    }

    return menu;
}
// xxxxxxxxxxxxxxxxxxxxxxxxxxx Add screen xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

// xxxxxxxxxxxxxxxxxxxxxxx Edit screen xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
MenuItem *create_edit_screen_menu(uint8_t id, DataScreen_t dataScreen){

    // Create Menu
    MenuItem *menu = createMenuRoot(0, "Edit screen", MENU_GROUP);
    menu->title_id = id;

    MenuItem *item = createMenuItem(0, "Return", MENU_OPTION_RETURN);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Display", MENU_OPTION_WITH_SWITCH);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Style", MENU_OPTION_WITH_VALUE);
    addChildMenuItem(menu, item);

    for (int i = 0; i < dataScreen.field_num; i++) {
        item = createMenuItem(0, "Field ", MENU_OPTION_WITH_VALUE);
        item->title_id = i + 1;
        addChildMenuItem(menu, item);
    }

    return menu;
}
// xxxxxxxxxxxxxxxxxxxxxxx Edit screen xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

// xxxxxxxxxxxxxxxxxxxxxxx Date & Time xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
MenuItem *create_dateTime_menu(){

    // Create Menu
    MenuItem *menu = createMenuRoot(0, "Date & Time", MENU_GROUP);

    MenuItem *item = createMenuItem(0, "Return", MENU_OPTION_RETURN);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Date", MENU_OPTION_WITH_VALUE);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Time", MENU_OPTION_WITH_VALUE);
    addChildMenuItem(menu, item);

    return menu;
}
// xxxxxxxxxxxxxxxxxxxxxxx Date & Time xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

// xxxxxxxxxxxxxxxxxxxxxxx Most Options xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
MenuItem *create_mostOptions_menu(char* title, uint8_t title_id, uint32_t number_value){

    // Create Menu
    MenuItem *menu = createMenuRoot(0, title, MENU_GROUP);
    menu->title_id = title_id;
    menu->number_value = number_value;

    MenuItem *item = createMenuItem(0, "{Options N}", MOST_OPTIONS);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Confirm", CONFIRM_OPTION);
    addChildMenuItem(menu, item);


    return menu;
}
// xxxxxxxxxxxxxxxxxxxxxxx Most Options xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

// xxxxxxxxxxxxxxxxxxxxxxx Most Options With Icon xxxxxxxxxxxxxxxxxxxxxxxxxxxx
MenuItem *create_mostOptionsWithIcon_menu(char* title, uint8_t title_id){

    // Create Menu
    MenuItem *menu = createMenuRoot(0, title, MENU_GROUP);
    menu->title_id = title_id;

    MenuItem *item = createMenuItem(0, "{Options N}", MOST_OPTIONS_WITH_ICON);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Confirm", CONFIRM_OPTION);
    addChildMenuItem(menu, item);

    return menu;
}
// xxxxxxxxxxxxxxxxxxxxxxx Most Options With Icon xxxxxxxxxxxxxxxxxxxxxxxxxxxx

// xxxxxxxxxxxxxxxxxxxxxxx Few Options xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
MenuItem *create_fewOptions_menu(char* title, uint8_t title_id, uint8_t option_num){

    // Create Menu
    MenuItem *menu = createMenuRoot(0, title, MENU_GROUP);
    menu->title_id = title_id;

    MenuItem *item;

    for (int i = 0; i < option_num; i++) {

        char text[100];
        sprintf(text, "{options %d}", i + 1);

        item = createMenuItem(0, text, FEW_OPTIONS);
        item->title_id = i + 1;
        addChildMenuItem(menu, item);
    }

    return menu;
}
// xxxxxxxxxxxxxxxxxxxxxxx Few Options xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

// xxxxxxxxxxxxxxxxxxxxxxx Number Options xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
MenuItem *create_numOptions_menu(char* title, uint8_t title_id, uint8_t option_num, uint32_t number_value){

    // Create Menu
    MenuItem *menu = createMenuRoot(0, title, MENU_GROUP);
    menu->title_id = title_id;
    menu->number_value = number_value;

    MenuItem *item;

    for (int i = 0; i < option_num; i++) {

        char text[100];
        sprintf(text, "{options %d}", i + 1);

        item = createMenuItem(0, text, NUMBER_OPTIONS);
        item->title_id = i + 1;

        if (option_num == 4) {
            if (i == 0) item->number_value = (number_value % 10000) / 1000;
            if (i == 1) item->number_value = (number_value % 1000) / 100;
            if (i == 2) item->number_value = (number_value % 100) / 10;
            if (i == 3) item->number_value = (number_value % 10) / 1;
        }

        if (option_num == 3) {
            if (i == 0) item->number_value = (number_value % 1000) / 100;
            if (i == 1) item->number_value = (number_value % 100) / 10;
            if (i == 2) item->number_value = (number_value % 10) / 1;
        }

        if (option_num == 2) {
            if (i == 0) item->number_value = (number_value % 100) / 10;
            if (i == 1) item->number_value = (number_value % 10) / 1;
        }

        if (option_num == 1) {
            if (i == 0) item->number_value = number_value;
        }

        addChildMenuItem(menu, item);
    }

    item = createMenuItem(0, "Confirm", CONFIRM_OPTION);
    addChildMenuItem(menu, item);

    return menu;
}
// xxxxxxxxxxxxxxxxxxxxxxx Number Options xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

// xxxxxxxxxxxxxxxxxxxxxxx PinCode Options xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
MenuItem *create_pinCodeOptions_menu(char* title, uint8_t title_id, uint8_t option_num, uint32_t number_value){

    // Create Menu
    MenuItem *menu = createMenuRoot(0, title, MENU_GROUP);
    menu->title_id = title_id;
    menu->number_value = number_value;

    MenuItem *item;

    for (int i = 0; i < option_num; i++) {

        char text[100];
        sprintf(text, "{options %d}", i + 1);

        item = createMenuItem(0, text, PINCODE_OPTIONS);
        item->title_id = i + 1;

        if (option_num == 4) {
            if (i == 0) item->number_value = (number_value % 10000) / 1000;
            if (i == 1) item->number_value = (number_value % 1000) / 100;
            if (i == 2) item->number_value = (number_value % 100) / 10;
            if (i == 3) item->number_value = (number_value % 10) / 1;
        }

        if (option_num == 3) {
            if (i == 0) item->number_value = (number_value % 1000) / 100;
            if (i == 1) item->number_value = (number_value % 100) / 10;
            if (i == 2) item->number_value = (number_value % 10) / 1;
        }

        if (option_num == 2) {
            if (i == 0) item->number_value = (number_value % 100) / 10;
            if (i == 1) item->number_value = (number_value % 10) / 1;
        }

        if (option_num == 1) {
            if (i == 0) item->number_value = number_value;
        }

        addChildMenuItem(menu, item);
    }

    item = createMenuItem(0, "Confirm", CONFIRM_OPTION);
    addChildMenuItem(menu, item);

    return menu;
}
// xxxxxxxxxxxxxxxxxxxxxxx PinCode Options xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

// xxxxxxxxxxxxxxxxxxxxxxx Number With Decimal Options xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
MenuItem *create_numWithDecimalOptions_menu(char* title, uint8_t title_id, uint8_t option_num, uint32_t number_value){

    // Create Menu
    MenuItem *menu = createMenuRoot(0, title, MENU_GROUP);
    menu->title_id = title_id;
    menu->number_value = number_value;

    MenuItem *item;

    if (option_num == 1) {

        char text[100];
        sprintf(text, "{options %d}", 1);

        item = createMenuItem(0, text, NUMBER_WITH_DECIMAL_OPTIONS);
        item->title_id = 1;
        item->number_value = 0;

        addChildMenuItem(menu, item);

        item = createMenuItem(0, text, NUMBER_WITH_DECIMAL_OPTIONS);
        item->title_id = 2;
        item->number_value = (number_value % 10) / 1;

        addChildMenuItem(menu, item);

    } else {

        for (int i = 0; i < option_num; i++) {

            char text[100];
            sprintf(text, "{options %d}", i + 1);

            item = createMenuItem(0, text, NUMBER_WITH_DECIMAL_OPTIONS);
            item->title_id = i + 1;

            if (option_num == 4) {
                if (i == 0) item->number_value = (number_value % 10000) / 1000;
                if (i == 1) item->number_value = (number_value % 1000) / 100;
                if (i == 2) item->number_value = (number_value % 100) / 10;
                if (i == 3) item->number_value = (number_value % 10) / 1;
            }

            if (option_num == 3) {
                if (i == 0) item->number_value = (number_value % 1000) / 100;
                if (i == 1) item->number_value = (number_value % 100) / 10;
                if (i == 2) item->number_value = (number_value % 10) / 1;
            }

            if (option_num == 2) {
                if (i == 0) item->number_value = (number_value % 100) / 10;
                if (i == 1) item->number_value = (number_value % 10) / 1;
            }

            addChildMenuItem(menu, item);
        }
    }

    item = createMenuItem(0, "Confirm", CONFIRM_OPTION);
    addChildMenuItem(menu, item);

    return menu;
}
// xxxxxxxxxxxxxxxxxxxxxxx Number With Decimal Options xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

// xxxxxxxxxxxxxxxxxxxxxxx Number With 2 Decimal Options xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
MenuItem *create_numWith2DecimalOptions_menu(char* title, uint8_t title_id, uint8_t option_num, uint32_t number_value){

    // Create Menu
    MenuItem *menu = createMenuRoot(0, title, MENU_GROUP);
    menu->title_id = title_id;
    menu->number_value = number_value;

    MenuItem *item;

    if (option_num == 1) { // 0.0X

        char text[100];
        sprintf(text, "{options %d}", 1);

        item = createMenuItem(0, text, NUMBER_WITH_2DECIMAL_OPTIONS);
        item->title_id = 1;
        item->number_value = 0;

        addChildMenuItem(menu, item);

        item = createMenuItem(0, text, NUMBER_WITH_2DECIMAL_OPTIONS);
        item->title_id = 2;
        item->number_value = 0;

        addChildMenuItem(menu, item);

        item = createMenuItem(0, text, NUMBER_WITH_2DECIMAL_OPTIONS);
        item->title_id = 3;
        item->number_value = (number_value % 10) / 1;

        addChildMenuItem(menu, item);

    } else if (option_num == 2) {  // 0.XX

        char text[100];
        sprintf(text, "{options %d}", 1);

        item = createMenuItem(0, text, NUMBER_WITH_2DECIMAL_OPTIONS);
        item->title_id = 1;
        item->number_value = 0;

        addChildMenuItem(menu, item);

        item = createMenuItem(0, text, NUMBER_WITH_2DECIMAL_OPTIONS);
        item->title_id = 2;
        item->number_value = (number_value % 100) / 10;

        addChildMenuItem(menu, item);

        item = createMenuItem(0, text, NUMBER_WITH_2DECIMAL_OPTIONS);
        item->title_id = 3;
        item->number_value = (number_value % 10) / 1;

        addChildMenuItem(menu, item);

    } else if (option_num == 3) {  // X.XX

        char text[100];
        sprintf(text, "{options %d}", 1);

        item = createMenuItem(0, text, NUMBER_WITH_2DECIMAL_OPTIONS);
        item->title_id = 1;
        item->number_value = (number_value % 1000) / 100;

        addChildMenuItem(menu, item);

        item = createMenuItem(0, text, NUMBER_WITH_2DECIMAL_OPTIONS);
        item->title_id = 2;
        item->number_value = (number_value % 100) / 10;

        addChildMenuItem(menu, item);

        item = createMenuItem(0, text, NUMBER_WITH_2DECIMAL_OPTIONS);
        item->title_id = 3;
        item->number_value = (number_value % 10) / 1;

        addChildMenuItem(menu, item);

    } else if (option_num == 4) {  // XX.XX

        char text[100];
        sprintf(text, "{options %d}", 1);

        item = createMenuItem(0, text, NUMBER_WITH_2DECIMAL_OPTIONS);
        item->title_id = 1;
        item->number_value = (number_value % 10000) / 1000;

        addChildMenuItem(menu, item);

        item = createMenuItem(0, text, NUMBER_WITH_2DECIMAL_OPTIONS);
        item->title_id = 2;
        item->number_value = (number_value % 1000) / 100;

        addChildMenuItem(menu, item);

        item = createMenuItem(0, text, NUMBER_WITH_2DECIMAL_OPTIONS);
        item->title_id = 3;
        item->number_value = (number_value % 100) / 10;

        addChildMenuItem(menu, item);

        item = createMenuItem(0, text, NUMBER_WITH_2DECIMAL_OPTIONS);
        item->title_id = 4;
        item->number_value = (number_value % 10) / 1;

        addChildMenuItem(menu, item);
    }

    item = createMenuItem(0, "Confirm", CONFIRM_OPTION);
    addChildMenuItem(menu, item);

    return menu;
}
// xxxxxxxxxxxxxxxxxxxxxxx Number With 2 Decimal Options xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

MenuItem *create_date_menu(uint8_t month, uint8_t day){

    // Create Menu
    MenuItem *menu = createMenuRoot(0, "Date", MENU_GROUP);

    MenuItem *item = createMenuItem(0, "MON", DATE_OPTIONS);
    item->title_id = 1;
    item->number_value = month;
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "DAY", DATE_OPTIONS);
    item->title_id = 2;
    item->number_value = day;
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Confirm", CONFIRM_OPTION);
    addChildMenuItem(menu, item);

    return menu;
}

MenuItem *create_eshift_adjustment_menu(){

    // Create Menu
    MenuItem *menu = createMenuRoot(0, "E-Shift Adjustments", MENU_GROUP);
    menu->number_value = 0xEA3;

    MenuItem *item = createMenuItem(0, "offset", ESHIFT_ADJUST_OPTIONS);
    item->title_id = 1;
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "gear", ESHIFT_ADJUST_OPTIONS);
    item->title_id = 2;
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Confirm", CONFIRM_OPTION);
    addChildMenuItem(menu, item);

    return menu;
}

MenuItem *create_year_menu(uint32_t year){

    // Create Menu
    MenuItem *menu = createMenuRoot(0, "Date", MENU_GROUP);

    MenuItem *item = createMenuItem(0, "YY", YEAR_OPTIONS);
    item->title_id = 1;
    item->number_value = year/100;
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "YY", YEAR_OPTIONS);
    item->title_id = 2;
    item->number_value = year % 100;
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Confirm", CONFIRM_OPTION);
    addChildMenuItem(menu, item);

    return menu;
}

MenuItem *create_time_menu(uint8_t hour, uint8_t minute){

    // Create Menu
    MenuItem *menu = createMenuRoot(0, "Time", MENU_GROUP);

    MenuItem *item = createMenuItem(0, "HH", TIME_OPTIONS);
    item->title_id = 1;
    item->number_value = hour;
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "MM", TIME_OPTIONS);
    item->title_id = 2;
    item->number_value = minute;
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Confirm", CONFIRM_OPTION);
    addChildMenuItem(menu, item);

    return menu;
}

void refresh_Menu_DataScreen(MenuItem *menu){

    MenuItem *old_group = get_MenuItemByTitle(menu, "Screen layout");
    
    // 定位到 "Screen layout" 的前一個選項 可能是 "Riding" 或是 "E-Lock"
    uint8_t  previous_index  = old_group->index - 1;
    MenuItem *previous_group = getMenuItemByIndex(menu, previous_index);

    // 如果上一個選項，是子選項 舉例像是 <E-Lock -> E-Lock Settings> or <Riding -> Radar> or <Riding -> Brightness> 則定位到他們所屬的 GROUP
    while ((previous_group != NULL) && (previous_group->type != MENU_GROUP)) {
        previous_group = previous_group->parent;
    }

    //xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
    MenuItem *new_group = createMenuItem(0, "Screen layout", MENU_GROUP);

    // 繼承舊 GROUP 物件的屬性
    new_group->isExpanded = old_group->isExpanded;
    new_group->next = old_group->next;
    new_group->parent = old_group->parent;
    new_group->focus = old_group->focus;

    MenuItem *item = createSubMenuItem(0, "Add screen", MENU_OPTION);
    addChildMenuItem(new_group, item);

    for (int index = 0; index < DATA_SCREENS_NUM_MAX; index++) {
        char screen_text[100];
        sprintf(screen_text, "Screen ", index);

        if (data_screens[index].enable == true) {
            MenuItem *item = createSubMenuItem(index, screen_text, MENU_OPTION_WITH_VALUE);
            item->title_id = index + 1;
            addChildMenuItem(new_group, item);
        }
    }

    item = createSubMenuItem(0, "Restore default ", MENU_OPTION);
    addChildMenuItem(new_group, item);
    //xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

    // 釋放舊 GROUP 物件
    destroyMenuItem(old_group);

    previous_group->next = new_group;
}

// 刪除某個Accessory, 刷新Accessories Group結構
void refresh_Menu_Accessories(MenuItem *menu){

    MenuItem *old_group = get_MenuItemByTitle(menu, "Accessories");

    if (old_group == NULL) { // Accessories 目前不存在直接Return
        return;
    }

    // 定位到 "Accessories" 的前一個選項 可能是 "Screen Layout"
    uint8_t  previous_index  = old_group->index - 1;
    MenuItem *previous_group = getMenuItemByIndex(menu, previous_index);

    // 如果上一個選項，是子選項 舉例像是 <Screen Layout -> Restore default> 則定位到他們所屬的 GROUP
    while ((previous_group != NULL) && (previous_group->type != MENU_GROUP)) {
        previous_group = previous_group->parent;
    }

    // xxxxxxxxxxxxxxxxxxxxx  發callback 去確認 有幾個 Accessory 存在 xxxxxxxxxxxxxxxxxxxxxxxxxxxx
    uint8_t accessories_cnt = 0;
    uint8_t is_giant_tpms_front_exist = 0;
    uint8_t is_giant_tpms_rear_exist  = 0;
    uint8_t is_remotr_air_left_exist   = 0;
    uint8_t is_remotr_air_right_exist  = 0;
    // =================== Check if GIANT TPMS FRONT exists ==================================
    SLF_EVENT_HANDLER(SLF_EVT_CHECK_GIANT_TPMS_FRONT_EXIST, (void*)&is_giant_tpms_front_exist);
    if (is_giant_tpms_front_exist) accessories_cnt++;
    // =================== Check if GIANT TPMS REAR exists ==================================
    SLF_EVENT_HANDLER(SLF_EVT_CHECK_GIANT_TPMS_REAR_EXIST, (void*)&is_giant_tpms_rear_exist);
    if (is_giant_tpms_rear_exist) accessories_cnt++;
    // xxxxxxxxxxxxxxxxxxxxx  發callback 去確認 有幾個 Accessory 存在 xxxxxxxxxxxxxxxxxxxxxxxxxxxx

    // 確認 左邊 無線控制器
    SLF_EVENT_HANDLER(SLF_EVT_CHECK_REMOTE_AIR_LEFT_EXIST, (void*)&is_remotr_air_left_exist);
    if (is_remotr_air_left_exist) accessories_cnt++;
    // 確認 右邊 無線控制器
    SLF_EVENT_HANDLER(SLF_EVT_CHECK_REMOTE_AIR_RIGHT_EXIST, (void*)&is_remotr_air_right_exist);
    if (is_remotr_air_right_exist) accessories_cnt++;

    uint32_t protobuf_version = 0;
    SLF_EVENT_HANDLER(SLF_EVT_GET_PROTOBUF_VERSION, (void*)&protobuf_version);

    MenuItem *new_group = createMenuItem(0, "Accessories", MENU_GROUP);

    // 繼承舊 GROUP 物件的屬性
    new_group->isExpanded = old_group->isExpanded;
    new_group->next       = old_group->next;
    new_group->parent     = old_group->parent;
    new_group->focus      = old_group->focus;

    MenuItem *item;
    uint8_t index = 0;

    if (protobuf_version >= 10) { // ProtocolVersion_VERSION_1_0_3
        item = createSubMenuItem(index++, "Add accessories", MENU_OPTION);
        addChildMenuItem(new_group, item);
    }

    if (is_giant_tpms_front_exist) {
        item = createSubMenuItem(index++, "Front Tire Checker", MENU_OPTION_WITH_VALUE);
        addChildMenuItem(new_group, item);
    }

    if (is_giant_tpms_rear_exist) {
        item = createSubMenuItem(index++, "Rear Tire Checker", MENU_OPTION_WITH_VALUE);
        addChildMenuItem(new_group, item);
    }

    if (is_remotr_air_left_exist) {
        item = createSubMenuItem(index++, "Left RideControl", MENU_OPTION_WITH_VALUE);
        addChildMenuItem(new_group, item);
    }

    if (is_remotr_air_right_exist) {
        item = createSubMenuItem(index++, "Right RideControl", MENU_OPTION_WITH_VALUE);
        addChildMenuItem(new_group, item);
    }

    // 釋放舊 GROUP 物件
    destroyMenuItem(old_group);

    previous_group->next = new_group;

}

MenuItem *create_left_ridecontrol_menu(){
    
    // Create Menu
    MenuItem *menu = createMenuRoot(0, "Left RideControl", MENU_GROUP);

    MenuItem *item = createMenuItem(0, "Return", MENU_OPTION_RETURN);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Model ID", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "ID", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Protocol", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Forget this device", MENU_OPTION);
    addChildMenuItem(menu, item);

    RemoteAirInfo left_remote_airs = {0};
    SLF_EVENT_HANDLER(SLF_EVT_GET_LEFT_REMOTE_AIR_INFO, (void*)&left_remote_airs);

    if (left_remote_airs.has_info && left_remote_airs.info.cards_count > 0) {
        for (int i = 0; i < left_remote_airs.info.cards_count; i++) {
            item = createMenuItem(0, left_remote_airs.info.cards[i].item, MENU_OPTION_WITH_VALUE_NO_ICON);
            addChildMenuItem(menu, item);
        }
    }

    return menu;
}

MenuItem *create_right_ridecontrol_menu() {

    // Create Menu
    MenuItem *menu = createMenuRoot(0, "Right RideControl", MENU_GROUP);

    MenuItem *item = createMenuItem(0, "Return", MENU_OPTION_RETURN);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Model ID", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "ID", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Protocol", MENU_OPTION_WITH_VALUE_NO_ICON);
    addChildMenuItem(menu, item);

    item = createMenuItem(0, "Forget this device", MENU_OPTION);
    addChildMenuItem(menu, item);

    RemoteAirInfo right_remote_airs = {0};
    SLF_EVENT_HANDLER(SLF_EVT_GET_RIGHT_REMOTE_AIR_INFO, (void*)&right_remote_airs);

    if (right_remote_airs.has_info && right_remote_airs.info.cards_count > 0) {
        for (int i = 0; i < right_remote_airs.info.cards_count; i++) {
            item = createMenuItem(0, right_remote_airs.info.cards[i].item, MENU_OPTION_WITH_VALUE_NO_ICON);
            addChildMenuItem(menu, item);
        }
    }

    return menu;
}
